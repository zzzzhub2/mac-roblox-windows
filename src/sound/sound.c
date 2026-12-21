#undef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00
#define COBJMACROS
#include "kernel.h"
#include "functions.h"
#include "mac_libraries.h"
#include <initguid.h>
#include <mmdeviceapi.h>
#include <audioclient.h>
#include <endpointvolume.h>
#include <math.h>

typedef struct VolumeMeter {
    struct {
        HRESULT(WINAPI *QI)(struct VolumeMeter *, REFIID, void **);
        ULONG(WINAPI *AddRef)(struct VolumeMeter *);
        ULONG(WINAPI *Release)(struct VolumeMeter *);
        HRESULT(WINAPI *Peak)(struct VolumeMeter *, float *);
    } *v;
} VolumeMeter;

static const GUID IID_VolumeMeter = {0xC02216F6, 0x8C67, 0x4B5B, {0x9D, 0x00, 0xD0, 0x08, 0xE7, 0x3E, 0x00, 0x64}};

#define FOUR_CHARS(a, b, c, d) ((uint32_t)(a) << 24 | (uint32_t)(b) << 16 | (uint32_t)(c) << 8 | (uint32_t)(d))
#define NOT_FOUND ((int)FOUR_CHARS('w', 'h', 'o', '?'))
#define BAD_SIZE ((int)FOUR_CHARS('!', 's', 'i', 'z'))
#define BAD_PROP (-10879)

enum { OBJ_SYSTEM = 1, OBJ_DEVICE = 2, OBJ_STREAM = 3, PERIOD = 512 };

typedef struct {
    double rate;
    uint32_t id, flags, bytes_per_packet, frames_per_packet, bytes_per_frame, channels, bits_per_channel, reserved;
} AudioFormat;

typedef struct {
    uint32_t selector, scope, element;
} PropertyAddress;

typedef struct {
    double sample_time;
    uint64_t host_time;
    double scalar;
    uint64_t word;
    uint8_t smpte[24];
    uint32_t flags, reserved;
} AudioTime;

typedef struct {
    uint32_t count, pad;

    struct {
        uint32_t ch, bytes;
        void *data;
    } buffers[8];
} AudioBufferList;

_Static_assert(sizeof(AudioFormat) == 40 && sizeof(AudioTime) == 64, "CoreAudio layouts");
typedef MAC int (*RenderCallback)(void *ref, uint32_t *flags, const AudioTime *ts, uint32_t bus, uint32_t frames,
                                  AudioBufferList *io);
typedef MAC int (*DeviceCallback)(uint32_t dev, const AudioTime *now, const AudioBufferList *in, const AudioTime *it,
                                  AudioBufferList *out, const AudioTime *ot, void *client);

typedef struct SoundUnit {
    AudioFormat format;
    RenderCallback callback;
    void *callback_context;
    DeviceCallback device_callback;
    void *client;
    uint32_t max_frames;
    volatile LONG running, alive;
    int raw_device;
} SoundUnit;

static double g_sample_rate = 48000;

static AudioFormat device_format(void) {
    return (AudioFormat){g_sample_rate, FOUR_CHARS('l', 'p', 'c', 'm'), 9, 8, 1, 8, 2, 32, 0};
}

