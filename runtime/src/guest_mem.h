// guest_mem.h - the GameCube address space as seen by the port.
//
// One anonymous reservation covers guest 0x7E000000-0x81800000 (56 MB virtual, committed lazily): MEM1 (0x80000000, 24 MB) and the 12 MB
// virtual-memory heap the game maps at 0x7E000000 (see docs/port/boot_path.md). Cached/uncached aliases (0x0.., 0xC0..) fold onto MEM1.
// Everything else is hardware: 0xCC000000.. (CP/PE/VI/PI/DSP/EXI/SI/AI/DI) goes through a handler, 0xE0000000 is the 16 KB locked cache.
// Guest data is big-endian; helpers byte-swap. Guest pointers are guest addresses (u32), never host pointers.
#pragma once
#include <cstdint>
#include <cstring>
#include <functional>
#include <stdexcept>
#include <string>

typedef uint8_t u8; typedef uint16_t u16; typedef uint32_t u32; typedef uint64_t u64; typedef int32_t s32; typedef int16_t s16; typedef int8_t s8;

struct Halt : std::runtime_error { using std::runtime_error::runtime_error; };

class GuestMem {
public:
    static constexpr u32 kBase = 0x7E000000u;     // host mapping covers [kBase, kBase + kSpan)
    static constexpr u32 kSpan = 0x03800000u;     // up to 0x81800000
    static constexpr u32 kMem1 = 0x80000000u;
    static constexpr u32 kMem1Size = 0x01800000u;
    static constexpr u32 kVmBase = 0x7E000000u;
    static constexpr u32 kVmSize = 0x00C00000u;

    GuestMem();
    ~GuestMem();
    GuestMem(const GuestMem&) = delete;

    // hardware register access: (addr, size, value) ; read returns value
    std::function<u32(u32 addr, int size)> mmio_read;
    std::function<void(u32 addr, int size, u32 value)> mmio_write;
    // write observer (used by tests/probes); null in normal runs
    std::function<void(u32 addr, int size, u32 value)> write_hook;

    u8* locked_cache() { return lc_; }                      // the 16 KB L2 locked cache window at 0xE0000000 (part of a save state)
    u8* host(u32 a) { return base_ + (a - kBase); }        // only for addresses inside the reservation
    const u8* host(u32 a) const { return base_ + (a - kBase); }
    // map an arbitrary guest address to the canonical in-reservation address, or 0 if it is not RAM
    static inline u32 canon(u32 a) {
        u32 top = a >> 28;
        if (top == 0x8 || top == 0xC) a = 0x80000000u | (a & 0x0fffffffu);
        else if (a < kMem1Size) a |= 0x80000000u;
        return (a - kBase) < kSpan ? a : 0;
    }
    inline bool is_ram(u32 a) const { return canon(a) != 0; }

    u32 rd32(u32 a); u32 rd16(u32 a); u32 rd8(u32 a);
    void wr32(u32 a, u32 v); void wr16(u32 a, u32 v); void wr8(u32 a, u32 v);
    void read_bytes(u32 a, void* dst, size_t n);
    void write_bytes(u32 a, const void* src, size_t n);
    std::string cstr(u32 a, size_t max = 256);
    void zero(u32 a, size_t n);

private:
    u8* base_;
    u8 lc_[0x4000];
    u32 slow_rd(u32 a, int size);
    void slow_wr(u32 a, int size, u32 v);
};

static inline u32 bswap32(u32 v) { return __builtin_bswap32(v); }
static inline u16 bswap16(u16 v) { return __builtin_bswap16(v); }

// hot paths (inlined: the interpreter calls these for every load/store)
inline u32 GuestMem::rd32(u32 a) {
    u32 c = canon(a);
    if (c) { u32 v; memcpy(&v, host(c), 4); return bswap32(v); }
    return slow_rd(a, 4);
}
inline u32 GuestMem::rd16(u32 a) {
    u32 c = canon(a);
    if (c) { u16 v; memcpy(&v, host(c), 2); return bswap16(v); }
    return slow_rd(a, 2);
}
inline u32 GuestMem::rd8(u32 a) {
    u32 c = canon(a);
    if (c) return *host(c);
    return slow_rd(a, 1);
}
inline void GuestMem::wr32(u32 a, u32 v) {
    if (write_hook) write_hook(a, 4, v);
    u32 c = canon(a);
    if (c) { u32 s = bswap32(v); memcpy(host(c), &s, 4); return; }
    slow_wr(a, 4, v);
}
inline void GuestMem::wr16(u32 a, u32 v) {
    if (write_hook) write_hook(a, 2, v);
    u32 c = canon(a);
    if (c) { u16 s = bswap16((u16)v); memcpy(host(c), &s, 2); return; }
    slow_wr(a, 2, v & 0xffff);
}
inline void GuestMem::wr8(u32 a, u32 v) {
    if (write_hook) write_hook(a, 1, v);
    u32 c = canon(a);
    if (c) { *host(c) = (u8)v; return; }
    slow_wr(a, 1, v & 0xff);
}
