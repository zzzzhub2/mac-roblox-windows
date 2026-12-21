import sys, os, re, struct, collections

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from cache_reader import Cache
import disassemble_library

c = Cache(disassemble_library.CACHE)
pat = re.compile(b"\\x0f\\x01([\\x08-\\x0f\\x48-\\x4f\\x88-\\x8f])", re.S)
hits = []
forms = collections.Counter()
odd = []
for m in c.maps if hasattr(c, "maps") else c.mappings:
    if not m.initprot & 4:
        continue
    buf = m.file.mm[m.fileoff : m.fileoff + m.size]
    for x in pat.finditer(buf):
        tail = buf[x.start() : x.start() + 40]
        if not re.search(b"\\xff\\x0f\\x00\\x00", tail):
            continue
        forms[tail[:5].hex()] += 1
        hits.append((m.addr + x.start(), tail[:24]))
print(len(hits), forms.most_common(20))
RED = re.compile(b"\\x0f\\x01\\x4c\\x24\\xf0[\\x48\\x4c]\\x8b[\\x04-\\x7c]\\x24\\xf0", re.S)
DIV = re.compile(b"\\x0f\\x01\\x4d(.)\\xb8\\xff\\x0f\\0\\0\\x23\\x45\\1", re.S)
FRM = re.compile(b"\\x0f\\x01\\x4d(.)\\x48\\x8b\\x45\\1\\x25\\xff\\x0f\\0\\0", re.S)
real = [(a, t) for a, t in hits if RED.match(t) or DIV.match(t) or FRM.match(t)]
for a, t in real:
    print(hex(a), t[:14].hex())
p = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "data", "kernel_patches.bin")
d = open(p, "rb").read()
recs = [r for r in (struct.unpack_from("<QB7x", d, i) for i in range(0, len(d), 16)) if r[1] != 3]
recs += [(a, 3) for a, t in real]
recs.sort()
open(p, "wb").write(b"".join((struct.pack("<QB7x", a, k) for a, k in recs)))
print("kernel_patches.bin:", collections.Counter((k for _, k in recs)))
