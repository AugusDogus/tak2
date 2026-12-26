// ppc_exec.h - the instruction semantics of the PowerPC interpreter (everything except branches), shared by the interpreter loop (ppc.cpp) and the
// ahead-of-time translated functions (runtime/aot/*.cpp, tools/port/aot.py). With a constant instruction word the compiler folds Cpu::exec down to
// the single case that applies, so translated code runs exactly the interpreter's arithmetic.
#pragma once
#include "ppc.h"
#include <algorithm>
#include <climits>
#include <cstdio>
#ifdef PPC_AOT_TU
#define PPC_INL inline __attribute__((always_inline))
#define PPC_BIGINL inline __attribute__((always_inline))
#else
#define PPC_INL inline __attribute__((always_inline))
#define PPC_BIGINL inline
#endif
typedef int64_t s64;
static inline s32 S32(u32 v) { return (s32)v; }
static inline s32 S16(u32 v) { return (s16)(v & 0xffff); }
static inline u32 rotl(u32 v, u32 n) { n &= 31; return n ? (v << n) | (v >> (32 - n)) : v; }
static inline u32 mask(u32 mb, u32 me) {
    u32 a = 0xffffffffu >> mb, b = 0xffffffffu << (31 - me);
    return mb <= me ? (a & b) : (a | b);
}
static inline double d_from_bits(u64 b) { double d; memcpy(&d, &b, 8); return d; }
static inline u64 bits_of(double d) { u64 b; memcpy(&b, &d, 8); return b; }
// lfs/stfs are bit-exact on Gekko: a NaN keeps its payload and stays signalling (the host's float<->double conversion would quiet it;
// fn_80235618 copies packed bytes through an FPR). Finite values and infinities convert exactly either way.
[[gnu::cold, gnu::noinline]] static double nan_f32(u32 w) { return d_from_bits(((u64)(w >> 31) << 63) | ((u64)0x7ff << 52) | ((u64)(w & 0x007fffffu) << 29)); }
[[gnu::cold, gnu::noinline]] static u32 nan_f64(double d) { const u64 b = bits_of(d); return (u32)((b >> 63) << 31) | 0x7f800000u | (u32)((b >> 29) & 0x007fffffu); }
static inline double rd_f32(u32 w) {
    if (__builtin_expect((w & 0x7fffffffu) > 0x7f800000u, 0)) return nan_f32(w);
    float x; memcpy(&x, &w, 4); return x;
}
static inline u32 wr_f32(double d) {
    if (__builtin_expect(d != d, 0)) return nan_f64(d);
    float x = (float)d; u32 w; memcpy(&w, &x, 4); return w;
}

[[noreturn]] static void halt2(const char* what, u32 a, u32 b) {
    char buf[160]; snprintf(buf, sizeof buf, "%s %u at %08X", what, a, b); throw Halt(buf);
}


PPC_INL void Cpu::setcr0(u32 v) {
    u32 c = S32(v) < 0 ? 8 : (S32(v) > 0 ? 4 : 2);
    if (xer & 0x80000000u) c |= 1;
    cr = (cr & 0x0fffffffu) | (c << 28);
}
PPC_INL void Cpu::setcrf(int fld, bool lt, bool gt, bool eq, bool so) {
    u32 c = (lt ? 8 : 0) | (gt ? 4 : 0) | (eq ? 2 : 0) | (so ? 1 : 0);
    int sh = (7 - fld) * 4;
    cr = (cr & ~(0xfu << sh)) | (c << sh);
}

