#include "port/types.h"
extern "C" { extern F32 lbl_8040579C; float fn_8018C860(float a, float b); int fn_80262888(void* o, int v); }
struct P { char pad[8]; S32 c8; };
struct O { char pad[8]; F32 f8; char pad2[8]; GP(P) p14; };
inline int Clamp(int v, int lo, int hi) { if (v < lo) return lo; if (v > hi) return hi; return v; }
inline float PitchRatio(float st) { return fn_8018C860(2.0f, st * (1.0f / 12.0f)); }
extern "C" void fn_802627C4(O* o, float f) {
    o->f8 = f;
    f += lbl_8040579C;
    int c = o->p14->c8;
    int v = (int)((float)c * PitchRatio(f));
    fn_80262888(o, Clamp(v, 0, 100000));
}
