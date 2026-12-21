import sys, os, struct, zlib, collections

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from cache_reader import Cache
import disassemble_library

c = Cache(disassemble_library.CACHE)
DEP = {12: "", 2147483672: "weak", 2147483679: "re", 2147483683: "up", 32: "lazy"}


def deps(cmds):
    return [
        (b[struct.unpack_from("<I", b, 8)[0] :].split(b"\x00")[0].decode(), DEP[k])
        for k, b in cmds
        if k in DEP
    ]


def disk(p):
    d = open(p, "rb").read()
    n = struct.unpack_from("<I", d, 16)[0]
    o = 32
    out = []
    for _ in range(n):
        k, s = struct.unpack_from("<II", d, o)
        out.append((k, d[o : o + s]))
        o += s
    return out


def close(weak):
    seen = set()
    q = [p for a in sys.argv[1:] for p, _ in deps(disk(a))] + ["/usr/lib/dyld"]
    while q:
        p = q.pop()
        if p in seen or p not in c.by_path:
            continue
        seen.add(p)
        q += [d for d, k in deps(c.macho(c.by_path[p])) if weak or k != "weak"]
    return seen


tot = collections.Counter()
sizes = {}
for p, h in c.images:
    s = collections.Counter()
    for n, vm, vs, _ in c.segments(h):
        if n != "__LINKEDIT":
            s[n[:6]] += vs
    sizes[p] = s
    tot.update(s)
print(f"whole cache: {len(c.images)} libraries, code+data {sum(tot.values()) / 1000000000.0:.2f} GB")
for w in (1, 0):
    s = close(w)
    t = collections.Counter()
    for p in s:
        t.update(sizes[p])
    print(
        f"needed ({('with' if w else 'without')} weak links): {len(s)} libraries, {sum(t.values()) / 1000000000.0:.2f} GB",
        {k: round(v / 1000000.0) for k, v in t.most_common(5)},
    )
le = {(vm, vs) for p, h in c.images for n, vm, vs, _ in c.segments(h) if n == "__LINKEDIT"}
print("mappings:")
g = collections.Counter()
for m in c.maps:
    g["".join((x if m.initprot & b else "-" for x, b in (("r", 1), ("w", 2), ("x", 4))))] += m.size
print({k: f"{v / 1000000000.0:.2f} GB" for k, v in g.items()})
