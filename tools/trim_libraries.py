import ctypes, os, struct, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from cache_reader import Cache
import disassemble_library

args = sys.argv[1:]
extra = []
seen = set()
if "--pages" in args:
    i = args.index("--pages")
    seen = {int(x, 16) for x in open(args[i + 1])}
    del args[i : i + 2]
if "--extra" in args:
    i = args.index("--extra")
    extra = args[i + 1 :]
    args = args[:i]
extra = [l for e in extra for l in (open(e).read().split("\n") if os.path.isfile(e) else [e]) if l]
out, apps = (args[0], args[1:])
c = Cache(disassemble_library.CACHE)
PG = 4096
DEP = {12, 2147483672, 2147483679, 2147483683, 32}


def deps(cmds):
    return [b[struct.unpack_from("<I", b, 8)[0] :].split(b"\x00")[0].decode() for k, b in cmds if k in DEP]


def disk(p):
    d = open(p, "rb").read()
    n = struct.unpack_from("<I", d, 16)[0]
    o = 32
    for _ in range(n):
        k, s = struct.unpack_from("<II", d, o)
        yield (k, d[o : o + s])
        o += s


keep = set()
q = ["/usr/lib/dyld"] + extra
for a in apps:
    q += deps(disk(a))
while q:
    p = q.pop()
    if p in keep or p not in c.by_path:
        continue
    keep.add(p)
    q += deps(c.macho(c.by_path[p]))
