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
#include <vector>

typedef uint8_t u8; typedef uint16_t u16; typedef uint32_t u32; typedef uint64_t u64; typedef int32_t s32; typedef int16_t s16; typedef int8_t s8;

struct Halt : std::runtime_error { using std::runtime_error::runtime_error; };

static inline u32 bswap32(u32 v) { return __builtin_bswap32(v); }
static inline u16 bswap16(u16 v) { return __builtin_bswap16(v); }

class GuestMem {
    u8* base_;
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
    // write observer (used by tests/probes); null in normal runs. span: how much of the memory the inlined stores write by themselves, nothing with an observer
    struct WriteHook {
        std::function<void(u32 addr, int size, u32 value)> fn; u32 span = kSpan;
        template <class F> WriteHook& operator=(F&& f) { fn = std::forward<F>(f); span = fn ? 0 : kSpan; return *this; }
        explicit operator bool() const { return (bool)fn; }
        void operator()(u32 a, int n, u32 v) const { fn(a, n, v); }
    };
    // the graphics chip's write pipe at 0xCC008000: the bytes the game stores there, in order; `full` takes them out of it
    struct Pipe {
        std::vector<u8> buf = std::vector<u8>(16384); size_t n = 0, limit = 4096; bool mute = false; std::function<void()> full;   // mute: writes are dropped
        void put(u32 v, int size) {
            if (mute) return;
            if (n + 4 > buf.size()) buf.resize(buf.size() * 2);
            const u32 s = bswap32(v << (32 - 8 * size)); memcpy(&buf[n], &s, 4); n += size; if (n >= limit) full(); }
    } pipe;

    WriteHook write_hook;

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
    u8 lc_[0x4000];
    [[gnu::cold, gnu::noinline]] u32 far_rd(u32 a, int size);
    [[gnu::noinline]] void far_wr(u32 a, int size, u32 v);
};

// hot paths (inlined: the interpreter and the translated code do this for every load and store). One comparison finds the addresses the game nearly always uses;
// the mirrors of the memory, the hardware and a write observer are in far_rd / far_wr
#define GM_LIKELY(x) __builtin_expect(!!(x), 1)
inline u32 GuestMem::rd32(u32 a) { const u32 o = a - kBase; if (GM_LIKELY(o < kSpan)) { u32 v; memcpy(&v, base_ + o, 4); return bswap32(v); } return far_rd(a, 4); }
inline u32 GuestMem::rd16(u32 a) { const u32 o = a - kBase; if (GM_LIKELY(o < kSpan)) { u16 v; memcpy(&v, base_ + o, 2); return bswap16(v); } return far_rd(a, 2); }
inline u32 GuestMem::rd8(u32 a) { const u32 o = a - kBase; if (GM_LIKELY(o < kSpan)) return base_[o]; return far_rd(a, 1); }
inline void GuestMem::wr32(u32 a, u32 v) { const u32 o = a - kBase; if (GM_LIKELY(o < write_hook.span)) { const u32 s = bswap32(v); memcpy(base_ + o, &s, 4); return; } far_wr(a, 4, v); }
inline void GuestMem::wr16(u32 a, u32 v) { const u32 o = a - kBase; if (GM_LIKELY(o < write_hook.span)) { const u16 s = bswap16((u16)v); memcpy(base_ + o, &s, 2); return; } far_wr(a, 2, v); }
inline void GuestMem::wr8(u32 a, u32 v) { const u32 o = a - kBase; if (GM_LIKELY(o < write_hook.span)) { base_[o] = (u8)v; return; } far_wr(a, 1, v); }
