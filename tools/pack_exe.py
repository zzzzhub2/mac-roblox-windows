import hashlib
import os
import re
import sys
from concurrent.futures import ThreadPoolExecutor

from pack_format import CHUNK, CHUNK_SIZE, FILE, MAGIC, PIECE, TRAILER, compress

FOLDERS = ("root", "dyld-mini")
NOT_NEEDED = re.compile(
    r"shaders_metal_osx\.pack$|RobloxPlayerInstaller\.app/"
    r"|SystemAppearance\.bundle/.*(Dark|AX|Graphite|VisibleBezels)[^/]*\.car$"
    r"|SkyLight\.framework/.*/CursorAsset"
)
PRIVATE = ("root/Users", "root/tmp", "root/Library/Caches", "root/etc/resolv.conf")
READ_SIZE = 65536
SPARSE_FILE_SIZE = 64 << 20


def is_packed(name):
    return not (NOT_NEEDED.search(name) or name.startswith(PRIVATE) or "player" in name.split("/")[:3])


def find_files(mac_files):
    names = []
    for top in FOLDERS:
        for folder, _, file_names in os.walk(os.path.join(mac_files, top)):
            for file_name in file_names:
                name = os.path.relpath(os.path.join(folder, file_name), mac_files).replace("\\", "/")
                if is_packed(name):
                    names.append(name)
    return sorted(names, key=lambda name: (name.split("/")[0], os.path.splitext(name)[1], name))


class ChunkWriter:
    def __init__(self):
        self.chunks = []
        self.current = bytearray()
        self.total = 0

    def finish_chunk(self):
        if self.current:
            self.chunks.append(bytes(self.current))
            self.current = bytearray()

    def add(self, data, file_offset, pieces):
        while data:
            part = data[: CHUNK_SIZE - len(self.current)]
            last = pieces[-1] if pieces else None
            continues_last = (
                last
                and last[1] == len(self.chunks)
                and last[0] + last[3] == file_offset
                and last[2] + last[3] == len(self.current)
            )
            if continues_last:
                last[3] += len(part)
            else:
                pieces.append([file_offset, len(self.chunks), len(self.current), len(part)])
            self.current += part
            self.total += len(part)
            file_offset += len(part)
            data = data[len(part) :]
            if len(self.current) == CHUNK_SIZE:
                self.finish_chunk()


def add_file(path, writer):
    size, pieces, offset = os.path.getsize(path), [], 0
    with open(path, "rb") as file:
        while data := file.read(READ_SIZE):
            is_gap = size > SPARSE_FILE_SIZE and not data.strip(b"\0")
            if not is_gap:
                writer.add(data, offset, pieces)
            offset += len(data)
    return size, pieces


def main():
    if len(sys.argv) != 4:
        sys.exit("usage: python pack_exe.py <program> <mac-native-data> <packed .exe>")
    program_path, mac_files, output_path = sys.argv[1:]
    mac_files = "\\\\?\\" + os.path.abspath(mac_files)
    names, writer = find_files(mac_files), ChunkWriter()
    records = []
    for name in names:
        size, pieces = add_file(os.path.join(mac_files, name.replace("/", "\\")), writer)
        encoded_name = name.encode()
        records.append(FILE.pack(len(pieces), size, len(encoded_name)) + encoded_name)
        records += [PIECE.pack(*piece) for piece in pieces]
    writer.finish_chunk()
    print(f"{len(names)} files, {writer.total / 1e6:.0f} MB in {len(writer.chunks)} chunks", flush=True)

    with ThreadPoolExecutor(4) as workers:
        packed_chunks = list(workers.map(lambda chunk: compress(chunk, CHUNK_SIZE), writer.chunks))
    with open(program_path, "rb") as program_file:
        program = program_file.read()
    version, offset, index = hashlib.sha256(), len(program), []
    for chunk, packed in zip(writer.chunks, packed_chunks):
        index.append(CHUNK.pack(offset, len(packed), len(chunk)))
        offset += len(packed)
        version.update(packed)
    index = b"".join(index + records)
    version.update(index)
    packed_index = compress(index)
    unfinished_path = output_path + ".new"
    with open(unfinished_path, "wb") as output:
        output.write(program)
        output.writelines(packed_chunks)
        output.write(packed_index)
        output.write(
            TRAILER.pack(
                MAGIC, offset, len(packed_index), len(index), len(packed_chunks), len(names), writer.total, version.digest()[:8]
            )
        )
    os.replace(unfinished_path, output_path)
    print(f"{output_path}: {os.path.getsize(output_path) / 1e6:.0f} MB")


if __name__ == "__main__":
    main()