static IAudioClient *open_client(const SoundUnit *unit, IAudioRenderClient **render_client_out, HANDLE event,
                                 UINT32 *frames, VolumeMeter **meter) {
    IMMDeviceEnumerator *devices = NULL;
    IMMDevice *device = NULL;
    IAudioClient *audio_client = NULL;
    *render_client_out = NULL;
    *meter = NULL;
    if (FAILED(CoCreateInstance(&CLSID_MMDeviceEnumerator, NULL, CLSCTX_ALL, &IID_IMMDeviceEnumerator,
                                (void **)&devices))) {
        return NULL;
    }
    if (SUCCEEDED(IMMDeviceEnumerator_GetDefaultAudioEndpoint(devices, eRender, eConsole, &device)) &&
        SUCCEEDED(IMMDevice_Activate(device, &IID_IAudioClient, CLSCTX_ALL, NULL, (void **)&audio_client))) {
        WAVEFORMATEX wave_format = {
            WAVE_FORMAT_IEEE_FLOAT, 2, (DWORD)unit->format.rate, (DWORD)unit->format.rate * 8, 8, 32, 0};
        HRESULT result = IAudioClient_Initialize(audio_client, AUDCLNT_SHAREMODE_SHARED,
                                                 AUDCLNT_STREAMFLAGS_EVENTCALLBACK | 0x80000000 | 0x08000000, 300000, 0,
                                                 &wave_format, NULL);
        if (SUCCEEDED(result)) {
            result = IAudioClient_SetEventHandle(audio_client, event);
        }
        if (SUCCEEDED(result)) {
            result = IAudioClient_GetBufferSize(audio_client, frames);
        }
        if (SUCCEEDED(result)) {
            result = IAudioClient_GetService(audio_client, &IID_IAudioRenderClient, (void **)render_client_out);
        }
        if (SUCCEEDED(result)) {
            result = IAudioClient_Start(audio_client);
        }
        if (FAILED(result)) {
            LOG_ERROR("audio: cannot open the Windows output (%#lx)", result);
            if (*render_client_out) {
                IAudioRenderClient_Release(*render_client_out);
            }
            IAudioClient_Release(audio_client);
            audio_client = NULL;
        } else {
            IMMDevice_Activate(device, &IID_VolumeMeter, CLSCTX_ALL, NULL, (void **)meter);
        }
    }
    if (device) {
        IMMDevice_Release(device);
    }
    IMMDeviceEnumerator_Release(devices);
    return audio_client;
}

static float read_sample(const AudioFormat *format, const AudioBufferList *buffer_list, int channel, uint32_t i) {
    int planar = (format->flags & 0x20) != 0;
    uint32_t channel_count = (uint32_t)channel < format->channels ? (uint32_t)channel : format->channels - 1;
    const uint8_t *bytes =
        planar ? (const uint8_t *)buffer_list->buffers[channel_count].data + i * (format->bits_per_channel / 8)
               : (const uint8_t *)buffer_list->buffers[0].data + i * format->bytes_per_frame +
                     channel_count * (format->bits_per_channel / 8);
    if (format->flags & 1) {
        return format->bits_per_channel == 64 ? (float)*(const double *)bytes : *(const float *)bytes;
    }
    switch (format->bits_per_channel) {
        case 16:
            return *(const int16_t *)bytes / 32768.0f;
        case 24:
            return (float)((int32_t)((uint32_t)bytes[0] << 8 | (uint32_t)bytes[1] << 16 | (uint32_t)bytes[2] << 24) /
                           2147483648.0);
        case 32:
            return (float)(*(const int32_t *)bytes / 2147483648.0);
    }
    return 0;
}

