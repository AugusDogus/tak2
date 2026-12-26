#include "guest_mem.h"
#include "platform.h"
#include <cstdio>

unsigned char* g_guest_mem1 = nullptr;   // host address of guest 0x80000000, for the crash report (platform_crash.cpp)
GuestMem::GuestMem() {
    void* p = platform::reserve_guest(kSpan);
    if (!p) throw Halt("cannot reserve guest memory");
    base_ = (u8*)p; g_guest_mem1 = host(kMem1);
    memset(lc_, 0, sizeof lc_);
}
GuestMem::~GuestMem() { platform::release_guest(base_, kSpan); }

u32 GuestMem::far_rd(u32 a, int size) {
    if (const u32 c = canon(a)) return size == 4 ? rd32(c) : size == 2 ? rd16(c) : rd8(c);
    if (a >= 0xE0000000u && a < 0xE0004000u) {
        u32 v = 0; for (int i = 0; i < size; i++) v = (v << 8) | lc_[(a - 0xE0000000u + i) & 0x3fff]; return v;
    }
    if (a >= 0xCC000000u || (a >= 0x0C000000u && a < 0x0D000000u)) return mmio_read ? mmio_read(a, size) : 0;
    char b[64]; snprintf(b, sizeof b, "bad read %08X", a); throw Halt(b);
}
void GuestMem::far_wr(u32 a, int size, u32 v) {
    if (write_hook) write_hook(a, size, v);
    if (a - 0xCC008000u < 0x10u && pipe.full) { pipe.put(v, size); return; }
    if (const u32 c = canon(a)) { v = bswap32(v << (32 - 8 * size)); memcpy(host(c), &v, size); return; }
    if (size < 4) v &= (1u << (8 * size)) - 1;
    if (a >= 0xE0000000u && a < 0xE0004000u) {
        for (int i = size - 1; i >= 0; i--) { lc_[(a - 0xE0000000u + i) & 0x3fff] = v & 0xff; v >>= 8; } return;
    }
    if (a >= 0xCC000000u || (a >= 0x0C000000u && a < 0x0D000000u)) { if (mmio_write) mmio_write(a, size, v); return; }
    char b[64]; snprintf(b, sizeof b, "bad write %08X", a); throw Halt(b);
}

void GuestMem::read_bytes(u32 a, void* dst, size_t n) { u32 c = canon(a); if (!c || n > kSpan - (c - kBase)) { char b[64]; snprintf(b, sizeof b, "read_bytes outside RAM %08X+%zX", a, n); throw Halt(b); } memcpy(dst, host(c), n); }
void GuestMem::write_bytes(u32 a, const void* src, size_t n) { if (write_hook && n) write_hook(a, (int)(n > 0x7fffffff ? 0x7fffffff : n), 0xFFFFFFFFu);   // bulk copies (DMA / HLE) reach the hook too (TAK2_TEXTWATCH)
    u32 c = canon(a); if (!c || n > kSpan - (c - kBase)) { char b[64]; snprintf(b, sizeof b, "write_bytes outside RAM %08X+%zX", a, n); throw Halt(b); } memcpy(host(c), src, n); }
void GuestMem::zero(u32 a, size_t n) { u32 c = canon(a); if (!c) throw Halt("zero outside RAM"); memset(host(c), 0, n); }
std::string GuestMem::cstr(u32 a, size_t max) {
    std::string s;
    while (s.size() < max) { u32 b = rd8(a + (u32)s.size()); if (!b) break; s.push_back((char)b); }
    return s;
}