PPC_BIGINL void Cpu::op31(u32 i, u32 pc) {
    u32 rd = (i >> 21) & 31, ra = (i >> 16) & 31, rb = (i >> 11) & 31;
    u32 xo = (i >> 1) & 0x3ff, xo9 = xo & 0x1ff;
    bool rc = i & 1;
    u32 a = r[ra], b = r[rb];
    if (xo == 0 || xo == 32) {
        int fld = (i >> 23) & 7;
        if (xo == 0) { s32 x = S32(a), y = S32(b); setcrf(fld, x < y, x > y, x == y, xer >> 31); }
        else setcrf(fld, a < b, a > b, a == b, xer >> 31);
        return;
    }
    // arithmetic (rd is the destination)
    bool arith = true; u32 res = 0;
    u32 ca = (xer >> 29) & 1;
    auto setca = [&](u64 v) { xer = (xer & ~0x20000000u) | ((v >> 32) ? 0x20000000u : 0); };
    switch (xo9) {
    case 266: res = a + b; break;
    case 40: res = b - a; break;
    case 235: res = (u32)((s64)S32(a) * (s64)S32(b)); break;
    case 75: res = (u32)(((s64)S32(a) * (s64)S32(b)) >> 32); break;
    case 11: res = (u32)(((u64)a * (u64)b) >> 32); break;
    case 491: res = (S32(b) == 0 || (S32(a) == INT_MIN && S32(b) == -1)) ? (S32(b) == 0 ? 0 : 0x80000000u) : (u32)(S32(a) / S32(b)); break;
    case 459: res = b ? a / b : 0; break;
    case 104: res = (u32)(-(s64)a); break;
    case 10: { u64 v = (u64)a + b; setca(v); res = (u32)v; break; }
    case 8: { u64 v = (u64)b + (u64)(~a) + 1; setca(v); res = (u32)v; break; }
    case 138: { u64 v = (u64)a + b + ca; setca(v); res = (u32)v; break; }
    case 136: { u64 v = (u64)b + (u64)(~a) + ca; setca(v); res = (u32)v; break; }
    case 202: { u64 v = (u64)a + ca; setca(v); res = (u32)v; break; }
    case 200: { u64 v = (u64)(~a) + ca; setca(v); res = (u32)v; break; }
    case 234: { u64 v = (u64)a + 0xffffffffull + ca; setca(v); res = (u32)v; break; }
    case 232: { u64 v = (u64)(~a) + 0xffffffffull + ca; setca(v); res = (u32)v; break; }
    default: arith = false;
    }
    if (arith) { r[rd] = res; if (rc) setcr0(res); return; }
    // logical / shifts: rd is the source (RS), ra the destination
    u32 s = r[rd]; u32 v;
    switch (xo) {
    case 28: v = s & b; break;
    case 60: v = s & ~b; break;
    case 124: v = ~(s | b); break;
    case 284: v = ~(s ^ b); break;
    case 316: v = s ^ b; break;
    case 412: v = s | ~b; break;
    case 444: v = s | b; break;
    case 476: v = ~(s & b); break;
    case 24: v = (b & 63) < 32 ? s << (b & 63) : 0; break;
    case 536: v = (b & 63) < 32 ? s >> (b & 63) : 0; break;
    case 792: {
        u32 n = b & 63; s32 sv = S32(s);
        if (n >= 32) { v = sv < 0 ? 0xffffffffu : 0; xer = (xer & ~0x20000000u) | (sv < 0 ? 0x20000000u : 0); }
        else { v = (u32)(sv >> n); xer = (xer & ~0x20000000u) | ((sv < 0 && (s & ((1u << n) - 1))) ? 0x20000000u : 0); }
        break;
    }
    case 824: {
        u32 n = rb; s32 sv = S32(s);
        v = n ? (u32)(sv >> n) : s;
        xer = (xer & ~0x20000000u) | ((sv < 0 && n && (s & ((1u << n) - 1))) ? 0x20000000u : 0);
        break;
    }
    case 26: v = s ? (u32)__builtin_clz(s) : 32; break;
    case 922: v = (u32)S16(s); break;
    case 954: v = (s & 0x80) ? ((s & 0xff) | 0xffffff00u) : (s & 0xff); break;
    default: goto misc;
    }
    r[ra] = v; if (rc) setcr0(v);
    return;
misc:
    {
        u32 base = ra ? r[ra] : 0;
        u32 ea = base + r[rb];
        auto F32w = [&](double x) { return wr_f32(x); };
        switch (xo) {
        case 23: r[rd] = mem.rd32(ea); break;
        case 55: ea = r[ra] + r[rb]; r[rd] = mem.rd32(ea); r[ra] = ea; break;
        case 87: r[rd] = mem.rd8(ea); break;
        case 119: ea = r[ra] + r[rb]; r[rd] = mem.rd8(ea); r[ra] = ea; break;
        case 279: r[rd] = mem.rd16(ea); break;
        case 311: ea = r[ra] + r[rb]; r[rd] = mem.rd16(ea); r[ra] = ea; break;
        case 343: r[rd] = (u32)S16(mem.rd16(ea)); break;
        case 375: ea = r[ra] + r[rb]; r[rd] = (u32)S16(mem.rd16(ea)); r[ra] = ea; break;
        case 151: mem.wr32(ea, r[rd]); break;
        case 183: ea = r[ra] + r[rb]; mem.wr32(ea, r[rd]); r[ra] = ea; break;
        case 215: mem.wr8(ea, r[rd]); break;
        case 247: ea = r[ra] + r[rb]; mem.wr8(ea, r[rd]); r[ra] = ea; break;
        case 407: mem.wr16(ea, r[rd]); break;
        case 439: ea = r[ra] + r[rb]; mem.wr16(ea, r[rd]); r[ra] = ea; break;
        case 534: r[rd] = bswap32(mem.rd32(ea)); break;
        case 662: mem.wr32(ea, bswap32(r[rd])); break;
        case 790: { u32 x = mem.rd16(ea); r[rd] = ((x & 0xff) << 8) | (x >> 8); break; }
        case 918: { u32 x = r[rd] & 0xffff; mem.wr16(ea, ((x & 0xff) << 8) | (x >> 8)); break; }
        case 535: f[rd] = rd_f32(mem.rd32(ea)); break;
        case 567: ea = r[ra] + r[rb]; f[rd] = rd_f32(mem.rd32(ea)); r[ra] = ea; break;
        case 599: { u64 hi = mem.rd32(ea), lo = mem.rd32(ea + 4); f[rd] = d_from_bits((hi << 32) | lo); break; }
        case 631: { ea = r[ra] + r[rb]; u64 hi = mem.rd32(ea), lo = mem.rd32(ea + 4); f[rd] = d_from_bits((hi << 32) | lo); r[ra] = ea; break; }
        case 663: mem.wr32(ea, F32w(f[rd])); break;
        case 695: ea = r[ra] + r[rb]; mem.wr32(ea, F32w(f[rd])); r[ra] = ea; break;
        case 727: { u64 bb = bits_of(f[rd]); mem.wr32(ea, (u32)(bb >> 32)); mem.wr32(ea + 4, (u32)bb); break; }
        case 759: { ea = r[ra] + r[rb]; u64 bb = bits_of(f[rd]); mem.wr32(ea, (u32)(bb >> 32)); mem.wr32(ea + 4, (u32)bb); r[ra] = ea; break; }
        case 983: mem.wr32(ea, (u32)bits_of(f[rd])); break;
        case 1014: { u32 bs = ea & ~31u; for (u32 k = 0; k < 32; k += 4) mem.wr32(bs + k, 0); break; }
        case 54: case 86: case 246: case 278: case 470: case 982: case 598: case 854: case 566: case 306: case 370: case 342: case 211: case 595: break;
        case 19: r[rd] = cr; break;
        case 144: {
            u32 m = (i >> 12) & 0xff, mk = 0;
            for (int k = 0; k < 8; k++) if (m & (0x80 >> k)) mk |= 0xfu << ((7 - k) * 4);
            cr = (cr & ~mk) | (r[rd] & mk); break;
        }
        case 83: r[rd] = msr; break;
        case 146: msr = r[rd]; break;
        case 339: case 467: {
            u32 n = ((i >> 16) & 31) | (((i >> 11) & 31) << 5);
            if (xo == 339) {
                u32 v;
                if (n == 8) v = lr; else if (n == 9) v = ctr; else if (n == 1) v = xer; else { auto it = spr.find(n); v = it == spr.end() ? 0 : it->second; }
                r[rd] = v;
            } else {
                u32 v = r[rd];
                if (n == 8) lr = v; else if (n == 9) ctr = v; else if (n == 1) xer = v; else spr[n] = v;
            }
            break;
        }
        case 371: { u32 n = ((i >> 16) & 31) | (((i >> 11) & 31) << 5); u64 t = tb_hook ? tb_hook() : steps * 4; r[rd] = (u32)(n == 269 ? (t >> 32) : t); break; }
        case 4: break;
        case 20: r[rd] = mem.rd32(ea); break;
        case 150: mem.wr32(ea, r[rd]); setcrf(0, 0, 0, 1, 0); break;
        case 512: xer &= 0x0fffffffu; break;
        default: halt2("op31 xo", xo, pc);
        }
    }
}

