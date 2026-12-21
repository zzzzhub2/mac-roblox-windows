import ctypes
import struct

MAGIC = b"MACPACK1"
CHUNK_SIZE = 64 << 20
LZMS = 5
BLOCK_SIZE_SETTING = 1
TRAILER = struct.Struct("<8sQIIIIQ8s")
CHUNK = struct.Struct("<QII")
FILE = struct.Struct("<IQH")
PIECE = struct.Struct("<QIII")

cabinet = ctypes.WinDLL("cabinet")


def compress(data, block_size=None):
    handle, size = ctypes.c_void_p(), ctypes.c_size_t()
    output = ctypes.create_string_buffer(len(data) + 65536)
    assert cabinet.CreateCompressor(LZMS, None, ctypes.byref(handle))
    if block_size:
        value = ctypes.c_uint(block_size)
        assert cabinet.SetCompressorInformation(handle, BLOCK_SIZE_SETTING, ctypes.byref(value), ctypes.c_size_t(4))
    assert cabinet.Compress(
        handle, data, ctypes.c_size_t(len(data)), output, ctypes.c_size_t(len(output)), ctypes.byref(size)
    )
    cabinet.CloseCompressor(handle)
    return output.raw[: size.value]


def decompress(data, unpacked_size):
    handle, size = ctypes.c_void_p(), ctypes.c_size_t()
    output = ctypes.create_string_buffer(unpacked_size)
    assert cabinet.CreateDecompressor(LZMS, None, ctypes.byref(handle))
    assert cabinet.Decompress(
        handle, data, ctypes.c_size_t(len(data)), output, ctypes.c_size_t(unpacked_size), ctypes.byref(size)
    )
    assert size.value == unpacked_size
    cabinet.CloseDecompressor(handle)
    return output.raw