static MAC void *playback_thread(void *argument) {
    SoundUnit *unit = argument;
    CoInitializeEx(NULL, COINIT_MULTITHREADED);
    HANDLE event = CreateEventW(0, 0, 0, 0);
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_TIME_CRITICAL);
    SetThreadDescription(GetCurrentThread(), L"audio output");
    const AudioFormat format = unit->format;
    int planar = (format.flags & 0x20) != 0;
    uint32_t buffer_count = planar ? (format.channels > 8 ? 8 : format.channels) : 1,
             period_frames = unit->max_frames && unit->max_frames < PERIOD ? unit->max_frames : PERIOD;
    uint32_t bytes = period_frames * (planar ? format.bits_per_channel / 8 : format.bytes_per_frame);
    uint8_t *sample_memory = calloc(buffer_count, bytes);
    float *ring = calloc(period_frames, 8);
    uint32_t have = 0, read_position = 0;
    double sample_time = 0;
    UINT32 capacity = 0;
    IAudioRenderClient *render_client = NULL;
    VolumeMeter *meter = NULL;
    IAudioClient *audio_client = NULL;
    float top = 0, own_volume = 0;
    ULONGLONG next = GetTickCount64() + 5000;
    int said = 0;
    while (unit->running) {
        if (!audio_client) {
            audio_client = open_client(unit, &render_client, event, &capacity, &meter);
            if (!audio_client) {
                Sleep(500);
                continue;
            }
            LOG_INFO("audio: playing through the Windows default output, %.0f Hz, %u channel %s source", format.rate,
                     format.channels, planar ? "planar" : "interleaved");
        }
        WaitForSingleObject(event, 200);
        UINT32 queued_frames = 0;
        HRESULT result = IAudioClient_GetCurrentPadding(audio_client, &queued_frames);
        UINT32 want = SUCCEEDED(result) && capacity > queued_frames ? capacity - queued_frames : 0;
        BYTE *destination = NULL;
        if (want) {
            result = IAudioRenderClient_GetBuffer(render_client, want, &destination);
        }
        if (FAILED(result)) {
            LOG_WARNING("audio: output lost (%#lx), reopening", result);
            IAudioRenderClient_Release(render_client);
            if (meter) {
                meter->v->Release(meter);
            }
            IAudioClient_Release(audio_client);
            audio_client = NULL;
            Sleep(200);
            continue;
        }
        if (!want) {
            continue;
        }
        float *output = (float *)destination;
        for (UINT32 i = 0; i < want;) {
            if (!have) {
                AudioBufferList buffer_list = {.count = buffer_count};
                for (uint32_t k = 0; k < buffer_count; k++) {
                    buffer_list.buffers[k].ch = planar ? 1 : format.channels;
                    buffer_list.buffers[k].bytes = bytes;
                    buffer_list.buffers[k].data = sample_memory + k * bytes;
                }
                memset(sample_memory, 0, (size_t)buffer_count * bytes);
                AudioTime time_stamp = {
                    .sample_time = sample_time, .host_time = mach_time_now(), .scalar = 1, .flags = 7};
                uint32_t flags = 0;
                int error = 0;
                if (unit->callback) {
                    error = unit->callback(unit->callback_context, &flags, &time_stamp, 0, period_frames, &buffer_list);
                } else if (unit->device_callback) {
                    AudioBufferList none = {0};
                    error = unit->device_callback(OBJ_DEVICE, &time_stamp, &none, &time_stamp, &buffer_list,
                                                  &time_stamp, unit->client);
                }
                int silent = error != 0 || (flags & 0x10);
                for (uint32_t k = 0; k < period_frames; k++) {
                    for (int channel = 0; channel < 2; channel++) {
                        float sample_value = silent ? 0 : read_sample(&format, &buffer_list, channel, k);
                        ring[k * 2 + channel] = sample_value;
                        if (fabsf(sample_value) > own_volume) {
                            own_volume = fabsf(sample_value);
                        }
                    }
                }
                sample_time += period_frames;
                have = period_frames;
                read_position = 0;
            }
            uint32_t count = have < want - i ? have : want - i;
            memcpy(output + i * 2, ring + read_position * 2, count * 8);
            i += count;
            read_position += count;
            have -= count;
        }
        IAudioRenderClient_ReleaseBuffer(render_client, want, 0);
        if (meter) {
            float peak = 0;
            meter->v->Peak(meter, &peak);
            if (peak > top) {
                top = peak;
            }
        }
        if (GetTickCount64() > next) {
            if (own_volume > 0.0005f && said < 5) {
                said++;
                LOG_INFO("audio: sound is playing, app peak %.3f, Windows output peak %.3f", own_volume, top);
            }
            own_volume = top = 0;
            next = GetTickCount64() + 5000;
        }
    }
    if (audio_client) {
        IAudioClient_Stop(audio_client);
        IAudioRenderClient_Release(render_client);
        if (meter) {
            meter->v->Release(meter);
        }
        IAudioClient_Release(audio_client);
    }
    free(sample_memory);
    free(ring);
    CloseHandle(event);
    CoUninitialize();
    InterlockedExchange(&unit->alive, 0);
    WakeByAddressAll((void *)&unit->alive);
    return NULL;
}

static int start_unit(SoundUnit *unit) {
    if (InterlockedExchange(&unit->running, 1)) {
        return 0;
    }
    if (unit->format.id != FOUR_CHARS('l', 'p', 'c', 'm') || !unit->format.channels || !unit->format.bits_per_channel) {
        unit->running = 0;
        return -10868;
    }
    static uint64_t create_thread, detach_thread;
    if (!create_thread) {
        create_thread = find_mac_function("/usr/lib/system/libsystem_pthread.dylib", "_pthread_create");
        detach_thread = find_mac_function("/usr/lib/system/libsystem_pthread.dylib", "_pthread_detach");
    }
    uint64_t pthread = 0;
    unit->alive = 1;
    if (((MacFunction4)create_thread)((uint64_t)&pthread, 0, (uint64_t)playback_thread, (uint64_t)unit) & 0xFFFFFFFF) {
        unit->alive = unit->running = 0;
        return -1;
    }
    ((MacFunction1)detach_thread)(pthread);
    return 0;
}

