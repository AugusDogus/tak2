#include "port/types.h"
extern "C" {
extern F32 lbl_803D5278[];               // frame time
extern F32 lbl_803D527C[];               // game time
extern F32 lbl_80405140;                 // flick decay time
void* memset(void*, int, unsigned);
}
static inline float Abs(float x) { return __builtin_fabs(x); }
struct FloatRide {
    char p0[0x1f4];
    F32 stamp[64];
    char p2f4[0x4f4 - 0x2f4];
    S32 cursor;
};
// Stick flick of a float-ride axis (s: history cursor +0x4f4, 64 time stamps at +0x1f4): while the stick is
// deflected the flick value is cleared. Once it is released, the strongest same-signed deflection of the last
// 0.5 s is taken from the 64-entry history (stopping at a sign change) as the flick, with a decay rate of
// -value / lbl_80405140. The flick then replaces the input and decays each frame until it crosses zero, when it
// and the history are cleared.
extern "C" void fn_80165040(FloatRide* s, F32* input, F32* value, F32* rate, F32* hist)
{
    if (Abs(*input) >= 0.0001f) {
        *value = 0.0f;
        return;
    }
    if (*value == 0.0f) {
        float now = lbl_803D527C[0];
        int i = s->cursor - 1;
        do {
            i--;
            if (i < 0) i = 63;
            float v = hist[i];
            if (!(Abs(v) < 0.0001f)) {
                if (*value != 0.0f) {
                    if (!(v * *value >= 0.0f)) i = s->cursor;
                    else if (!(Abs(v) <= Abs(*value))) *value = v;
                } else {
                    *value = v;
                }
            }
        } while (i != s->cursor && !(now - s->stamp[i] >= 0.5f));
        *rate = -*value / lbl_80405140;
    }
    *input = *value;
    if (*value != 0.0f) {
        *value += *rate * lbl_803D5278[0];
        if (!(*value * *rate < 0.0f)) {
            *value = 0.0f;
            memset(hist, 0, 0x100);
        }
    }
}
