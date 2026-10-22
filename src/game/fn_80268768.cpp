#include "port/types.h"
#include "game/vtab.h"
extern "C" const float lbl_80381E9C[]; extern "C" const float lbl_80381EA0[];
static inline float Clamp(float v, float lo, float hi) { if (v < lo) return lo; if (v > hi) return hi; return v; }
static inline float C2(float v, float lo, float hi) { if (v >= lo) { if (v > hi) return hi; return v; } return lo; }
struct Ob { char d[0x38]; F32 f38, f3c; char pad[0x54 - 0x40]; VS8(f0) VS1(f1) virtual void s9(); };
extern "C" void fn_80268768(Ob* o, float a, float b) {
    o->f38 = Clamp(a, lbl_80381E9C[0], lbl_80381EA0[0]);
    o->f3c = C2(b, lbl_80381E9C[0], lbl_80381EA0[0]);
    o->s9();
}
