import mmap, os, struct

MH_MAGIC_64 = 4277009103


class Mapping:
    __slots__ = ("addr", "size", "fileoff", "slide_off", "slide_size", "flags", "maxprot", "initprot", "file")

    def __repr__(self):
        p = "".join((c if self.initprot & b else "-" for c, b in (("r", 1), ("w", 2), ("x", 4))))
        return f"<map {self.addr:#x}+{self.size:#x} {p} file={os.path.basename(self.file.path)}@{self.fileoff:#x} slide={self.slide_size}>"


class CacheFile:

    def __init__(self, path):
        self.path = path
        self.fh = open(path, "rb")
        self.mm = mmap.mmap(self.fh.fileno(), 0, access=mmap.ACCESS_READ)

    def u(self, fmt, off):
        return struct.unpack_from("<" + fmt, self.mm, off)

    def mappings(self):
        moff, mcount = self.u("II", 16)
        wsoff, wscount = self.u("II", 312)
        out = []
        if wscount:
            for i in range(wscount):
                a, s, fo, so, ss, fl, mp, ip = self.u("QQQQQQII", wsoff + i * 56)
                m = Mapping()
                m.addr, m.size, m.fileoff, m.slide_off, m.slide_size, m.flags, m.maxprot, m.initprot = (
                    a,
                    s,
                    fo,
                    so,
                    ss,
                    fl,
                    mp,
                    ip,
                )
                m.file = self
                out.append(m)
        else:
            for i in range(mcount):
                a, s, fo, mp, ip = self.u("QQQII", moff + i * 32)
                m = Mapping()
                m.addr, m.size, m.fileoff, m.slide_off, m.slide_size, m.flags, m.maxprot, m.initprot = (
                    a,
                    s,
                    fo,
                    0,
                    0,
                    0,
                    mp,
                    ip,
                )
                m.file = self
                out.append(m)
        return out


class Cache:

    def __init__(self, main_path):
        self.main = CacheFile(main_path)
        h = self.main
        assert h.mm[:6] == b"dyld_v", h.mm[:16]
        self.shared_region_start, self.shared_region_size, self.max_slide = h.u("QQQ", 224)
        self.files = [h]
        sc_off, sc_count = h.u("II", 392)
        self.subcaches = []
        for i in range(sc_count):
            base = sc_off + i * 56
            vmoff = h.u("Q", base + 16)[0]
            suffix = h.mm[base + 24 : base + 56].split(b"\x00")[0].decode()
            f = CacheFile(main_path + suffix)
            self.files.append(f)
            self.subcaches.append((suffix, vmoff, f))
        self.maps = [m for f in self.files for m in f.mappings()]
        self.maps.sort(key=lambda m: m.addr)
        img_off, img_count = h.u("II", 448)
        self.images = []
        for i in range(img_count):
            addr, _mt, _ino, path_off, _pad = h.u("QQQII", img_off + i * 32)
            path = h.mm[path_off : h.mm.find(b"\x00", path_off)].decode()
            self.images.append((path, addr))
        self.by_path = {p: a for p, a in self.images}
        self.objc_opts = h.u("QQ", 464)
        self.dynamic_data = h.u("QQ", 496)

    def find_map(self, addr):
        for m in self.maps:
            if m.addr <= addr < m.addr + m.size:
                return m
        return None

    def read(self, addr, size):
        m = self.find_map(addr)
        if m is None:
            raise KeyError(f"unmapped {addr:#x}")
        off = m.fileoff + (addr - m.addr)
        return bytes(m.file.mm[off : off + size])

    def u(self, fmt, addr):
        fmt = "<" + fmt
        return struct.unpack(fmt, self.read(addr, struct.calcsize(fmt)))

    def cstr(self, addr, limit=4096):
        b = self.read(addr, limit)
        return b[: b.index(b"\x00")].decode(errors="replace")

    def macho(self, hdr_addr):
        magic, cpu, sub, ftype, ncmds, sizeofcmds, flags, _ = self.u("IIIIIIII", hdr_addr)
        assert magic == MH_MAGIC_64, hex(magic)
        raw = self.read(hdr_addr + 32, sizeofcmds)
        cmds, off = ([], 0)
        for _ in range(ncmds):
            cmd, size = struct.unpack_from("<II", raw, off)
            cmds.append((cmd, raw[off : off + size]))
            off += size
        return cmds

    def sections(self, hdr_addr):
        out = []
        for cmd, body in self.macho(hdr_addr):
            if cmd == 25:
                seg = body[8:24].split(b"\x00")[0].decode()
                nsects = struct.unpack_from("<I", body, 64)[0]
                for s in range(nsects):
                    so = 72 + s * 80
                    sect = body[so : so + 16].split(b"\x00")[0].decode()
                    addr, size = struct.unpack_from("<QQ", body, so + 32)
                    flags = struct.unpack_from("<I", body, so + 64)[0]
                    out.append((seg, sect, addr, size, flags))
        return out

    def segments(self, hdr_addr):
        out = []
        for cmd, body in self.macho(hdr_addr):
            if cmd == 25:
                seg = body[8:24].split(b"\x00")[0].decode()
                vmaddr, vmsize, fileoff, filesize, maxprot, initprot = struct.unpack_from("<QQQQII", body, 24)
                out.append((seg, vmaddr, vmsize, initprot))
        return out


if __name__ == "__main__":
    import sys

    c = Cache(sys.argv[1])
    print(f"shared region {c.shared_region_start:#x}+{c.shared_region_size:#x} maxSlide={c.max_slide:#x}")
    print(f"images={len(c.images)} subcaches={[s for s, _, _ in c.subcaches]}")
    print(f"objcOpts={c.objc_opts} dynamicData={c.dynamic_data}")
    for m in c.maps:
        ver = ""
        if m.slide_size:
            ver = f" slideinfo v{struct.unpack_from('<I', m.file.mm, m.slide_off)[0]}"
        print(m, ver)
