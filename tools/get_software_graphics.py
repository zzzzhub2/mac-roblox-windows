import hashlib
import os
import struct
import subprocess
import sys
import tempfile
import urllib.request

from pack_format import compress

VERSION = "26.3.2"
ARCHIVE = f"mesa3d-{VERSION}-release-msvc.7z"
ADDRESS = f"https://github.com/pal1000/mesa-dist-win/releases/download/{VERSION}/{ARCHIVE}"
SHA256 = "c84f03ab5732298821e9d72c9d459f5301a1f1a98ce9a195f0e5fabfc8056d08"
FILES = ("x64/opengl32.dll", "x64/libgallium_wgl.dll")


def get_archive(folder):
    if len(sys.argv) > 2:
        return os.path.abspath(sys.argv[2])
    path = os.path.join(folder, ARCHIVE)
    print("downloading", ADDRESS, flush=True)
    urllib.request.urlretrieve(ADDRESS, path)
    return path


def check_archive(path):
    with open(path, "rb") as archive:
        if hashlib.file_digest(archive, "sha256").hexdigest() != SHA256:
            sys.exit("the downloaded file is not the expected one")


def main():
    if len(sys.argv) not in (2, 3):
        sys.exit("usage: python get_software_graphics.py <output file> [downloaded archive]")
    windows_tar = os.path.join(os.environ["SystemRoot"], "System32", "tar.exe")
    with tempfile.TemporaryDirectory() as folder:
        archive = get_archive(folder)
        check_archive(archive)
        subprocess.run([windows_tar, "-xf", archive, "-C", folder, *FILES], check=True)
        contents = []
        for name in FILES:
            with open(os.path.join(folder, name), "rb") as file:
                contents.append(file.read())
    packed = struct.pack("<II", *map(len, contents)) + compress(b"".join(contents), 64 << 20)
    with open(sys.argv[1], "wb") as output:
        output.write(packed)
    print(f"{sys.argv[1]}: {len(packed) / 1e6:.1f} MB")


if __name__ == "__main__":
    main()