static int stop_unit(SoundUnit *unit) {
    unit->running = 0;
    for (LONG expected = 1; unit->alive;) {
        if (!WaitOnAddress(&unit->alive, &expected, 4, 2000)) {
            break;
        }
    }
    return 0;
}

static char g_component;

static MAC void *hook_component_find_next(void *prev, const uint32_t *desc) {
    LOG_INFO("audio: looking for a '%.4s' unit", (char[4]){desc[1] >> 24, desc[1] >> 16, desc[1] >> 8, desc[1]});
    return !prev && (!desc[0] || desc[0] == FOUR_CHARS('a', 'u', 'o', 'u')) ? &g_component : NULL;
}

static MAC int hook_component_new(void *comp, SoundUnit **out) {
    if (comp != &g_component) {
        return -3000;
    }
    SoundUnit *unit = calloc(1, sizeof *unit);
    unit->format = device_format();
    unit->max_frames = PERIOD;
    *out = unit;
    return 0;
}

static MAC int hook_component_dispose(SoundUnit *unit) {
    stop_unit(unit);
    if (!unit->alive) {
        free(unit);
    }
    return 0;
}

static MAC int hook_unit_ok(SoundUnit *unit) {
    (void)unit;
    return 0;
}

static MAC int hook_unit_start(SoundUnit *unit) {
    return start_unit(unit);
}

static MAC int hook_unit_stop(SoundUnit *unit) {
    return stop_unit(unit);
}

static MAC int hook_unit_set_property(SoundUnit *unit, uint32_t id, uint32_t scope, uint32_t elem, const void *data,
                                      uint32_t count) {
    switch (id) {
        case 8:
            if (count < 40) {
                return BAD_SIZE;
            }
            if (elem == 0) {
                if (unit->running) {
                    return -10863;
                }
                unit->format = *(const AudioFormat *)data;
                const AudioFormat *format = data;
                LOG_INFO("audio: app format %.0f Hz, %u ch, %u bit, flags %#x", format->rate, format->channels,
                         format->bits_per_channel, format->flags);
            }
            return 0;
        case 23:
            if (count < 16) {
                return BAD_SIZE;
            }
            unit->callback = ((RenderCallback *)data)[0];
            unit->callback_context = ((void **)data)[1];
            return 0;
        case 14:
            if (count >= 4) {
                unit->max_frames = *(const uint32_t *)data;
            }
            return 0;
        case 2003:
            return elem == 1 && count >= 4 && *(const uint32_t *)data ? BAD_PROP : 0;
    }
    LOG_TRACE("audio: unit property %u set (scope %u, element %u)", id, scope, elem);
    return 0;
}

static int copy_property(void *data, uint32_t *size_inout, const void *context, uint32_t source_size) {
    if (!size_inout) {
        return BAD_SIZE;
    }
    if (data) {
        if (*size_inout < source_size) {
            return BAD_SIZE;
        }
        memcpy(data, context, source_size);
    }
    *size_inout = source_size;
    return 0;
}

static MAC int hook_unit_get_property(SoundUnit *unit, uint32_t id, uint32_t scope, uint32_t elem, void *data,
                                      uint32_t *size_inout) {
    uint32_t value = 0;
    double zero = 0;
    AudioFormat format = device_format();
    switch (id) {
        case 8:
            return copy_property(data, size_inout, elem == 0 && scope == 1 ? &unit->format : &format, 40);
        case 14:
            value = unit->max_frames;
            return copy_property(data, size_inout, &value, 4);
        case 12:
        case 20:
            return copy_property(data, size_inout, &zero, 8);
        case 2000:
            value = OBJ_DEVICE;
            return copy_property(data, size_inout, &value, 4);
        case 2001:
            value = unit->running != 0;
            return copy_property(data, size_inout, &value, 4);
        case 2003:
        case 2006:
            value = elem == 0;
            return copy_property(data, size_inout, &value, 4);
    }
    return BAD_PROP;
}

