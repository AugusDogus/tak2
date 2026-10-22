#include "port/types.h"
extern "C" const float lbl_80385378[];
struct O { char pad[0x50]; F32 f50, f54, f58, f5c; };
extern "C" void fn_802D33CC(O* o, unsigned c) {
    float k = lbl_80385378[0];
    o->f50 = (float)(int)(c & 0xff) * k;
    o->f54 = (float)(c >> 24) * k;
    o->f58 = (float)(int)((c >> 16) & 0xff) * k;   // bits 16-23 (extrwi 8, 8 in the original)
    o->f5c = (float)(int)((c >> 8) & 0xff) * k;    // bits 8-15
}
