import struct, sys

d = open(sys.argv[1], "rb").read()
n = struct.unpack_from("<I", d, 16)[0]
o = 32
secs = {}
segs = []
for _ in range(n):
    c, s = struct.unpack_from("<II", d, o)
    if c == 25:
        vm, vs, fo, fs = struct.unpack_from("<QQQQ", d, o + 24)
        segs.append((vm, vs, fo))
        for k in range(struct.unpack_from("<I", d, o + 64)[0]):
            q = o + 72 + k * 80
            secs[d[q : q + 16].rstrip(b"\x00").decode()] = struct.unpack_from("<QQ", d, q + 32)
    o += s


def off(a):
    for vm, vs, fo in segs:
        if vm <= a < vm + vs:
            return a - vm + fo


def q(a):
    return struct.unpack_from("<Q", d, off(a))[0]


def cs(a):
    i = off(a)
    return d[i : d.index(b"\x00", i)].decode()


a, s = secs["__objc_classlist"]
for i in range(s // 8):
    c = q(a + 8 * i)
    for cls, sign in ((c, "-"), (q(c), "+")):
        ro = q(cls + 32) & ~7
        ml = q(ro + 32)
        if not ml:
            continue
        es, cnt = struct.unpack_from("<II", d, off(ml))
        es &= 65532
        for k in range(cnt):
            print(hex(q(ml + 8 + k * es + 16)), f"{sign}[{cs(q(ro + 24))}/{cs(q(ml + 8 + k * es))}]")