static MAC int hook_unit_property_info(SoundUnit *unit, uint32_t id, uint32_t scope, uint32_t elem,
                                       uint32_t *size_inout, uint8_t *w) {
    uint32_t property_size = 0;
    int error = hook_unit_get_property(unit, id, scope, elem, NULL, &property_size);
    if (!error) {
        if (size_inout) {
            *size_inout = property_size;
        }
        if (w) {
            *w = 1;
        }
    }
    return error;
}

static MAC int hook_unit_render(SoundUnit *unit, uint32_t *flags_out, const AudioTime *time_stamp, uint32_t bus,
                                uint32_t frames, AudioBufferList *buffer_list) {
    (void)unit;
    (void)flags_out;
    (void)time_stamp;
    (void)bus;
    (void)frames;
    (void)buffer_list;
    return -10863;
}

static uint64_t make_mac_string(const char *text) {
    static uint64_t create_string;
    if (!create_string) {
        create_string = find_mac_function(LIBRARY_CORE_FOUNDATION, "_CFStringCreateWithCString");
    }
    return ((MacFunction3)create_string)(0, (uint64_t)text, 0x08000100);
}

static int read_device_property(uint32_t object, const PropertyAddress *property, uint32_t *n, void *d) {
    {
        static uint32_t seen[128];
        static int nanoseconds;
        uint32_t k = property->selector ^ object;
        int i = 0;
        while (i < nanoseconds && seen[i] != k) {
            i++;
        }
        if (i == nanoseconds && nanoseconds < 128) {
            seen[nanoseconds++] = k;
            LOG_INFO("audio: asked object %u for '%c%c%c%c'", object, property->selector >> 24,
                     (property->selector >> 16) & 255, (property->selector >> 8) & 255, property->selector & 255);
        }
    }
    uint32_t v, out = property->scope != FOUR_CHARS('i', 'n', 'p', 't');
    uint64_t s;
    AudioFormat format = device_format();
    double range[2] = {g_sample_rate, g_sample_rate};
#define RETURN_U32(x) return v = (x), copy_property(d, n, &v, 4)
#define RETURN_STRING(x)                   \
    do {                                   \
        if (!d) {                          \
            *n = 8;                        \
            return 0;                      \
        }                                  \
        s = make_mac_string(x);            \
        return copy_property(d, n, &s, 8); \
    } while (0)
    if (object == OBJ_SYSTEM) {
        switch (property->selector) {
            case FOUR_CHARS('d', 'e', 'v', '#'):
            case FOUR_CHARS('d', 'O', 'u', 't'):
            case FOUR_CHARS('s', 'O', 'u', 't'):
                RETURN_U32(OBJ_DEVICE);
            case FOUR_CHARS('d', 'I', 'n', ' '):
                RETURN_U32(0);
            case FOUR_CHARS('r', 'n', 'l', 'p'):
                return 0;
        }
    }
    if (object == OBJ_DEVICE) {
        switch (property->selector) {
            case FOUR_CHARS('l', 'n', 'a', 'm'):
                RETURN_STRING("Windows default output");
            case FOUR_CHARS('u', 'i', 'd', ' '):
                RETURN_STRING("macload-windows-output");
            case FOUR_CHARS('m', 'u', 'i', 'd'):
                RETURN_STRING("macload-output");
            case FOUR_CHARS('l', 'm', 'a', 'k'):
                RETURN_STRING("Windows");
            case FOUR_CHARS('n', 'a', 'm', 'e'):
                return copy_property(d, n, "Windows default output", 23);
            case FOUR_CHARS('s', 't', 'm', '#'):
                if (!out) {
                    *n = 0;
                    return 0;
                }
                RETURN_U32(OBJ_STREAM);
            case FOUR_CHARS('s', 'l', 'a', 'y'): {
                AudioBufferList buffer_list = {.count = out};
                buffer_list.buffers[0].ch = 2;
                buffer_list.buffers[0].bytes = PERIOD * 8;
                return copy_property(d, n, &buffer_list, out ? 24 : 8);
            }
            case FOUR_CHARS('n', 's', 'r', 't'):
            case FOUR_CHARS('a', 's', 'r', 't'):
                return copy_property(d, n, &g_sample_rate, 8);
            case FOUR_CHARS('n', 's', 'r', '#'):
                return copy_property(d, n, range, 16);
            case FOUR_CHARS('f', 's', 'i', 'z'):
                RETURN_U32(PERIOD);
            case FOUR_CHARS('f', 's', 'z', '#'):
                range[0] = range[1] = PERIOD;
                return copy_property(d, n, range, 16);
            case FOUR_CHARS('l', 't', 'n', 'c'):
            case FOUR_CHARS('s', 'a', 'f', 't'):
            case FOUR_CHARS('h', 'i', 'd', 'n'):
            case FOUR_CHARS('c', 'l', 'k', 'd'):
                RETURN_U32(0);
            case FOUR_CHARS('l', 'i', 'v', 'n'):
            case FOUR_CHARS('d', 'f', 'l', 't'):
            case FOUR_CHARS('s', 'f', 'l', 't'):
                RETURN_U32(out);
            case FOUR_CHARS('g', 'o', 'i', 'n'):
            case FOUR_CHARS('g', 'o', 'n', 'e'):
                RETURN_U32(1);
            case FOUR_CHARS('t', 'r', 'a', 'n'):
                RETURN_U32(FOUR_CHARS('b', 'l', 't', 'n'));
            case FOUR_CHARS('d', 'c', 'h', '2'): {
                uint32_t words[2] = {1, 2};
                return copy_property(d, n, words, 8);
            }
            case FOUR_CHARS('s', 'r', 'n', 'd'): {
                uint32_t words[8] = {0x00650002, 0, 0};
                return copy_property(d, n, words, 32);
            }
            case FOUR_CHARS('s', 'f', 'm', 't'):
            case FOUR_CHARS('p', 'f', 't', ' '):
                return copy_property(d, n, &format, 40);
            case FOUR_CHARS('c', 'l', 'a', 's'):
            case FOUR_CHARS('b', 'c', 'l', 's'):
                RETURN_U32(FOUR_CHARS('a', 'd', 'e', 'v'));
            case FOUR_CHARS('o', 'w', 'n', 'd'):
                RETURN_U32(OBJ_SYSTEM);
        }
    }
    if (object == OBJ_STREAM) {
        switch (property->selector) {
            case FOUR_CHARS('s', 'd', 'i', 'r'):
            case FOUR_CHARS('l', 't', 'n', 'c'):
                RETURN_U32(0);
            case FOUR_CHARS('s', 'c', 'h', 'n'):
            case FOUR_CHARS('s', 'a', 'c', 't'):
                RETURN_U32(1);
            case FOUR_CHARS('t', 'e', 'r', 'm'):
                RETURN_U32(FOUR_CHARS('s', 'p', 'k', 'r'));
            case FOUR_CHARS('s', 'f', 'm', 't'):
            case FOUR_CHARS('p', 'f', 't', ' '):
                return copy_property(d, n, &format, 40);
            case FOUR_CHARS('s', 'f', 'm', 'a'):
            case FOUR_CHARS('p', 'f', 't', 'a'): {
                struct {
                    AudioFormat f;
                    double r[2];
                } x = {format, {g_sample_rate, g_sample_rate}};

                return copy_property(d, n, &x, sizeof x);
            }
            case FOUR_CHARS('o', 'w', 'n', 'd'):
                RETURN_U32(OBJ_DEVICE);
        }
    }
    LOG_TRACE("audio: object %u has no property '%c%c%c%c'", object, property->selector >> 24,
              (property->selector >> 16) & 255, (property->selector >> 8) & 255, property->selector & 255);
    return NOT_FOUND;
}