PPC_BIGINL void Cpu::fp(u32 i, u32 op, u32 pc) {
    u32 frd = (i >> 21) & 31, fra = (i >> 16) & 31, frb = (i >> 11) & 31, frc = (i >> 6) & 31;
    bool single = (op == 59);
    u32 xo5 = (i >> 1) & 31, xo10 = (i >> 1) & 0x3ff;
    double a = f[fra], b = f[frb], c = f[frc];
    auto fin = [&](double x) { return single ? (double)(float)x : x; };
    if (xo5 == 21) f[frd] = fin(a + b);
    else if (xo5 == 20) f[frd] = fin(a - b);
    else if (xo5 == 25) f[frd] = fin(a * c);
    else if (xo5 == 18) f[frd] = fin(b != 0 ? a / b : (a != 0 ? std::copysign(INFINITY, a) : NAN));
    else if (xo5 == 29) f[frd] = fin(a * c + b);
    else if (xo5 == 28) f[frd] = fin(a * c - b);
    else if (xo5 == 31) f[frd] = fin(-(a * c + b));
    else if (xo5 == 30) f[frd] = fin(-(a * c - b));
    else if (xo5 == 23 && op == 63) f[frd] = a >= 0 ? c : b;
    else if (xo5 == 24 && op == 59) f[frd] = b != 0 ? (double)(float)(1.0 / b) : (double)INFINITY;
    else if (xo5 == 26 && op == 63) f[frd] = b > 0 ? 1.0 / std::sqrt(b) : (double)INFINITY;
    else if (op == 63 && (xo10 == 0 || xo10 == 32)) {
        int fld = (i >> 23) & 7; bool un = std::isnan(a) || std::isnan(b);
        setcrf(fld, !un && a < b, !un && a > b, !un && a == b, un);
    }
    else if (op == 63 && xo10 == 12) f[frd] = (double)(float)b;
    else if (op == 63 && xo10 == 14) {
        double rr = std::nearbyint(b); s64 v = std::isnan(rr) ? INT_MIN : (rr > 2147483647.0 ? 0x7fffffff : (rr < -2147483648.0 ? INT_MIN : (s64)rr));
        f[frd] = d_from_bits((u64)(u32)v);
    }
    else if (op == 63 && xo10 == 15) {
        s64 v; if (std::isnan(b)) v = 0x7fffffff; else if (b >= 2147483648.0) v = 0x7fffffff; else if (b <= -2147483649.0) v = INT_MIN; else v = (s64)b;
        if (v > 0x7fffffff) v = 0x7fffffff; if (v < INT_MIN) v = INT_MIN;
        f[frd] = d_from_bits((u64)(u32)v);
    }
    else if (op == 63 && xo10 == 40) f[frd] = -b;
    else if (op == 63 && xo10 == 72) f[frd] = b;
    else if (op == 63 && xo10 == 136) f[frd] = -std::fabs(b);
    else if (op == 63 && xo10 == 264) f[frd] = std::fabs(b);
    else if (op == 63 && xo10 == 583) f[frd] = 0.0;
    else if (op == 63 && (xo10 == 711 || xo10 == 134 || xo10 == 38 || xo10 == 70 || xo10 == 64)) {}
    else halt2("fp xo", xo10, pc);
}

