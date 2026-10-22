#include <map>
#include <cmath>
#include <algorithm>
#include "ax_dsp.h"
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <cstdlib>

namespace {
// AXPB field offsets (bytes)
enum { NEXT = 0x00, SRCSEL = 0x08, MIXCTRL = 0x0C, STATE = 0x0E, MIX = 0x12, UPD = 0x44, VE = 0x64, ADDR = 0x6E, ADPCM = 0x7E, SRC = 0xA6, LOOPPS = 0xB4 };
inline int clamp16(int v) { return v < -32768 ? -32768 : v > 32767 ? 32767 : v; }
}

void AxDsp::clear_mix() {
    memset(L_, 0, sizeof L_); memset(R_, 0, sizeof R_); memset(S_, 0, sizeof S_); memset(AL_, 0, sizeof AL_); memset(AR_, 0, sizeof AR_);
    memset(AS_, 0, sizeof AS_); memset(BL_, 0, sizeof BL_); memset(BR_, 0, sizeof BR_); memset(BS_, 0, sizeof BS_);
}

// The CPU queues partial PB patches (offset/value pairs) per 32-sample subframe; applying all of them up front is the simplification.
void AxDsp::apply_updates(u32 pb) {
    u32 data = rd32(pb + UPD + 0x0A);
    if (!data) return;
    u32 total = 0; for (int i = 0; i < 5; i++) total += mem_.rd16(pb + UPD + 2 * i);
    static const char* tr = getenv("TAK2_AXTRACE"); static unsigned long long t0 = 0, t1 = 0; static bool init = false; if (tr && !init) { init = true; sscanf(tr, "%llu-%llu", &t0, &t1); }
    for (u32 k = 0; k < total && k < 128; k++) {
        u32 off = mem_.rd16(data + 4 * k), val = mem_.rd16(data + 4 * k + 2);
        if (tr && frames >= t0 && frames < t1) fprintf(stderr, "[axu] f%llu pb %08X upd %u/%u off %02X val %04X\n", (unsigned long long)frames, pb, k, total, off, val);
        if (off < 0x7A) mem_.wr16(pb + 2 * off, val);
    }
    for (int i = 0; i < 5; i++) mem_.wr16(pb + UPD + 2 * i, 0);
}

// next source sample of the voice (advances `cur`); handles loop and end
int AxDsp::fetch(u32 pb, u32& cur, u32& end, u32& loop, u32 fmt, bool looping, bool& stopped, int& ps, int& yn1, int& yn2) {
    if (stopped) return 0;
    int s = 0;
    if (fmt == 0) {   // ADPCM: addresses in nibbles, 16 nibbles (8 bytes) per frame, 14 samples
        if ((cur & 15) < 2) { u32 hb = (cur & ~15u) >> 1; if (hb + 8 > aram_.size()) { stopped = true; return 0; } ps = aram_[hb]; cur = (cur & ~15u) + 2; }
        u32 byte = cur >> 1; if (byte >= aram_.size()) { stopped = true; return 0; }
        int nib = (cur & 1) ? (aram_[byte] & 15) : (aram_[byte] >> 4);
        if (nib >= 8) nib -= 16;
        int idx = (ps >> 4) & 7, sc = 1 << (ps & 15);
        int c1 = (s16)mem_.rd16(pb + ADPCM + idx * 4), c2 = (s16)mem_.rd16(pb + ADPCM + idx * 4 + 2);
        s = clamp16((((nib * sc) << 11) + 1024 + c1 * yn1 + c2 * yn2) >> 11);
        yn2 = yn1; yn1 = s;
    } else if (fmt == 10) {   // PCM16, addresses in samples
        u32 byte = cur * 2; if (byte + 2 > aram_.size()) { stopped = true; return 0; }
        s = (s16)((aram_[byte] << 8) | aram_[byte + 1]);
    } else {                  // PCM8 (25), addresses in bytes
        if (cur >= aram_.size()) { stopped = true; return 0; }
        s = (int)(s8)aram_[cur] << 8;
    }
    if (cur == end) {
        if (looping) {
            cur = loop;
            if (fmt == 0) { ps = mem_.rd16(pb + LOOPPS); yn1 = (s16)mem_.rd16(pb + LOOPPS + 2); yn2 = (s16)mem_.rd16(pb + LOOPPS + 4); }
        } else stopped = true;
    } else cur++;
    return s;
}

