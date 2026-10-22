#include "port/types.h"
struct V3 { F32 x, y, z; };
struct O { char pad[0xb8]; U16 col; S16 pad2; V3 v; };
extern "C" {
extern const F32 lbl_80380460[];
extern const F32 lbl_80380464[];
extern const F32 lbl_80380468[];
extern const F32 lbl_8038046C[];
extern const F32 lbl_80380470[];
extern const F32 lbl_80380474[];
void fn_8023C810(O*);
}
static inline float Map(float x)
{
    float r;
    if (!(x >= lbl_80380468[0]))
        r = lbl_80380468[0];
    else if (!(x <= lbl_8038046C[0]))
        r = lbl_80380470[0];
    else
        r = x * lbl_80380474[0];
    return r;
}
extern "C" void fn_8023C578(O* o, int c)
{
    if (c != o->col) {
        V3 t;
        t.x = (float)(c & 31) * lbl_80380460[0];
        t.y = (float)((c >> 5) & 63) * lbl_80380464[0];
        t.z = (float)(int)((unsigned)c >> 11) * lbl_80380460[0];   // logical shift (srwi), signed conversion
        o->col = c;
        t.x = Map(t.x);
        t.y = Map(t.y);
        t.z = Map(t.z);
        o->v = t;
        fn_8023C810(o);
    }
}