PPC_BIGINL void Cpu::qload(u32 ea, u32 gqr, bool w, double out[2]) {
    u32 ty = (gqr >> 16) & 7; int sc = (gqr >> 24) & 63; if (sc & 32) sc -= 64;
    int n = w ? 1 : 2;
    for (int k = 0; k < n; k++) {
        double v;
        if (ty == 0) v = rd_f32(mem.rd32(ea + 4 * k));
        else {
            int size = (ty == 4 || ty == 6) ? 1 : 2;
            u32 raw = size == 1 ? mem.rd8(ea + k) : mem.rd16(ea + 2 * k);
            s64 sv = raw;
            if (ty == 6 || ty == 7) { int bits = 8 * size; if (raw & (1u << (bits - 1))) sv -= (s64)1 << bits; }
            v = (double)sv * std::ldexp(1.0, -sc);
        }
        out[k] = v;
    }
    if (w) out[1] = 1.0;
}

PPC_BIGINL void Cpu::qstore(u32 ea, u32 gqr, bool w, double v0, double v1) {
    u32 ty = gqr & 7; int sc = (gqr >> 8) & 63; if (sc & 32) sc -= 64;
    int n = w ? 1 : 2; double vals[2] = {v0, v1};
    for (int k = 0; k < n; k++) {
        double v = vals[k];
        if (ty == 0) mem.wr32(ea + 4 * k, wr_f32(v));
        else {
            int size = (ty == 4 || ty == 6) ? 1 : 2;
            double x = v * std::ldexp(1.0, sc);
            s64 lo, hi;
            if (ty == 4 || ty == 5) { lo = 0; hi = ((s64)1 << (8 * size)) - 1; } else { lo = -((s64)1 << (8 * size - 1)); hi = ((s64)1 << (8 * size - 1)) - 1; }
            s64 xi = std::isnan(x) ? hi : (x >= (double)hi ? hi : (x <= (double)lo ? lo : (s64)x));
            if (size == 1) mem.wr8(ea + k, (u32)xi & 0xff); else mem.wr16(ea + 2 * k, (u32)xi & 0xffff);
        }
    }
}

