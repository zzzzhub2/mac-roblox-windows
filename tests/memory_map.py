import ctypes as C, ctypes.wintypes as W, sys, collections

k = C.WinDLL("kernel32")
ps = C.WinDLL("psapi")
k.OpenProcess.restype = W.HANDLE


class MBI(C.Structure):
    _fields_ = [
        ("Base", C.c_uint64),
        ("Alloc", C.c_uint64),
        ("AP", W.DWORD),
        ("PI", W.WORD),
        ("Size", C.c_uint64),
        ("State", W.DWORD),
        ("Protect", W.DWORD),
        ("Type", W.DWORD),
    ]


h = W.HANDLE(k.OpenProcess(1040, False, int(sys.argv[1])))


class WSI(C.Structure):
    _fields_ = [("va", C.c_void_p), ("attr", C.c_uint64)]


a = 0
m = MBI()
tot = collections.Counter()
ws = collections.Counter()
regs = []


def zone(b):
    if 138538465099776 <= b < 138568529870848:
        return "mac shared cache"
    if 4294967296 <= b < 4563402752:
        return "Roblox program"
    if 35184372088832 <= b < 52776558133248:
        return "mac memory (heap/stacks/mmap)"
    if b < 4294967296:
        return "below 4GB"
    if b >= 140668768878592:
        return "windows dlls"
    return "other %x" % (b >> 40)


while k.VirtualQueryEx(h, C.c_void_p(a), C.byref(m), C.sizeof(m)):
    if m.State == 4096:
        t = {131072: "priv", 262144: "map", 16777216: "img"}.get(m.Type, "?")
        z = zone(m.Base)
        tot[z, t] += m.Size
        regs.append((m.Size, m.Base, z, t, m.Protect))
    a = m.Base + m.Size
    if a >= 1 << 47:
        break
n = 1 << 22
buf = (C.c_uint64 * (n + 1))()
ok = ps.QueryWorkingSet(h, buf, C.sizeof(buf))
cnt = buf[0]
print("ws pages", cnt, ok)
import bisect

regs.sort(key=lambda r: r[1])
bases = [r[1] for r in regs]
for i in range(1, min(cnt, n) + 1):
    e = buf[i]
    va = e & ~4095
    sh = e >> 8 & 1
    j = bisect.bisect_right(bases, va) - 1
    if j >= 0 and regs[j][1] + regs[j][0] > va:
        ws[regs[j][2], regs[j][3], "shared" if sh else "own"] += 4096
print("COMMITTED (GB)")
[print("%7.2f %s" % (v / 2**30, kk)) for kk, v in tot.most_common(14)]
print("IN RAM (GB)")
[print("%7.2f %s" % (v / 2**30, kk)) for kk, v in ws.most_common(14)]
print("biggest committed blocks")
[
    print("%7.0f MB %#x %s %s prot %#x" % (r[0] / 2**20, r[1], r[2], r[3], r[4]))
    for r in sorted(regs, reverse=True)[:15]
]
