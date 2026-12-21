#!/bin/sh
set -e
cd "$(dirname "$0")"

mac_files="../../mac-native-data"
libraries="-lntdll -lsynchronization -lbcrypt -lws2_32 -liphlpapi -lgdi32 -luser32 -lole32 -lshell32 -lwindowscodecs -luuid -ladvapi32 -lwinhttp -lcabinet -lcomctl32 -lwinmm"
flags="-isystem third_party/webview2 -Isrc/include -Isrc/kernel -Isrc/web -Isrc/app -O2 -Wall -Wno-unused-function -std=gnu11"
sources=$(find src -name '*.c' -o -name '*.S')

object_path() {
    echo "$1/$(basename "$2" | sed 's/\.[cS]$//').o"
}

needs_compile() {
    [ ! -f "$2" ] || [ -n "$(find "$1" src -newer "$2" \( -path "$1" -o -name '*.h' -o -name '*.inc' \) | head -1)" ]
}

compile_all() {
    for source in $sources; do
        object=$(object_path "$1" "$source")
        if needs_compile "$source" "$object"; then echo "$source $object"; fi
    done | xargs -r -P 8 -L 1 sh -c "gcc $flags $2 -c \"\$0\" -o \"\$1\""
}

all_objects() {
    for source in $sources; do object_path "$1" "$source"; done
}

mkdir -p build/dev build/release dist
[ -f build/app.ico ] || python tools/make_icon.py "$mac_files/root/Applications/Roblox.app/Contents/Resources/AppIcon.icns" build/app.ico
[ -f data/software_graphics.bin ] || python tools/get_software_graphics.py data/software_graphics.bin
[ -f data/commpage.bin ] || cp "$mac_files/commpage.bin" data/

make_opengl_import_library() {
    { echo "LIBRARY opengl32.dll"; echo "EXPORTS"
      nm "$1"/*.o | sed -n 's/.* U \(__imp_\)\{0,1\}\(w\{0,1\}gl[A-Z][A-Za-z0-9]*\)$/\2/p' | sort -u; } > "$1/opengl32.def"
    dlltool -d "$1/opengl32.def" --output-delaylib "$1/libopengl32_when_used.a"
}

compile_all build/dev "-g"
compile_all build/release ""
make_opengl_import_library build/dev
make_opengl_import_library build/release
(cd src/app && windres dev.rc -O coff -o ../../build/dev/dev.res && windres app.rc -O coff -o ../../build/release/app.res)
gcc -o build/RobloxTest.exe $(all_objects build/dev) build/dev/dev.res build/dev/libopengl32_when_used.a -ldelayimp $libraries
gcc -mwindows -static -s -o build/Roblox.exe $(all_objects build/release) build/release/app.res build/release/libopengl32_when_used.a -ldelayimp $libraries
echo "built build/RobloxTest.exe and build/Roblox.exe"
