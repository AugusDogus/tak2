// ax_dsp.h - a high-level emulation of the GameCube AX DSP microcode (plan: audio). The SDK's AX library runs natively in the interpreter: it fills
// voice parameter blocks (AXPB, 0xF4 bytes, big-endian, in main memory) and builds a command list per 5 ms frame; the DSP would read both, mix 160 samples at
// 32 kHz and write the stereo result to main memory. This class does that mixing on the host. Layouts: dolsdk2004 include/dolphin/ax.h (struct _AXPB) and
// src/ax/AXCL.c (command list), src/ax/AXAux.c (aux buffers: s32 L[160], R[160], S[160]).
// Commands used by the SDK (mode 0 = stereo): 0 studio setup, 7/0x11 surround upload (ignored), 2 voice list, 3 process, 4/5 aux A/B (in, out), 0x12 compressor
// (clamp only), 0xE output (sbuffer, buffer), 0xF end.
// Simplifications: linear interpolation for every SRC type, no ITD/FIR/LPF/dpop, volume ramps applied per sample, surround channel not mixed into stereo.
#pragma once
#include "guest_mem.h"
#include <vector>

class AxDsp {
public:
    AxDsp(GuestMem& m, std::vector<u8>& aram) : mem_(m), aram_(aram) {}
    // run the command list at guest address `cl`; returns the number of voices mixed
    int run(u32 cl);
    u64 frames = 0; int last_voices = 0, active = 0;
private:
    GuestMem& mem_; std::vector<u8>& aram_;
    s32 L_[160], R_[160], S_[160], AL_[160], AR_[160], AS_[160], BL_[160], BR_[160], BS_[160];
    u32 rd32(u32 a) { return (mem_.rd16(a) << 16) | mem_.rd16(a + 2); }
    void clear_mix();
    void voice(u32 pb);
    void apply_updates(u32 pb);
    int fetch(u32 pb, u32& cur, u32& end, u32& loop, u32 fmt, bool looping, bool& stopped, int& ps, int& yn1, int& yn2);
};
