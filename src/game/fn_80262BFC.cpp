#include "port/types.h"
struct Format {
    S32 kind, rate;
    void Set(S32 k, S32 r) { kind = k; rate = r; }
    Format& operator=(const Format& o) { kind = o.kind; rate = o.rate; return *this; }
};
struct Coefs { U16 a[8][2]; };
struct AdpcmHeader {  // the 0x60 bytes at the start of a .dsp file
    U32 sampleCount, nibbleCount, sampleRate;
    U16 loop, format;
    U32 loopStart, loopEnd, current;
    Coefs coefs;
    U16 gain, predScale, yn1, yn2;
    U16 loopPredScale, loopYn1, loopYn2;
};
struct VoiceAddr { U16 loop, format, loopHi, loopLo, endHi, endLo, curHi, curLo; };
struct Info { char pad[0x6c]; S32 base; };
struct Bank {
    GP(Info) info;
    U32 FirstNibble() { return (info->base << 1) + 2; }
};
extern "C" { extern S32 lbl_804070BC; extern char lbl_80382728[]; }
struct Sample {
    GP(Bank) bank;
    Format format;
    U32 start;
    VoiceAddr addr;
    Coefs coefs;
    U16 gain, predScale, yn1, yn2;
    U16 loopPredScale, loopYn1, loopYn2;
    GP(char) vt;
    // pos: address of the sample data in ARAM, in bytes; the DSP counts in nibbles.
    Sample(Bank* b, const AdpcmHeader* h, U32 pos, const Format* f)
    {
        vt = lbl_80382728;
        bank = b;
        format.Set(lbl_804070BC, 22050);
        format = *f;
        pos *= 2;
        start = pos;
        addr.loop = h->loop;
        addr.format = 0;
        if (h->loop) {
            addr.loopHi = (h->loopStart + pos) >> 16;
            addr.loopLo = h->loopStart + pos;
        } else {
            addr.loopHi = (bank->FirstNibble()) >> 16;
            addr.loopLo = bank->FirstNibble();
        }
        addr.endHi = (h->loopEnd + pos) >> 16;
        addr.endLo = h->loopEnd + pos;
        addr.curHi = (h->current + pos) >> 16;
        addr.curLo = h->current + pos;
        coefs = h->coefs;
        gain = h->gain;
        predScale = h->predScale;
        yn1 = h->yn1;
        yn2 = h->yn2;
        loopPredScale = h->loopPredScale;
        loopYn1 = h->loopYn1;
        loopYn2 = h->loopYn2;
    }
};
inline void* operator new(unsigned, Sample* p) { return p; }
// Constructor of a sample: turns the file header into voice addresses and copies the decoder state.
extern "C" Sample* fn_80262BFC(Sample* o, Bank* b, const AdpcmHeader* h, U32 pos, const Format* f)
{
    new (o) Sample(b, h, pos, f);
    return o;
}
