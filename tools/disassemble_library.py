import os, struct, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from cache_reader import Cache
from capstone import Cs, CS_ARCH_X86, CS_MODE_64

CACHE = os.environ.get("DSC") or os.path.join(
    os.path.dirname(os.path.abspath(__file__)), "../../../mac-native-data/dyld-mini/dyld_shared_cache_x86_64h"
)


def uleb(b, i):
    v = s = 0
    while True:
        x = b[i]
        i += 1
        v |= (x & 127) << s
        s += 7
        if x < 128:
            return (v, i)


def trie_of(c, hdr):
    le = None
    tr = None
    for cmd, body in c.macho(hdr):
        if cmd == 25 and body[8:18] == b"__LINKEDIT":
            vm, vs, fo, fs = struct.unpack_from("<QQQQ", body, 24)
            le = (vm, fo)
        if cmd == 2147483699:
            tr = struct.unpack_from("<II", body, 8)
        if cmd in (34, 2147483682) and tr is None:
            v = struct.unpack_from("<10I", body, 8)
            if v[9]:
                tr = (v[8], v[9])
    return c.read(le[0] + tr[0] - le[1], tr[1])


def exports(c, hdr):
    t = trie_of(c, hdr)
    out = []

    def walk(node, pre):
        term, i = uleb(t, node)
        if term:
            j = i
            flags, j = uleb(t, j)
            if flags & 8:
                ordn, j = uleb(t, j)
                out.append((0, pre, flags, "reexport"))
            else:
                off, j = uleb(t, j)
                out.append((hdr + off, pre, flags, ""))
        i += term
        n = t[i]
        i += 1
        for _ in range(n):
            e = t[i : t.index(b"\x00", i)].decode()
            i += len(e) + 1
            off, i = uleb(t, i)
            walk(off, pre + e)

    walk(0, "")
    return out


def main():
    c = Cache(CACHE)
    cmd = sys.argv[1]
    if cmd == "sym":
        a = int(sys.argv[2], 16)
        for p, h in c.images:
            segs = c.segments(h)
            if any((vm <= a < vm + vs for _, vm, vs, _ in segs if _ != "__LINKEDIT")):
                best = max((e for e in exports(c, h) if e[0] <= a), key=lambda e: e[0], default=None)
                print(p, best[1] if best else "?", hex(a - best[0]) if best else "")
                return
        print("not found")
        return
    path = sys.argv[2]
    hdr = c.by_path[path]
    if cmd == "exports":
        flt = sys.argv[3] if len(sys.argv) > 3 else ""
        ex = exports(c, hdr)
        for a, n, f, r in sorted(ex, key=lambda e: e[1]):
            if flt in n:
                print(f"{a:#x} {f:#x} {n} {r}")
        print(len(ex), "exports")
    elif cmd == "dis":
        target = sys.argv[3]
        count = int(sys.argv[4]) if len(sys.argv) > 4 else 60
        if target.startswith("0x"):
            a = int(target, 16)
        else:
            a = next((e[0] for e in exports(c, hdr) if e[1] == target))
        md = Cs(CS_ARCH_X86, CS_MODE_64)
        for k, ins in enumerate(md.disasm(c.read(a, count * 15), a)):
            if k >= count:
                break
            print(f"{ins.address:#x}: {ins.mnemonic} {ins.op_str}")
    elif cmd == "inits":
        for seg, sect, addr, size, flags in c.sections(hdr):
            t = flags & 255
            if t == 9:
                for i in range(size // 8):
                    print(sect, hex(c.u("Q", addr + i * 8)[0]))
            elif t == 22:
                for i in range(size // 4):
                    print(sect, hex(hdr + c.u("I", addr + i * 4)[0]))


if __name__ == "__main__":
    main()