PPC_BIGINL void Cpu::ps(u32 i, u32 op, u32 pc) {
    u32 frd = (i >> 21) & 31, ra = (i >> 16) & 31, rb = (i >> 11) & 31, frc = (i >> 6) & 31;
    if (op == 56 || op == 57 || op == 60 || op == 61) {
        bool w = (i >> 15) & 1; u32 idx = (i >> 12) & 7; s32 d = i & 0xfff; if (d & 0x800) d -= 0x1000;
        u32 ea = ((ra || op == 57 || op == 61) ? r[ra] : 0) + (u32)d;
        u32 gqr = qload_gqr(idx);
        if (op == 56 || op == 57) { double o[2]; qload(ea, gqr, w, o); f[frd] = o[0]; f1[frd] = o[1]; }
        else qstore(ea, gqr, w, f[frd], f1[frd]);
        if (op == 57 || op == 61) r[ra] = ea;
        return;
    }
    u32 xo10 = (i >> 1) & 0x3ff, xo5 = (i >> 1) & 31;
    double fa0 = f[ra], fa1 = f1[ra], fb0 = f[rb], fb1 = f1[rb], fc0 = f[frc], fc1 = f1[frc];
    auto put = [&](double x, double y) { f[frd] = (double)(float)x; f1[frd] = (double)(float)y; };
    auto dv = [](double x, double y) { return y != 0 ? x / y : std::copysign((double)INFINITY, x); };
    if (xo10 == 6 || xo10 == 7 || xo10 == 38 || xo10 == 39) {
        bool w = (i >> 10) & 1; u32 idx = (i >> 7) & 7;
        u32 ea = ((ra || xo10 == 38 || xo10 == 39) ? r[ra] : 0) + r[rb];
        u32 gqr = qload_gqr(idx);
        if (xo10 == 6 || xo10 == 38) { double o[2]; qload(ea, gqr, w, o); f[frd] = o[0]; f1[frd] = o[1]; }
        else qstore(ea, gqr, w, f[frd], f1[frd]);
        if (xo10 == 38 || xo10 == 39) r[ra] = ea;
    }
    else if (xo10 == 528) put(fa0, fb0);
    else if (xo10 == 560) put(fa0, fb1);
    else if (xo10 == 592) put(fa1, fb0);
    else if (xo10 == 624) put(fa1, fb1);
    else if (xo10 == 72) put(fb0, fb1);
    else if (xo10 == 40) put(-fb0, -fb1);
    else if (xo10 == 264) put(std::fabs(fb0), std::fabs(fb1));
    else if (xo10 == 136) put(-std::fabs(fb0), -std::fabs(fb1));
    else if (xo10 == 0 || xo10 == 32 || xo10 == 64 || xo10 == 96) {
        int fld = (i >> 23) & 7;
        double a = (xo10 == 0 || xo10 == 32) ? fa0 : fa1, b = (xo10 == 0 || xo10 == 32) ? fb0 : fb1;
        bool un = std::isnan(a) || std::isnan(b);
        setcrf(fld, !un && a < b, !un && a > b, !un && a == b, un);
    }
    else if (xo5 == 21) put(fa0 + fb0, fa1 + fb1);
    else if (xo5 == 20) put(fa0 - fb0, fa1 - fb1);
    else if (xo5 == 25) put(fa0 * fc0, fa1 * fc1);
    else if (xo5 == 18) put(dv(fa0, fb0), dv(fa1, fb1));
    else if (xo5 == 29) put(fa0 * fc0 + fb0, fa1 * fc1 + fb1);
    else if (xo5 == 28) put(fa0 * fc0 - fb0, fa1 * fc1 - fb1);
    else if (xo5 == 31) put(-(fa0 * fc0 + fb0), -(fa1 * fc1 + fb1));
    else if (xo5 == 30) put(-(fa0 * fc0 - fb0), -(fa1 * fc1 - fb1));
    else if (xo5 == 23) put(fa0 >= 0 ? fc0 : fb0, fa1 >= 0 ? fc1 : fb1);
    else if (xo5 == 24) put(fb0 != 0 ? 1.0 / fb0 : (double)INFINITY, fb1 != 0 ? 1.0 / fb1 : (double)INFINITY);
    else if (xo5 == 26) put(fb0 > 0 ? 1.0 / std::sqrt(fb0) : (double)INFINITY, fb1 > 0 ? 1.0 / std::sqrt(fb1) : (double)INFINITY);
    else if (xo5 == 10) put(fa0 + fb1, fc1);
    else if (xo5 == 11) put(fc0, fa1 + fb1);
    else if (xo5 == 12) put(fa0 * fc0, fa1 * fc0);
    else if (xo5 == 13) put(fa0 * fc1, fa1 * fc1);
    else if (xo5 == 14) put(fa0 * fc0 + fb0, fa1 * fc0 + fb1);
    else if (xo5 == 15) put(fa0 * fc1 + fb0, fa1 * fc1 + fb1);
    else if (xo10 == 1014) { u32 bs = ((ra ? r[ra] : 0) + r[rb]) & ~31u; for (u32 k = 0; k < 32; k += 4) mem.wr32(bs + k, 0); }
    else halt2("paired-single op4 xo", xo10, pc);
}