static MAC int hook_object_get(uint32_t object, const PropertyAddress *property, uint32_t qualifier_size,
                               const void *qualifier, uint32_t *size_inout, void *data) {
    (void)qualifier_size;
    (void)qualifier;
    return read_device_property(object, property, size_inout, data);
}

static MAC int hook_object_size(uint32_t object, const PropertyAddress *property, uint32_t qualifier_size,
                                const void *qualifier, uint32_t *size_inout) {
    (void)qualifier_size;
    (void)qualifier;
    *size_inout = 0;
    return read_device_property(object, property, size_inout, NULL);
}

static MAC uint8_t hook_object_has(uint32_t object, const PropertyAddress *property) {
    uint32_t count = 0;
    return read_device_property(object, property, &count, NULL) == 0;
}

static MAC int hook_object_settable(uint32_t object, const PropertyAddress *property, uint8_t *w) {
    uint32_t count = 0;
    int error = read_device_property(object, property, &count, NULL);
    *w = 0;
    return error;
}

static MAC int hook_object_set(uint32_t object, const PropertyAddress *property, uint32_t qualifier_size,
                               const void *qualifier, uint32_t count, const void *data) {
    (void)object;
    (void)property;
    (void)qualifier_size;
    (void)qualifier;
    (void)count;
    (void)data;
    return 0;
}

