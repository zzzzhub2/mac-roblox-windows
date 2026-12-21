import re, struct, sys, collections

TSD_OPERAND = re.compile(
    "gs:\\[(?:(?:0x[0-9a-f]+|\\d+)|[a-z0-9]+\\*[1248](?: [+-] (?:0x[0-9a-f]+|\\d+))?)\\]"
)
TSD_REG = re.compile(
    b"\\x65[\\x48-\\x4f](?:[\\x89\\x8b][\\x00-\\x03\\x06-\\x0b\\x0e-\\x13\\x16-\\x1b\\x1e-\\x23\\x26-\\x2b\\x2e-\\x33\\x36-\\x3b\\x3e\\x3f]|\\xc7[\\x00-\\x03\\x06\\x07])",
    re.S,
)


def main():
    src, out = (sys.argv[1], sys.argv[2])
    recs, skipped = ([], collections.Counter())
    for line in open(src):
        kind, addr, ln, img, text = line.rstrip("\n").split("\t")
        addr = int(addr, 16)
        if kind == "syscall":
            recs.append((addr, 2))
            continue
        if kind != "gs":
            continue
        asm, hexbytes = text.split(" | ")
        raw = bytes.fromhex(hexbytes)
        m = TSD_OPERAND.search(asm)
        reg = TSD_REG.match(raw)
        if reg:
            print("register form:", img.rsplit("/", 1)[-1], hex(addr), asm)
        elif not m or asm.startswith(("lea", "cmps", "movs", "stos", "lods", "scas")):
            skipped[img.rsplit("/", 1)[-1]] += 1
            continue
        pfx = raw.index(101)
        if pfx > 3:
            skipped["odd-prefix"] += 1
            continue
        recs.append((addr + pfx, 1))
    recs.sort()
    with open(out, "wb") as f:
        for addr, kind in recs:
            f.write(struct.pack("<QB7x", addr, kind))
    c = collections.Counter((k for _, k in recs))
    print(f"patches: gs={c[1]} syscall={c[2]} -> {out}")
    print("skipped (not TSD-shaped):", sum(skipped.values()), skipped.most_common(8))


main()
