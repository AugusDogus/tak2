// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
typedef void (*VolFn)(void *self);
typedef struct {
    char pad[72];
    S16 adjust;
    S16 unused;
    VolFn fn;
} VolVtable;
}
// Stores the value (+0x34) clamped to [lo, hi] and runs the virtual.
extern "C" void Voice__SetVolume(void *self, float vol) {
    float lo = 0.0f;
    float hi = 1.0f;
    float v = lo;
    VolVtable *vt;
    if (!(vol < lo)) {
        if (!(vol <= hi)) v = hi; else v = vol;
    }
    PORT_F(F32, self, 0x34) = v;
    vt = PORT_F(GP(VolVtable), self, 0x54);
    vt->fn((char*)self + vt->adjust);
}
