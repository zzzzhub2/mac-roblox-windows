import os, struct, sys
from multiprocessing import Pool

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from cache_reader import Cache

CACHE = None


def uleb(buf, i):
    v = s = 0
    while True:
        b = buf[i]
        i += 1
        v |= (b & 127) << s
        s += 7
        if b < 128:
            return (v, i)


def function_starts(c, hdr):
    linkedit = None
    fs = None
    text_addr = None
    for cmd, body in c.macho(hdr):
        if cmd == 25:
            seg = body[8:24].split(b"\x00")[0]
            vmaddr, vmsize, fileoff, filesize = struct.unpack_from("<QQQQ", body, 24)
            if seg == b"__LINKEDIT":
                linkedit = (vmaddr, fileoff)
            if seg == b"__TEXT":
                text_addr = vmaddr
        elif cmd == 38:
            fs = struct.unpack_from("<II", body, 8)
    if not (linkedit and fs and fs[1]):
        return []
    addr = linkedit[0] + (fs[0] - linkedit[1])
    raw = c.read(addr, fs[1])
    out, i, cur = ([], 0, text_addr)
    while i < len(raw) and raw[i] != 0:
        d, i = uleb(raw, i)
        cur += d
        out.append(cur)
    return out


def init(path):
    global CACHE
    CACHE = Cache(path)


def scan(job):
    path, hdr = job
    from capstone import Cs, CS_ARCH_X86, CS_MODE_64

    c = CACHE
    md = Cs(CS_ARCH_X86, CS_MODE_64)
    rows = []
    try:
        texts = [s for s in c.sections(hdr) if s[0] == "__TEXT" and s[4] & 2147484672]
    except Exception as e:
        return [("error", 0, 0, path, repr(e))]
    starts = function_starts(c, hdr)
    for _seg, sect, addr, size, _fl in texts:
        code = c.read(addr, size)
        bounds = sorted(set([addr] + [s for s in starts if addr <= s < addr + size] + [addr + size]))
        for a, b in zip(bounds, bounds[1:]):
            chunk = code[a - addr : b - addr]
            if b"e" not in chunk and b"\x0f\x05" not in chunk:
                continue
            pos = 0
            while pos < len(chunk):
                got = False
                for ins in md.disasm(chunk[pos:], a + pos):
                    got = True
                    pos = ins.address - a + ins.size
                    if ins.mnemonic == "syscall":
                        rows.append(("syscall", ins.address, ins.size, path, ""))
                    elif "gs:" in ins.op_str:
                        rows.append(
                            (
                                "gs",
                                ins.address,
                                ins.size,
                                path,
                                f"{ins.mnemonic} {ins.op_str} | {ins.bytes.hex()}",
                            )
                        )
                if not got or pos < len(chunk):
                    pos += 1
    return rows


def main():
    path, out = (sys.argv[1], sys.argv[2])
    workers = int(sys.argv[3]) if len(sys.argv) > 3 else 8
    c = Cache(path)
    jobs = [(p, a) for p, a in c.images]
    n = 0
    with Pool(workers, initializer=init, initargs=(path,)) as pool, open(out, "w") as f:
        for i, rows in enumerate(pool.imap_unordered(scan, jobs, chunksize=8)):
            for kind, addr, ln, img, text in rows:
                f.write(f"{kind}\t{addr:#x}\t{ln}\t{img}\t{text}\n")
                n += 1
            if i % 250 == 0:
                print(f"{i}/{len(jobs)} images, {n} rows", flush=True)
    print(f"done: {n} rows -> {out}")


if __name__ == "__main__":
    main()
