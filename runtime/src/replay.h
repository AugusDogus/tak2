// replay.h - controller input recording / deterministic replay and guest-memory hashing (docs/port/record_howto.md).
// File format: "T2REC1\n" (7 bytes), u32 little-endian frame count N, then N records of 12 bytes: the PADStatus bytes for channel 0 exactly as the game
// receives them (buttons hi, buttons lo, stickX, stickY, substickX, substickY, triggerL, triggerR, analogA, analogB, err, pad) for retrace frames 0..N-1.
// Frames are the emulated VI retrace counter (OsHle::frames()), so a replay is independent of wall-clock speed and of the window.
#pragma once
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

struct InputTape {
    std::vector<std::array<uint8_t, 12>> frames;
    bool load(const std::string& path) {
        FILE* f = fopen(path.c_str(), "rb"); if (!f) return false;
        char hd[7]; uint8_t nb[4];
        if (fread(hd, 1, 7, f) != 7 || memcmp(hd, "T2REC1\n", 7) != 0 || fread(nb, 1, 4, f) != 4) { fclose(f); return false; }
        uint32_t n = nb[0] | nb[1] << 8 | nb[2] << 16 | (uint32_t)nb[3] << 24; frames.resize(n);
        for (uint32_t i = 0; i < n; i++) if (fread(frames[i].data(), 1, 12, f) != 12) { frames.resize(i); break; }
        fclose(f); return true;
    }
    bool save(const std::string& path) const {
        FILE* f = fopen(path.c_str(), "wb"); if (!f) return false;
        uint32_t n = (uint32_t)frames.size(); uint8_t nb[4] = {(uint8_t)n, (uint8_t)(n >> 8), (uint8_t)(n >> 16), (uint8_t)(n >> 24)};
        fwrite("T2REC1\n", 1, 7, f); fwrite(nb, 1, 4, f);
        for (auto& r : frames) fwrite(r.data(), 1, 12, f);
        fclose(f); return true;
    }
    // store the status the game saw at `frame` (the last read of a frame wins)
    void put(int frame, const uint8_t* st) { if (frame < 0) return; if ((size_t)frame >= frames.size()) frames.resize(frame + 1, std::array<uint8_t, 12>{}); memcpy(frames[frame].data(), st, 12); }
    // ---- T2REC2 (2026-10-06): the inputs in the order the game read them, with state save/load events, so a session with loads replays exactly.
    // T2REC1 indexed inputs by frame number: a state load rewinds the frame counter, so the frames after a load overwrote the earlier ones and the
    // loads themselves (keys, not pad input) were not recorded at all.
    struct Rec2 { uint32_t frame; uint8_t st[12]; uint8_t ev, slot; };   // ev: 0 none, 1 save slot, 2 load slot (taken at this frame's retrace)
    std::vector<Rec2> seq; bool v2 = false; size_t cur = 0;
    void put2(int frame, const uint8_t* st) { if (frame < 0) return; if (seq.empty() || seq.back().frame != (uint32_t)frame) { Rec2 r{}; r.frame = (uint32_t)frame; seq.push_back(r); } memcpy(seq.back().st, st, 12); }
    void event2(int frame, int ev, int slot) { if (seq.empty() || seq.back().frame != (uint32_t)frame) { Rec2 r{}; r.frame = (uint32_t)frame; if (!seq.empty()) memcpy(r.st, seq.back().st, 12); seq.push_back(r); } seq.back().ev = (uint8_t)ev; seq.back().slot = (uint8_t)slot; }
    bool save2(const std::string& path) const {
        FILE* f = fopen(path.c_str(), "wb"); if (!f) return false;
        uint32_t n = (uint32_t)seq.size(); uint8_t nb[4] = {(uint8_t)n, (uint8_t)(n >> 8), (uint8_t)(n >> 16), (uint8_t)(n >> 24)};
        fwrite("T2REC2\n", 1, 7, f); fwrite(nb, 1, 4, f);
        for (auto& r : seq) { uint8_t b[18]; b[0] = r.frame; b[1] = r.frame >> 8; b[2] = r.frame >> 16; b[3] = r.frame >> 24; memcpy(b + 4, r.st, 12); b[16] = r.ev; b[17] = r.slot; fwrite(b, 1, 18, f); }
        fclose(f); return true;
    }
    bool load_any(const std::string& path) {
        FILE* f = fopen(path.c_str(), "rb"); if (!f) return false; char hd[7]; uint8_t nb[4];
        if (fread(hd, 1, 7, f) != 7 || fread(nb, 1, 4, f) != 4) { fclose(f); return false; }
        uint32_t n = nb[0] | nb[1] << 8 | nb[2] << 16 | (uint32_t)nb[3] << 24;
        if (memcmp(hd, "T2REC2\n", 7) == 0) { v2 = true; seq.resize(n); for (uint32_t i = 0; i < n; i++) { uint8_t b[18]; if (fread(b, 1, 18, f) != 18) { seq.resize(i); break; } seq[i].frame = b[0] | b[1] << 8 | b[2] << 16 | (uint32_t)b[3] << 24; memcpy(seq[i].st, b + 4, 12); seq[i].ev = b[16]; seq[i].slot = b[17]; } fclose(f); return true; }
        fclose(f); return load(path);
    }
    // replay: the record for `frame`, following the sequence across rewinds (the cursor advances when the next record is this frame)
    bool get2(int frame, uint8_t* st) {
        if (seq.empty()) return false;
        if (seq[cur].frame != (uint32_t)frame && cur + 1 < seq.size() && seq[cur + 1].frame == (uint32_t)frame) cur++;
        if (seq[cur].frame != (uint32_t)frame) return false;
        memcpy(st, seq[cur].st, 12); return true;
    }
    // consumed once. The event was recorded at the retrace, BEFORE that frame's pad read (its own record, or the frame's record): at the retrace of
    // the replay the cursor can still be on the previous frame's record, so look ahead to the records of this frame (2026-10-12: recorded saves /
    // loads were never replayed: `seq[cur].frame != frame` at every event)
    int event_at(int frame, int* slot) { for (size_t i = cur; i < seq.size() && seq[i].frame <= (uint32_t)frame; i++) if (seq[i].frame == (uint32_t)frame && seq[i].ev) {
        int e = seq[i].ev; *slot = seq[i].slot; seq[i].ev = 0; return e; } return 0; }
    bool get(int frame, uint8_t* st) const { if (frame < 0 || (size_t)frame >= frames.size()) return false; memcpy(st, frames[frame].data(), 12); return true; }
};

