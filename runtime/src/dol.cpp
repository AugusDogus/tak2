#include "dol.h"
#include <cstdio>
#include <vector>

static u32 be(const std::vector<u8>& d, size_t o) { u32 v; memcpy(&v, &d[o], 4); return bswap32(v); }

void Dol::load(const std::string& path, GuestMem& mem) {
    FILE* f = fopen(path.c_str(), "rb");
    if (!f) throw Halt("cannot open " + path);
    std::vector<u8> d; u8 buf[65536]; size_t n;
    while ((n = fread(buf, 1, sizeof buf, f)) > 0) d.insert(d.end(), buf, buf + n);
    fclose(f);
    if (d.size() < 0x100) throw Halt("short DOL");
    secs.clear();
    for (int i = 0; i < 18; i++) {
        u32 off = be(d, i * 4), addr = be(d, 0x48 + i * 4), size = be(d, 0x90 + i * 4);
        if (!size) continue;
        mem.write_bytes(addr, &d[off], size);
        secs.push_back({addr, size, i < 7});
    }
    bss_addr = be(d, 0xd8); bss_size = be(d, 0xdc); entry = be(d, 0xe0);
}