void AxDsp::voice(u32 pb) {
    apply_updates(pb);
    if (mem_.rd16(pb + STATE) == 0) return;
    active++;
    static int dbg = 0;
    if (getenv("TAK2_AXDBG") && dbg++ < 12) fprintf(stderr, "[ax] voice pb %08X state %u mixctrl %04X fmt %u loop %u cur %08X end %08X ratio %08X vL %04X vR %04X ve %04X\n", pb, mem_.rd16(pb + STATE), mem_.rd16(pb + MIXCTRL), mem_.rd16(pb + ADDR + 2), mem_.rd16(pb + ADDR), rd32(pb + ADDR + 12), rd32(pb + ADDR + 8), rd32(pb + SRC), mem_.rd16(pb + MIX), mem_.rd16(pb + MIX + 4), mem_.rd16(pb + VE));
    u32 mc = mem_.rd16(pb + MIXCTRL);
    { static const char* tr = getenv("TAK2_AXTRACE"); static unsigned long long t0 = 0, t1 = 0; static bool init = false; if (tr && !init) { init = true; sscanf(tr, "%llu-%llu", &t0, &t1); }   // TAK2_AXTRACE=F0-F1: every active voice per AX frame in that range
      if (tr && frames >= t0 && frames < t1) { u32 cu = rd32(pb + ADDR + 12); u32 by = mem_.rd16(pb + ADDR + 2) == 0 ? cu / 2 : (mem_.rd16(pb + ADDR + 2) == 10 ? cu * 2 : cu); unsigned char d[4] = {0, 0, 0, 0}; if (by + 4 <= aram_.size()) memcpy(d, &aram_[by], 4);
        fprintf(stderr, "[axt] f%llu pb %08X st %u mc %04X fmt %u loop %u la %08X end %08X cur %08X ratio %08X vL %04X vR %04X ve %04X aram %02X%02X%02X%02X coef %04X%04X%04X%04X ps %04X yn %04X %04X\n", (unsigned long long)frames, pb, mem_.rd16(pb + STATE), mc, mem_.rd16(pb + ADDR + 2), mem_.rd16(pb + ADDR), rd32(pb + ADDR + 4), rd32(pb + ADDR + 8), cu, rd32(pb + SRC), mem_.rd16(pb + MIX), mem_.rd16(pb + MIX + 4), mem_.rd16(pb + VE), d[0], d[1], d[2], d[3], mem_.rd16(pb + ADPCM), mem_.rd16(pb + ADPCM + 2), mem_.rd16(pb + ADPCM + 4), mem_.rd16(pb + ADPCM + 6), mem_.rd16(pb + ADPCM + 0x22), mem_.rd16(pb + ADPCM + 0x24), mem_.rd16(pb + ADPCM + 0x26)); } }
    if (getenv("TAK2_AXVOICES") && (frames % 200) == 7) fprintf(stderr, "[axv] f%llu pb %08X fmt %u loop %u cur %08X end %08X ratio %08X mix %04X vL %04X vR %04X ve %04X\n", (unsigned long long)frames, pb, mem_.rd16(pb + ADDR + 2), mem_.rd16(pb + ADDR), rd32(pb + ADDR + 12), rd32(pb + ADDR + 8), rd32(pb + SRC), mc, mem_.rd16(pb + MIX + 2), mem_.rd16(pb + MIX + 4), mem_.rd16(pb + VE)), [&] { u32 b = rd32(pb + ADDR + 12) >> 1; int nz = 0; for (u32 k = 0; k < 256 && b + k < aram_.size(); k++) nz += aram_[b + k] != 0; fprintf(stderr, "[axv]   aram nonzero bytes in 256 ahead: %d, coef0 %04X %04X\n", nz, mem_.rd16(pb + ADPCM), mem_.rd16(pb + ADPCM + 2)); }();
    u32 fmt = mem_.rd16(pb + ADDR + 2), looping = mem_.rd16(pb + ADDR);
    u32 loop = rd32(pb + ADDR + 4), end = rd32(pb + ADDR + 8), cur = rd32(pb + ADDR + 12);
    u32 ratio = rd32(pb + SRC);
    u32 frac = mem_.rd16(pb + SRC + 4);
    int a = (s16)mem_.rd16(pb + SRC + 6 + 4), b = (s16)mem_.rd16(pb + SRC + 6 + 6);   // last_samples[2], [3]
    int ps = mem_.rd16(pb + ADPCM + 0x22), yn1 = (s16)mem_.rd16(pb + ADPCM + 0x24), yn2 = (s16)mem_.rd16(pb + ADPCM + 0x26);
    bool stopped = false;
    if (ratio == 0) ratio = 0x10000;
    int env = mem_.rd16(pb + VE), envd = (s16)mem_.rd16(pb + VE + 2);
    // volumes: index into the mix block (u16 pairs: value, delta)
    struct Vol { u32 off; u32 bit; int* dstL; };
    auto vol = [&](u32 field) { return (int)mem_.rd16(pb + MIX + field * 4); };
    auto dlt = [&](u32 field) { return (int)(s16)mem_.rd16(pb + MIX + field * 4 + 2); };
    // fields: 0 L, 1 R, 2 AuxA L, 3 AuxA R, 4 AuxB L, 5 AuxB R, 6 AuxB S, 7 S, 8 AuxA S
    struct Out { s32* buf; u32 enable; u32 ramp; int v, d; } outs[9] = {
        {L_, 0x1, 0x8, 0, 0}, {R_, 0x2, 0x8, 0, 0}, {AL_, 0x10, 0x40, 0, 0}, {AR_, 0x20, 0x40, 0, 0}, {BL_, 0x200, 0x800, 0, 0}, {BR_, 0x400, 0x800, 0, 0},
        {BS_, 0x1000, 0x2000, 0, 0}, {S_, 0x4, 0x8, 0, 0}, {AS_, 0x80, 0x100, 0, 0}};
    for (int k = 0; k < 9; k++) { outs[k].v = vol(k); outs[k].d = (mc & outs[k].ramp) ? dlt(k) : 0; }
    static const char* vd = getenv("TAK2_AXDUMP"); static long long d0 = getenv("TAK2_AXDUMP_FROM") ? atoll(getenv("TAK2_AXDUMP_FROM")) : 0; const bool dump_on = vd && (long long)frames >= d0 && (long long)frames < d0 + 2400; std::vector<short> dumpv;   // debug: per-voice dry output (sample x envelope, before the mix volumes): blocks of (AX frame u32, n u32, n x s16)
    for (int i = 0; i < 160; i++) {
        // linear interpolation between the two most recent source samples
        int smp = a + (int)(((int64_t)(b - a) * (int)frac) >> 16);
        int e = env < 0 ? 0 : env > 0x8000 ? 0x8000 : env;
        int x = (smp * e) >> 15;
        for (int k = 0; k < 9; k++) {
            if (!(mc & outs[k].enable)) continue;
            int v = outs[k].v + outs[k].d * (i + 1); v = v < 0 ? 0 : v > 0xFFFF ? 0xFFFF : v;
            outs[k].buf[i] += (int)(((int64_t)x * v) >> 15);
        }
        if (dump_on) dumpv.push_back((short)std::max(-32768, std::min(32767, x)));
        env += envd;
        frac += ratio;
        while (frac >= 0x10000) { frac -= 0x10000; a = b; b = fetch(pb, cur, end, loop, fmt, looping, stopped, ps, yn1, yn2); }
        if (stopped && a == 0 && b == 0) break;
    }
    if (dump_on) { static std::map<u32, FILE*> fs; FILE*& f = fs[pb]; if (!f) { char fn[600]; snprintf(fn, sizeof fn, "%s/pb_%08X.raw", vd, pb); f = fopen(fn, "wb"); }
        if (f) { u32 hd[2] = {(u32)frames, (u32)dumpv.size()}; fwrite(hd, 4, 2, f); fwrite(dumpv.data(), 2, dumpv.size(), f); fflush(f); } }
    // write the DSP-owned state back
    for (int k = 0; k < 9; k++) if (mc & outs[k].ramp) { int v = outs[k].v + outs[k].d * 160; v = v < 0 ? 0 : v > 0xFFFF ? 0xFFFF : v; mem_.wr16(pb + MIX + k * 4, v); }
    mem_.wr16(pb + VE, env < 0 ? 0 : env > 0xFFFF ? 0xFFFF : env);
    mem_.wr16(pb + ADDR + 12, cur >> 16); mem_.wr16(pb + ADDR + 14, cur & 0xffff);
    mem_.wr16(pb + SRC + 4, frac); mem_.wr16(pb + SRC + 6 + 4, a & 0xffff); mem_.wr16(pb + SRC + 6 + 6, b & 0xffff);
    mem_.wr16(pb + ADPCM + 0x22, ps); mem_.wr16(pb + ADPCM + 0x24, yn1 & 0xffff); mem_.wr16(pb + ADPCM + 0x26, yn2 & 0xffff);
    if (stopped) mem_.wr16(pb + STATE, 0);
}

