#include "port/types.h"
extern "C" {
extern const F32 lbl_80384910[];       // 1.0
extern F32 lbl_80384914[];             // 0.0
extern S32 lbl_804058D8;                 // current pool
void MatrixStack__Upload(void);
}
struct Pool { GP(char) base; GP(F32) next; S32 a, b, c, d; };
extern "C" Pool lbl_803DAF58[];
// Load identity into the current matrix slot, then apply.
extern "C" void MatrixStack__LoadIdentity(void)
{
    F32* m = lbl_803DAF58[lbl_804058D8].next;
    float one = lbl_80384910[0];
    m[0] = one;
    float zero = lbl_80384914[0];
    m[1] = zero;
    m[2] = zero;
    m[3] = zero;
    m[4] = zero;
    m[5] = one;
    m[6] = zero;
    m[7] = zero;
    m[8] = zero;
    m[9] = zero;
    m[10] = one;
    m[11] = zero;
    m[12] = zero;
    m[13] = zero;
    m[14] = zero;
    m[15] = one;
    MatrixStack__Upload();
}