static MAC int hook_object_listen(uint32_t object, const PropertyAddress *property, void *callback, void *data) {
    (void)object;
    (void)property;
    (void)callback;
    (void)data;
    return 0;
}

static MAC int hook_device_create_io(uint32_t device, DeviceCallback callback, void *client, SoundUnit **id) {
    if (device != OBJ_DEVICE) {
        return (int)FOUR_CHARS('!', 'd', 'e', 'v');
    }
    SoundUnit *unit = calloc(1, sizeof *unit);
    unit->format = device_format();
    unit->device_callback = callback;
    unit->client = client;
    unit->max_frames = PERIOD;
    *id = unit;
    return 0;
}

static MAC int hook_device_destroy_io(uint32_t device, SoundUnit *unit) {
    (void)device;
    return hook_component_dispose(unit);
}

static MAC int hook_device_start(uint32_t device, SoundUnit *unit) {
    (void)device;
    return unit ? start_unit(unit) : 0;
}

static MAC int hook_device_stop(uint32_t device, SoundUnit *unit) {
    (void)device;
    return unit ? stop_unit(unit) : 0;
}

static double g_tone_phase;
static volatile LONG g_tone_calls;
static uint64_t g_tone_unit;

static MAC int play_test_tone(void *callback_context, uint32_t *flags_out, const AudioTime *time_stamp, uint32_t bus,
                              uint32_t count, AudioBufferList *buffer_list) {
    (void)flags_out;
    (void)time_stamp;
    (void)bus;
    g_tone_calls++;
    g_tone_unit = ((MacFunction0)find_mac_function("/usr/lib/system/libsystem_pthread.dylib", "_pthread_self"))();
    for (uint32_t i = 0; i < count; i++, g_tone_phase += 440 * 2 * 3.14159265 / 44100) {
        float sample_value = (float)sin(g_tone_phase) * 0.06f;
        if (callback_context) {
            for (uint32_t channel = 0; channel < buffer_list->count; channel++) {
                ((float *)buffer_list->buffers[channel].data)[i] = sample_value;
            }
        } else {
            ((int16_t *)buffer_list->buffers[0].data)[i * 2] = ((int16_t *)buffer_list->buffers[0].data)[i * 2 + 1] =
                (int16_t)(sample_value * 32767);
        }
    }
    return 0;
}

static MAC void audio_test(void *ctx);

static DWORD WINAPI audio_test_later(LPVOID context) {
    (void)context;
    Sleep(8000);
    run_on_main_queue(0, audio_test, NULL);
    return 0;
}