unrelated = set(
    open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "data", "libraries_to_trim.txt"))
    .read()
    .split()
)
BLK = 65536
thin = []
thin_libs = set()
if seen:
    near = seen | {a - BLK for a in seen} | {a + BLK for a in seen}
    for p in (p for p in keep if p.rsplit("/", 1)[-1] in unrelated):
        for n, vm, vs, _ in c.segments(c.by_path[p]):
            if n != "__TEXT" or vs < 4 * BLK:
                continue
            bl = range(-(-vm // BLK) * BLK, (vm + vs) // BLK * BLK, BLK)
            if sum((b in seen for b in bl)) < 0.25 * len(bl):
                thin_libs.add(p)
                thin += [(b, b + BLK) for b in bl if b not in near and (not vm <= b < vm + BLK)]
    print(f"{len(thin_libs)} libraries thinned by {len(thin) * BLK / 1000000.0:.0f} MB")
drop, lkeep = ([], [])
for p, h in c.images:
    le = None
    blobs = []
    syms = []
    for k, b in c.macho(h):
        if k == 25:
            nm = b[8:24].rstrip(b"\x00")
            vm, vs, fo, fs = struct.unpack_from("<QQQQ", b, 24)
            if nm == b"__LINKEDIT":
                le = (vm, fo)
            elif p not in keep and vs:
                drop.append((vm, vm + vs))
        elif k == 2147483699:
            blobs.append(struct.unpack_from("<II", b, 8))
        elif k in (34, 2147483682):
            v = struct.unpack_from("<10I", b, 8)
            blobs.append((v[8], v[9]))
        elif k == 2:
            so, ns, st, sz = struct.unpack_from("<4I", b, 8)
            syms += [(so, ns * 16), (st, sz)]
        elif k == 11:
            v = struct.unpack_from("<18I", b, 8)
            syms.append((v[12], v[13] * 4))
    at = lambda o, n: (le[0] + o - le[1], le[0] + o - le[1] + n)
    if not le:
        continue
    drop += [at(o, n) for o, n in syms if n]
    (lkeep if p in keep else drop).extend((at(o, n) for o, n in blobs if n))


def sub(a, b, cut):
    for x, y in cut:
        if y <= a or x >= b:
            continue
        if x > a:
            yield (a, x)
        a = max(a, y)
        if a >= b:
            return
    if a < b:
        yield (a, b)


def merge(r):
    o = []
    for a, b in sorted(map(tuple, r)):
        if o and a <= o[-1][1]:
            o[-1][1] = max(o[-1][1], b)
        else:
            o.append([a, b])
    return o


drop = merge(((a, b + 7) for a, b in drop))
drop = merge([(-(-a // PG) * PG, b // PG * PG) for a, b in drop if b // PG * PG > -(-a // PG) * PG] + thin)
thin = merge(thin)


def whole(p, n, vm, vs):
    return sub(vm // PG * PG, -(-(vm + vs) // PG) * PG, thin if n == "__TEXT" and p in thin_libs else [])


need = merge(
    [
        r
        for p in keep
        for n, vm, vs, _ in c.segments(c.by_path[p])
        if n != "__LINKEDIT" and vs
        for r in whole(p, n, vm, vs)
    ]
)
need += merge([(a // PG * PG, -(-b // PG) * PG) for a, b in lkeep])


def names(p):
    for k, b in c.macho(c.by_path[p]):
        if k == 25:
            for i in range(struct.unpack_from("<I", b, 64)[0]):
                if b[72 + 80 * i : 88 + 80 * i].rstrip(b"\x00") == b"__objc_classname":
                    yield struct.unpack_from("<QQ", b, 104 + 80 * i)


nm = [(a // PG * PG, -(-(a + n) // PG) * PG) for p in c.by_path for a, n in names(p) if n]
print(f"names of classes: {sum((b - a for a, b in merge(nm))) / 1000000.0:.1f} MB")
need = merge(
    need
    + [(a, a + BLK) for a in seen]
    + nm
    + [(h // PG * PG, -(-(h + 32 + c.u("I", h + 20)[0]) // PG) * PG) for p, h in c.images]
)
k32 = ctypes.windll.kernel32
k32.CreateFileW.restype = ctypes.c_void_p
os.makedirs(out, exist_ok=True)
total = full = 0
holes = []
for f in c.files:
    ms = sorted((m for m in c.maps if m.file is f), key=lambda m: m.fileoff)
    size = len(f.mm)
    parts = []
    cur = 0
    for m in ms:
        if m.fileoff > cur:
            parts.append((cur, m.fileoff))
        for a, b in list(sub(m.addr, m.addr + m.size, drop)):
            parts.append((m.fileoff + a - m.addr, m.fileoff + b - m.addr))
        for a, b in need:
            a, b = (max(a, m.addr), min(b, m.addr + m.size))
            if a < b:
                parts.append((m.fileoff + a - m.addr, m.fileoff + b - m.addr))
        cur = max(cur, m.fileoff + m.size)
    if cur < size:
        parts.append((cur, size))
    so, sn = struct.unpack_from("<QQ", f.mm, 40)
    if sn and so + sn <= size:
        parts = list((sub2 for a, b in parts for sub2 in sub(a, b, [(so, so + sn)])))
    parts = merge([(a // 65536 * 65536, min(size, -(-b // 65536) * 65536)) for a, b in parts])
    dst = os.path.join(out, os.path.basename(f.path))
    open(dst, "wb").close()
    h = k32.CreateFileW(dst, 3221225472, 0, None, 3, 0, None)
    n = ctypes.c_ulong()
    assert k32.DeviceIoControl(
        ctypes.c_void_p(h), 590020, None, 0, None, 0, ctypes.byref(n), None
    ), "cannot make the file sparse"
    k32.CloseHandle(ctypes.c_void_p(h))
    with open(dst, "r+b") as o:
        o.truncate(size)
        for a, b in parts:
            o.seek(a)
            for x in range(a, b, 1 << 24):
                o.write(f.mm[x : min(b, x + (1 << 24))])
    for m in ms:
        if m.initprot & 4:
            holes += [(m.addr + a - m.fileoff, b - a) for a, b in sub(m.fileoff, m.fileoff + m.size, parts)]
    s = sum((b - a for a, b in parts))
    total += s
    full += size
    print(f"{os.path.basename(dst):34} {s / 1000000.0:7.0f} of {size / 1000000.0:.0f} MB")
print(f"{len(keep)} libraries kept: {total / 1000000000.0:.2f} of {full / 1000000000.0:.2f} GB")
open(os.path.join(out, "holes.bin"), "wb").write(
    b"".join((struct.pack("<QQ", a, n) for a, n in sorted(holes)))
)
print(f"{len(holes)} gaps in code, {sum((n for _, n in holes)) / 1000000000.0:.2f} GB")