PPC_INL void Cpu::exec(u32 i, u32 pc) {
    u32 op = i >> 26;
    u32 rd = (i >> 21) & 31, ra = (i >> 16) & 31, rb = (i >> 11) & 31;
    switch (op) {
        case 14: r[rd] = (ra ? r[ra] : 0) + (u32)S16(i); break;
        case 15: r[rd] = (ra ? r[ra] : 0) + ((i & 0xffff) << 16); break;
        case 32: r[rd] = mem.rd32((ra ? r[ra] : 0) + (u32)S16(i)); break;
        case 33: { u32 ea = r[ra] + (u32)S16(i); r[rd] = mem.rd32(ea); r[ra] = ea; break; }
        case 34: r[rd] = mem.rd8((ra ? r[ra] : 0) + (u32)S16(i)); break;
        case 35: { u32 ea = r[ra] + (u32)S16(i); r[rd] = mem.rd8(ea); r[ra] = ea; break; }
        case 36: mem.wr32((ra ? r[ra] : 0) + (u32)S16(i), r[rd]); break;
        case 37: { u32 ea = r[ra] + (u32)S16(i); mem.wr32(ea, r[rd]); r[ra] = ea; break; }
        case 38: mem.wr8((ra ? r[ra] : 0) + (u32)S16(i), r[rd]); break;
        case 39: { u32 ea = r[ra] + (u32)S16(i); mem.wr8(ea, r[rd]); r[ra] = ea; break; }
        case 40: r[rd] = mem.rd16((ra ? r[ra] : 0) + (u32)S16(i)); break;
        case 41: { u32 ea = r[ra] + (u32)S16(i); r[rd] = mem.rd16(ea); r[ra] = ea; break; }
        case 42: r[rd] = (u32)S16(mem.rd16((ra ? r[ra] : 0) + (u32)S16(i))); break;
        case 43: { u32 ea = r[ra] + (u32)S16(i); r[rd] = (u32)S16(mem.rd16(ea)); r[ra] = ea; break; }
        case 44: mem.wr16((ra ? r[ra] : 0) + (u32)S16(i), r[rd]); break;
        case 45: { u32 ea = r[ra] + (u32)S16(i); mem.wr16(ea, r[rd]); r[ra] = ea; break; }
        case 46: { u32 ea = (ra ? r[ra] : 0) + (u32)S16(i); for (u32 k = rd; k < 32; k++) { r[k] = mem.rd32(ea); ea += 4; } break; }
        case 47: { u32 ea = (ra ? r[ra] : 0) + (u32)S16(i); for (u32 k = rd; k < 32; k++) { mem.wr32(ea, r[k]); ea += 4; } break; }
        case 48: f[rd] = rd_f32(mem.rd32((ra ? r[ra] : 0) + (u32)S16(i))); break;
        case 49: { u32 ea = r[ra] + (u32)S16(i); f[rd] = rd_f32(mem.rd32(ea)); r[ra] = ea; break; }
        case 50: { u32 ea = (ra ? r[ra] : 0) + (u32)S16(i); u64 hi = mem.rd32(ea), lo = mem.rd32(ea + 4); f[rd] = d_from_bits((hi << 32) | lo); break; }
        case 51: { u32 ea = r[ra] + (u32)S16(i); u64 hi = mem.rd32(ea), lo = mem.rd32(ea + 4); f[rd] = d_from_bits((hi << 32) | lo); r[ra] = ea; break; }
        case 52: mem.wr32((ra ? r[ra] : 0) + (u32)S16(i), wr_f32(f[rd])); break;
        case 53: { u32 ea = r[ra] + (u32)S16(i); mem.wr32(ea, wr_f32(f[rd])); r[ra] = ea; break; }
        case 54: { u32 ea = (ra ? r[ra] : 0) + (u32)S16(i); u64 b = bits_of(f[rd]); mem.wr32(ea, (u32)(b >> 32)); mem.wr32(ea + 4, (u32)b); break; }
        case 55: { u32 ea = r[ra] + (u32)S16(i); u64 b = bits_of(f[rd]); mem.wr32(ea, (u32)(b >> 32)); mem.wr32(ea + 4, (u32)b); r[ra] = ea; break; }
        case 24: r[ra] = r[rd] | (i & 0xffff); break;
        case 25: r[ra] = r[rd] | ((i & 0xffff) << 16); break;
        case 26: r[ra] = r[rd] ^ (i & 0xffff); break;
        case 27: r[ra] = r[rd] ^ ((i & 0xffff) << 16); break;
        case 28: r[ra] = r[rd] & (i & 0xffff); setcr0(r[ra]); break;
        case 29: r[ra] = r[rd] & ((i & 0xffff) << 16); setcr0(r[ra]); break;
        case 21: { u32 sh = (i >> 11) & 31, mb = (i >> 6) & 31, me = (i >> 1) & 31; r[ra] = rotl(r[rd], sh) & mask(mb, me); if (i & 1) setcr0(r[ra]); break; }
        case 20: { u32 sh = (i >> 11) & 31, mb = (i >> 6) & 31, me = (i >> 1) & 31; u32 m = mask(mb, me); r[ra] = (rotl(r[rd], sh) & m) | (r[ra] & ~m); if (i & 1) setcr0(r[ra]); break; }
        case 23: { u32 mb = (i >> 6) & 31, me = (i >> 1) & 31; r[ra] = rotl(r[rd], r[rb] & 31) & mask(mb, me); if (i & 1) setcr0(r[ra]); break; }
        case 11: { s32 a = S32(r[ra]), b = S16(i); int fld = (i >> 23) & 7; setcrf(fld, a < b, a > b, a == b, xer >> 31); break; }
        case 10: { u32 a = r[ra], b = i & 0xffff; int fld = (i >> 23) & 7; setcrf(fld, a < b, a > b, a == b, xer >> 31); break; }
        case 7: r[rd] = (u32)((s64)S32(r[ra]) * (s64)S16(i)); break;
        case 8: { u64 v = (u64)(u32)S16(i) + (u64)(~r[ra]) + 1; xer = (xer & ~0x20000000u) | ((v >> 32) ? 0x20000000u : 0); r[rd] = (u32)v; break; }
        case 12: case 13: {
            u64 v = (u64)r[ra] + (u64)(u32)S16(i);
            xer = (xer & ~0x20000000u) | ((v >> 32) ? 0x20000000u : 0);
            r[rd] = (u32)v; if (op == 13) setcr0(r[rd]); break;
        }
        case 19: {
            u32 xo = (i >> 1) & 0x3ff;
            if (xo == 150) {
            } else if (xo == 33 || xo == 129 || xo == 193 || xo == 225 || xo == 257 || xo == 289 || xo == 417 || xo == 449) {
                bool x = crbit(ra), y = crbit(rb), v = false;
                switch (xo) { case 33: v = !(x | y); break; case 129: v = x & !y; break; case 193: v = x ^ y; break; case 225: v = !(x & y); break;
                              case 257: v = x & y; break; case 289: v = !(x ^ y); break; case 417: v = x | !y; break; default: v = x | y; break; }
                crset(rd, v);
            } else if (xo == 0) {
                int d = (i >> 23) & 7, s = (i >> 18) & 7; u32 v = (cr >> ((7 - s) * 4)) & 0xf;
                cr = (cr & ~(0xfu << ((7 - d) * 4))) | (v << ((7 - d) * 4));
            } else if (xo == 50) halt2("rfi", 0, pc);
            else halt2("op19 xo", xo, pc);
            break;
        }
        case 31: op31(i, pc); break;
        case 59: case 63: fp(i, op, pc); break;
        case 56: case 57: case 60: case 61: case 4: ps(i, op, pc); break;
        case 17: halt2("sc", 0, pc);
        default: halt2("unimplemented opcode", op, pc);
    }
}