static MAC void audio_test(void *context) {
    static SoundUnit *unit;
    static int step;
    (void)context;
#define TOOLBOX_FUNCTION(n) find_mac_function(LIBRARY_AUDIO_TOOLBOX, n)
    if (unit) {
        ((MacFunction1)TOOLBOX_FUNCTION("_AudioOutputUnitStop"))((uint64_t)unit);
        LOG_INFO("audio test: step %d, %ld callbacks, pthread %#llx, stopped cleanly %d", step, g_tone_calls,
                 (unsigned long long)g_tone_unit, !unit->alive);
        ((MacFunction1)TOOLBOX_FUNCTION("_AudioComponentInstanceDispose"))((uint64_t)unit);
        unit = NULL;
        g_tone_calls = 0;
    }
    if (step == 2) {
        return;
    }
    uint32_t desc[5] = {FOUR_CHARS('a', 'u', 'o', 'u'), FOUR_CHARS('d', 'e', 'f', ' '), FOUR_CHARS('a', 'p', 'p', 'l')};
    uint64_t component = ((MacFunction2)TOOLBOX_FUNCTION("_AudioComponentFindNext"))(0, (uint64_t)desc);
    ((MacFunction2)TOOLBOX_FUNCTION("_AudioComponentInstanceNew"))(component, (uint64_t)&unit);
    AudioFormat format = step ? (AudioFormat){44100, FOUR_CHARS('l', 'p', 'c', 'm'), 0x29, 4, 1, 4, 2, 32, 0}
                              : (AudioFormat){44100, FOUR_CHARS('l', 'p', 'c', 'm'), 0xC, 4, 1, 4, 2, 16, 0};

    struct {
        RenderCallback p;
        void *r;
    } callback = {play_test_tone, step ? unit : NULL};

    ((MacFunction6)TOOLBOX_FUNCTION("_AudioUnitSetProperty"))((uint64_t)unit, 8, 1, 0, (uint64_t)&format, 40);
    ((MacFunction6)TOOLBOX_FUNCTION("_AudioUnitSetProperty"))((uint64_t)unit, 23, 1, 0, (uint64_t)&callback, 16);
    ((MacFunction1)TOOLBOX_FUNCTION("_AudioUnitInitialize"))((uint64_t)unit);
    ((MacFunction1)TOOLBOX_FUNCTION("_AudioOutputUnitStart"))((uint64_t)unit);
    step++;
    run_on_main_queue(6000, audio_test, NULL);
}

void install_audio_hooks(void) {
    if (getenv("ROBLOX_TEST_SOUND")) {
        CloseHandle(CreateThread(0, 0, audio_test_later, 0, 0, 0));
    }

    struct {
        const char *lib, *n;
        void *f;
    } h[] = {
        {LIBRARY_AUDIO_TOOLBOX, "_AudioComponentFindNext", hook_component_find_next},
        {LIBRARY_AUDIO_TOOLBOX, "_AudioComponentInstanceNew", hook_component_new},
        {LIBRARY_AUDIO_TOOLBOX, "_AudioComponentInstanceDispose", hook_component_dispose},
        {LIBRARY_AUDIO_TOOLBOX, "_AudioUnitInitialize", hook_unit_ok},
        {LIBRARY_AUDIO_TOOLBOX, "_AudioUnitUninitialize", hook_unit_stop},
        {LIBRARY_AUDIO_TOOLBOX, "_AudioOutputUnitStart", hook_unit_start},
        {LIBRARY_AUDIO_TOOLBOX, "_AudioOutputUnitStop", hook_unit_stop},
        {LIBRARY_AUDIO_TOOLBOX, "_AudioUnitSetProperty", hook_unit_set_property},
        {LIBRARY_AUDIO_TOOLBOX, "_AudioUnitGetProperty", hook_unit_get_property},
        {LIBRARY_AUDIO_TOOLBOX, "_AudioUnitGetPropertyInfo", hook_unit_property_info},
        {LIBRARY_AUDIO_TOOLBOX, "_AudioUnitRender", hook_unit_render},
        {LIBRARY_CORE_AUDIO, "_AudioObjectGetPropertyData", hook_object_get},
        {LIBRARY_CORE_AUDIO, "_AudioObjectGetPropertyDataSize", hook_object_size},
        {LIBRARY_CORE_AUDIO, "_AudioObjectHasProperty", hook_object_has},
        {LIBRARY_CORE_AUDIO, "_AudioObjectIsPropertySettable", hook_object_settable},
        {LIBRARY_CORE_AUDIO, "_AudioObjectSetPropertyData", hook_object_set},
        {LIBRARY_CORE_AUDIO, "_AudioObjectAddPropertyListener", hook_object_listen},
        {LIBRARY_CORE_AUDIO, "_AudioObjectRemovePropertyListener", hook_object_listen},
        {LIBRARY_CORE_AUDIO, "_AudioDeviceCreateIOProcID", hook_device_create_io},
        {LIBRARY_CORE_AUDIO, "_AudioDeviceDestroyIOProcID", hook_device_destroy_io},
        {LIBRARY_CORE_AUDIO, "_AudioDeviceStart", hook_device_start},
        {LIBRARY_CORE_AUDIO, "_AudioDeviceStop", hook_device_stop},
    };

    for (size_t i = 0; i < sizeof h / sizeof *h; i++) {
        replace_mac_function(h[i].lib, h[i].n, h[i].f);
    }
}
