import struct, sys, re
from capstone import Cs

d = open(sys.argv[1], "rb").read()
B = 4294967296
n = struct.unpack_from("<I", d, 16)[0]
o = 32
segs = []
secs = []
di = None
for _ in range(n):
    c, s = struct.unpack_from("<II", d, o)
    if c == 25:
        segs.append(struct.unpack_from("<QQQQ", d, o + 24))
        for k in range(struct.unpack_from("<I", d, o + 64)[0]):
            q = o + 72 + k * 80
            secs.append(
                (d[q : q + 16].rstrip(b"\x00").decode(),) + struct.unpack_from("<QQIIIIIII", d, q + 32)
            )
    if c == 2:
        sym = struct.unpack_from("<4I", d, o + 8)
    if c == 11:
        ds = struct.unpack_from("<18I", d, o + 8)
    if c in (34, 2147483682):
        di = struct.unpack_from("<10I", d, o + 8)
    o += s


def off(a):
    for vm, vs, fo, fs in segs:
        if vm <= a < vm + fs:
            return a - vm + fo


def sec(a):
    for t in secs:
        if t[1] <= a < t[1] + t[2]:
            return t


def cstr(a):
    f = off(a)
    return d[f : d.index(b"\x00", f)].decode(errors="replace") if f is not None else ""


binds = {}


def uleb(i):
    v = s = 0
    while 1:
        x = d[i]
        i += 1
        v |= (x & 127) << s
        s += 7
        if x < 128:
            return (v, i)


def run(a, z):
    i = a
    e = a + z
    nm = ""
    at = 0
    while i < e:
        x = d[i]
        i += 1
        op = x & 240
        im = x & 15
        if op == 32 or op == 96:
            _, i = uleb(i)
        elif op == 64:
            j = d.index(b"\x00", i)
            nm = d[i:j].decode()
            i = j + 1
        elif op == 112:
            v, i = uleb(i)
            at = segs[im][0] + v
        elif op == 128:
            v, i = uleb(i)
            at = at + v & 2**64 - 1
        elif op == 144:
            binds[at] = nm
            at += 8
        elif op == 160:
            binds[at] = nm
            v, i = uleb(i)
            at = at + 8 + v & 2**64 - 1
        elif op == 176:
            binds[at] = nm
            at += 8 + im * 8
        elif op == 192:
            c, i = uleb(i)
            v, i = uleb(i)
            for _ in range(c):
                binds[at] = nm
                at += 8 + v


run(di[2], di[3])
run(di[6], di[7])


def q(a):
    f = off(a)
    return struct.unpack_from("<Q", d, f)[0] if f else 0


def desc(a, lea):
    if a in binds and (sec(a) or [0])[0] != "__cfstring":
        return binds[a]
    t = sec(a)
    if not t:
        return ""
    nm = t[0]
    if nm == "__objc_selrefs":
        return "@sel " + cstr(q(a))
    if nm == "__objc_classrefs":
        ro = q(q(a) + 32) & ~7
        return "class " + cstr(q(ro + 24))
    if nm == "__cfstring":
        f = off(a)
        return "@" + repr(cstr(q(a + 16)))
    if nm == "__objc_ivar":
        return "ivar %#x" % struct.unpack_from("<I", d, off(a))[0]
    if nm == "__cstring":
        return repr(cstr(a))
    return nm


st = [t for t in secs if t[0] == "__stubs"][0]


def stub(a):
    if st[1] <= a < st[1] + st[2]:
        k = struct.unpack_from("<I", d, ds[12] + 4 * (st[8] + (a - st[1]) // st[9]))[0]
        x = struct.unpack_from("<I", d, sym[0] + 16 * k)[0]
        return cstr_f(sym[2] + x)
    return ""


def cstr_f(f):
    return d[f : d.index(b"\x00", f)].decode()


a = int(sys.argv[2], 16)
al = len(sys.argv) > 4
for i in Cs(3, 8).disasm(d[off(a) : off(a) + int(sys.argv[3], 0)], a):
    s = ""
    if i.op_str.startswith("0x"):
        s = stub(int(i.op_str, 16))
    m = re.search("\\[rip ([+-]) (0x[0-9a-f]+)\\]", i.op_str)
    if m:
        s = desc(i.address + i.size + int(m.group(1) + m.group(2), 16), i.mnemonic == "lea")
    if s.startswith(("_objc_retain", "_objc_release")) or s == "___stack_chk_guard":
        continue
    if al or s or i.mnemonic[0] in "jc":
        print("%x %s %s%s" % (i.address, i.mnemonic, i.op_str, "  ; " + s if s else ""))
