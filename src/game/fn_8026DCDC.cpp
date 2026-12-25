#include "port/types.h"
struct K { char pad[0x14]; F32 f14, f18; };
struct O { char pad[8]; F32 len; char pad2[0x20 - 0xc]; S32 n; GP(K) keys; };
extern "C" {
void DebugPrintf(const char*, ...);
int fn_8026BB24(O*);
}
extern "C" float fn_8026DCDC(O* o, float t) {
    if (t < -1000000.0f || t > 1000000.0f) {
        DebugPrintf("WARNING: Bike in boonies (d = %g), warping back to (d = 0)\n", t);
        t = 0.0f;
    }
    if (o->keys[0].f18 != 0.0f) {
        float end = o->keys[o->n - 1].f18 + o->keys[o->n - 1].f14;
        if (t < o->keys[0].f18) t = o->keys[0].f18;
        else if (t > end) t = end;
    } else if (fn_8026BB24(o)) {
        while (t < 0.0f) t += o->len;
        while (t > o->len) t -= o->len;
    } else {
        if (t < 0.0f) t = 0.0f;
        else if (t > o->len) t = o->len;
    }
    return t;
}
