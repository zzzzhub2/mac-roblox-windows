import os
import sys

from pack_format import CHUNK, MAGIC, TRAILER, compress, decompress

COPY_SIZE = 1 << 24


def read_trailer(packed_file, file_size):
    packed_file.seek(file_size - TRAILER.size)
    trailer = TRAILER.unpack(packed_file.read(TRAILER.size))
    assert trailer[0] == MAGIC, "this .exe does not carry the Mac files"
    return trailer


def move_chunks(index, chunk_count, distance):
    for position in range(0, chunk_count * CHUNK.size, CHUNK.size):
        offset, packed_size, size = CHUNK.unpack_from(index, position)
        CHUNK.pack_into(index, position, offset + distance, packed_size, size)


def copy_bytes(source, target, count):
    while count:
        data = source.read(min(count, COPY_SIZE))
        target.write(data)
        count -= len(data)


def main():
    if len(sys.argv) != 4:
        sys.exit("usage: python replace_program.py <new program> <old packed .exe> <new packed .exe>")
    program_path, old_path, new_path = sys.argv[1:]
    with open(program_path, "rb") as program_file:
        program = program_file.read()
    with open(old_path, "rb") as old_file, open(new_path, "xb") as new_file:
        magic, index_offset, packed_size, index_size, chunks, files, total, version = read_trailer(
            old_file, os.path.getsize(old_path)
        )
        old_file.seek(index_offset)
        index = bytearray(decompress(old_file.read(packed_size), index_size))
        first_chunk = CHUNK.unpack_from(index)[0]
        distance = len(program) - first_chunk
        move_chunks(index, chunks, distance)
        packed_index = compress(bytes(index))
        new_file.write(program)
        old_file.seek(first_chunk)
        copy_bytes(old_file, new_file, index_offset - first_chunk)
        new_file.write(packed_index)
        new_file.write(
            TRAILER.pack(
                magic, index_offset + distance, len(packed_index), index_size, chunks, files, total, version
            )
        )
    print(f"{new_path}: {os.path.getsize(new_path) / 1e6:.0f} MB")


if __name__ == "__main__":
    main()
