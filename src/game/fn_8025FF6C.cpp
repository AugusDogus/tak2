#include "port/types.h"
extern "C" {
extern char lbl_80382250[];              // vtable
extern char lbl_80382318[];              // parameter base vtable
extern char lbl_803822C8[];              // parameter A vtable
extern char lbl_803822F0[];              // parameter B vtable
}
inline void* operator new(unsigned, void* p) { return p; }
// Animated parameter: value, start, vptr (+8), ..., length.
struct Fade {
    F32 value, start;
    GP(char) vt;
    Fade() { vt = lbl_80382318; value = 1.0f; }
};
struct FadeIn : Fade {
    S32 pad;
    F32 length;
    FadeIn() { start = 0.0f; length = 1.0f; vt = lbl_803822C8; }
};
struct FadeOut : Fade {
    S32 pad;
    F32 length;
    FadeOut() { start = 0.0f; length = 1.0f; vt = lbl_803822F0; }
};
struct List {
    S32 head, tail, own, count;
    List() { tail = 0; head = 0; own = 1; count = 0; }
};
struct ChannelBase {
    S32 source, w4;
    U8 b8;
    char pad9[0x48 - 9];
    F32 volume, scale;
    S32 mode;                            // 0 fading in, 1 fading out, 2 none
    FadeIn in;                           // +0x54
    FadeOut out;                         // +0x68
    S32 w7c, w80, w84, w88, w8c, w90, w94, w98, w9c;
    List voices;                         // +0xa0
    GP(char) vt;                         // +0xb0
    void Init()
    {
        vt = lbl_80382250;
        new (&in) FadeIn;
        new (&out) FadeOut;
        new (&voices) List;
        source = 0;
        w4 = 0;
        b8 = 0;
        volume = 1.0f;
        w80 = 0;
        w90 = 0;
        w94 = 0;
        w98 = 0;
        w9c = 0;
        w7c = 0;
        w84 = 0;
        w88 = 0;
        scale = 1.0f;
        mode = 2;
        w8c = 0;
    }
};
// Constructor: vtable (+0xb0), two fades, voice list, zeroed state.
extern "C" ChannelBase* fn_8025FF6C(ChannelBase* o)
{
    o->Init();
    return o;
}