int AxDsp::run(u32 cl) {
    clear_mix();
    int voices = 0; active = 0;
    u32 p = cl;
    for (int guard = 0; guard < 64; guard++) {
        u32 cmd = mem_.rd16(p); p += 2;
        { static const bool cl = getenv("TAK2_AXCMDLOG") != nullptr; static unsigned cnt[32]; if (cl) { cnt[cmd & 31]++; if (cmd == 0x0F && frames % 400 == 0) { fprintf(stderr, "[axcmd] f%llu", (unsigned long long)frames); for (int k = 0; k < 32; k++) if (cnt[k]) fprintf(stderr, " %02X:%u", k, cnt[k]); fprintf(stderr, "\n"); } } }   // debug: command counts
        auto addr = [&]() { u32 v = rd32(p); p += 4; return v; };
        switch (cmd) {
        case 0x00: addr(); break;                       // studio (dpop) setup
        case 0x07: case 0x11: addr(); break;            // surround upload: ignored
        case 0x02: {                                    // voice list
            u32 pb = addr();
            if (getenv("TAK2_AXDBG") && frames % 2000 == 5) { fprintf(stderr, "[ax] frame %llu pb list at %08X; states:", (unsigned long long)frames, pb); u32 q = pb; for (int n = 0; q && n < 64; n++) { fprintf(stderr, " %u", mem_.rd16(q + STATE)); q = rd32(q + NEXT); } fprintf(stderr, "\n"); }
            for (int n = 0; pb && n < 64; n++) { voices++; voice(pb); pb = rd32(pb + NEXT); }
            break;
        }
        case 0x03: break;
        case 0x04: case 0x05: {                         // aux A / B: hand the accumulated send to the CPU, bring back its processed result
            u32 in = addr(), out = addr();
            s32* ba[3] = {cmd == 4 ? AL_ : BL_, cmd == 4 ? AR_ : BR_, cmd == 4 ? AS_ : BS_};
            for (int c = 0; c < 3; c++) {
                for (int i = 0; i < 160; i++) { mem_.wr32(in + (c * 160 + i) * 4, (u32)ba[c][i]); ba[c][i] = 0; }
            }
            s32* mx[3] = {L_, R_, S_};
            static const bool aux_off = getenv("TAK2_AUX_OFF") != nullptr;   // debug: drop the effect returns (dry mix only)
            static const bool auxlog = getenv("TAK2_AUXLOG") != nullptr;    // debug: send / return level of aux A and B every 50 AX frames (0.25 s)
            if (auxlog) { static double se[2], re[2]; static int pk[2]; int k = cmd - 4; for (int i = 0; i < 160; i++) { double v = (s32)mem_.rd32(in + i * 4), w = (s32)mem_.rd32(out + i * 4); se[k] += v * v; re[k] += w * w; pk[k] = std::max(pk[k], std::abs((int)w)); }
                if (frames % 50 == 0) { fprintf(stderr, "[aux] f%llu %c send rms %.0f return rms %.0f peak %d (in %08X out %08X)\n", (unsigned long long)frames, 'A' + k, std::sqrt(se[k] / 8000), std::sqrt(re[k] / 8000), pk[k], in, out); se[k] = re[k] = 0; pk[k] = 0; } }
            if (!aux_off) for (int c = 0; c < 3; c++) for (int i = 0; i < 160; i++) mx[c][i] += (s32)mem_.rd32(out + (c * 160 + i) * 4);
            break;
        }
        case 0x10: addr(); addr(); break;
        case 0x13: for (int k = 0; k < 6; k++) addr(); break;
        case 0x12: p += 4; addr(); break;               // compressor: params + table, handled as a clamp
        case 0x0E: {
            u32 sb = addr(), buf = addr();
            for (int i = 0; i < 160; i++) {
                mem_.wr16(buf + i * 4, (u16)clamp16(L_[i])); mem_.wr16(buf + i * 4 + 2, (u16)clamp16(R_[i]));
                mem_.wr32(sb + i * 4, (u32)S_[i]);
            }
            break;
        }
        case 0x0F: frames++; last_voices = active; return voices;
        default: fprintf(stderr, "AX command list: unknown command %02X at %08X\n", cmd, p - 2); frames++; return voices;
        }
    }
    return voices;
}