// 64-bit FNV-1a over 8-byte words (cheap enough to run on 24 MB every few hundred frames)
inline uint64_t hash_bytes(const uint8_t* p, size_t n, uint64_t h = 1469598103934665603ull) {
    size_t i = 0; for (; i + 8 <= n; i += 8) { uint64_t w; memcpy(&w, p + i, 8); h = (h ^ w) * 1099511628211ull; h ^= h >> 29; }
    for (; i < n; i++) h = (h ^ p[i]) * 1099511628211ull; return h;
}

// ---- tiny binary (de)serialiser for save states (little-endian, no framing; the reader flags overruns instead of throwing) ----
struct BinW {
    std::vector<uint8_t> b;
    void u8(uint32_t v) { b.push_back((uint8_t)v); }
    void u32(uint32_t v) { for (int i = 0; i < 4; i++) b.push_back((uint8_t)(v >> (8 * i))); }
    void u64(uint64_t v) { u32((uint32_t)v); u32((uint32_t)(v >> 32)); }
    void f64(double d) { uint64_t v; memcpy(&v, &d, 8); u64(v); }
    void bytes(const void* p, size_t n) { const uint8_t* q = (const uint8_t*)p; b.insert(b.end(), q, q + n); }
};
struct BinR {
    const uint8_t* p; size_t n; size_t i = 0; bool ok = true;
    BinR(const uint8_t* p_, size_t n_) : p(p_), n(n_) {}
    uint32_t u8() { if (i + 1 > n) { ok = false; return 0; } return p[i++]; }
    uint32_t u32() { if (i + 4 > n) { ok = false; i = n; return 0; } uint32_t v = p[i] | p[i + 1] << 8 | p[i + 2] << 16 | (uint32_t)p[i + 3] << 24; i += 4; return v; }
    uint64_t u64() { uint64_t lo = u32(); return lo | (uint64_t)u32() << 32; }
    double f64() { uint64_t v = u64(); double d; memcpy(&d, &v, 8); return d; }
    void bytes(void* d, size_t k) { if (i + k > n) { ok = false; memset(d, 0, k); i = n; return; } memcpy(d, p + i, k); i += k; }
};
