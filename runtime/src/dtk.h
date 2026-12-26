// dtk.h - the GameCube DVD audio stream ("DTK", the game's music: Data_GCN/Stream/Music/*.ADP). The drive decodes ADPCM from the disc and the AI mixes it with the AX output;
// here the stream is decoded in software (32-byte blocks = 28 stereo frames at 48 kHz, bit-exact with FFmpeg's adpcm_dtk), low-pass filtered and resampled to the 32 kHz AX
// output rate, scaled by the AI stream volumes and added to the AX buffer. The stream loops until DVDStopStreamAtEnd is requested.
#pragma once
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cmath>
#include <vector>
#include <functional>
#include <algorithm>
#include <cstring>

struct Dtk {
    typedef int16_t s16;
    bool prepared = false, playing = false, stop_at_end = false, finished = false;
    int vol_l = 0, vol_r = 0;                        // AISetStreamVolLeft/Right (0..255)
    uint64_t frames_played = 0;                      // 48 kHz frames consumed (AIGetStreamSampleCount)
    std::function<std::vector<uint8_t>(uint32_t off, uint32_t n)> reader;   // bytes [off, off+n) of the file
    uint32_t base = 0, len = 0, rd = 0;              // stream window inside the file, read cursor (bytes)

    void prepare(uint32_t off, uint32_t length) {
        base = off; len = length & ~31u; rd = 0; stop_at_end = false; finished = false; prepared = len >= 32;
        reset_decoder();
    }
    void cancel() { prepared = false; finished = false; stop_at_end = false; q.clear(); pos = 0; }
    bool ok() const { return prepared && !finished; }

    // add the stream to n stereo frames of 32 kHz AX output
    void mix(s16* buf, size_t n) {
        static const bool off = getenv("TAK2_NODTK") != nullptr; if (off || !prepared || !playing || n == 0) return;
        const double step = 48000.0 / 32000.0;
        size_t need = (size_t)(pos + (double)n * step) + 12;
        fill(need);
        if (q.size() / 2 < 20) return;
        for (size_t i = 0; i < n; i++) {
            double P = pos + (double)i * step; long i0 = (long)std::floor(P); double fr = P - (double)i0;
            if ((size_t)(i0 + 9) >= q.size() / 2) break;
            double l = 0, r = 0, wsum = 0;
            // 48 -> 32 kHz is a step of 1.5: the fraction is always one of two, and so is the kernel
            Kernel& kn = kernels_[fr >= 0.25 && fr < 0.75]; const bool known = kn.fr == fr; kn.fr = fr; double* kern = kn.h;
            for (int k = -7; k <= 8; k++) {
                double t = (double)k - fr, x = 2.0 * kFc * t;
                double& h = kern[k + 7];
                if (!known) h = (t == 0 ? 1.0 : std::sin(M_PI * x) / (M_PI * x)) * 2.0 * kFc * (0.5 + 0.5 * std::cos(M_PI * t / 8.5));
                long idx = i0 + k; if (idx < 0) continue;
                l += h * q[idx * 2]; r += h * q[idx * 2 + 1]; wsum += h;
            }
            if (wsum != 0) { l /= wsum; r /= wsum; }
            { static FILE* dw = getenv("TAK2_DTKWAV") ? fopen(getenv("TAK2_DTKWAV"), "wb") : nullptr; if (dw) { int16_t o[2] = {(int16_t)std::clamp((int)std::lround(l), -32768, 32767), (int16_t)std::clamp((int)std::lround(r), -32768, 32767)}; fwrite(o, 2, 2, dw); } }   // debug: the stream at 32 kHz before the volume (raw s16 stereo)
            int L = buf[2 * i] + (int)std::lround(l * vol_l / 255.0), R = buf[2 * i + 1] + (int)std::lround(r * vol_r / 255.0);
            buf[2 * i] = (s16)std::clamp(L, -32768, 32767); buf[2 * i + 1] = (s16)std::clamp(R, -32768, 32767);
        }
        pos += (double)n * step; frames_played += (uint64_t)((double)n * step);
        size_t drop = pos > 12 ? (size_t)pos - 12 : 0;
        if (drop && drop * 2 <= q.size()) { q.erase(q.begin(), q.begin() + drop * 2); pos -= (double)drop; }
    }

private:
    static constexpr double kFc = 15500.0 / 48000.0;   // low-pass cut-off for the 48 -> 32 kHz conversion (cycles/sample)
    struct Kernel { double fr = -1, h[16]; } kernels_[2];
    std::vector<s16> q;                                // decoded 48 kHz stereo frames (interleaved), q[0] is frame index 'drop'
    double pos = 0;
    int s1[2] = {0, 0}, s2[2] = {0, 0};
    std::vector<uint8_t> chunk; uint32_t chunk_off = 0; bool chunk_valid = false;

    void reset_decoder() { s1[0] = s1[1] = s2[0] = s2[1] = 0; q.assign(16, 0); pos = 8; chunk_valid = false; }   // 8 silent frames of history in front

    static int se4(int v) { return v >= 8 ? v - 16 : v; }
    void decode_block(const uint8_t* b) {
        s16 fr[28][2];
        for (int ch = 0; ch < 2; ch++) {
            int h = b[ch], f = h >> 4, sh = h & 15;
            for (int n = 0; n < 28; n++) {
                int nib = se4(ch == 0 ? (b[4 + n] & 15) : (b[4 + n] >> 4)), prev;
                switch (f) { case 1: prev = s1[ch] * 0x3c; break; case 2: prev = s1[ch] * 0x73 - s2[ch] * 0x34; break; case 3: prev = s1[ch] * 0x62 - s2[ch] * 0x37; break; default: prev = 0; }
                prev = std::clamp((prev + 0x20) >> 6, -(1 << 21), (1 << 21) - 1);
                int sd = ((nib * (1 << 12)) >> sh) * (1 << 6) + prev;
                fr[n][ch] = (s16)std::clamp(sd >> 6, -32768, 32767);
                s2[ch] = s1[ch]; s1[ch] = sd;
            }
        }
        for (int n = 0; n < 28; n++) { q.push_back(fr[n][0]); q.push_back(fr[n][1]); }
    }
    void fill(size_t frames_needed) {
        while (q.size() / 2 < frames_needed) {
            if (rd >= len) {
                if (stop_at_end) { finished = true; return; }
                rd = 0; s1[0] = s1[1] = s2[0] = s2[1] = 0;   // the drive repeats the stream until it is told to stop at the end
            }
            if (!chunk_valid || rd < chunk_off || rd + 32 > chunk_off + chunk.size()) {
                uint32_t n = std::min<uint32_t>(32768, len - rd); chunk = reader ? reader(base + rd, n) : std::vector<uint8_t>();
                chunk_off = rd; chunk_valid = true;
                if (chunk.size() < 32) { finished = true; return; }
            }
            decode_block(&chunk[rd - chunk_off]); rd += 32;
        }
    }
};
