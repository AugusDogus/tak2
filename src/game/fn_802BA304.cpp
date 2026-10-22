#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_8020E088=1 PPC_FEWVALS=2
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
struct Pool { GP(char) base; GP(F32) next; S32 a, b, c, d; };
extern "C" {
extern Pool lbl_803DAF58[3];             // projection, model-view, texture matrix stacks
extern S32 lbl_804058D8;                 // current stack
extern S32 lbl_804060B8;                 // projection type
extern U32 lbl_803A95CC[];          // texture matrix ids
void fn_80323890(F32*, int);           // GXSetProjection
void fn_802BA698(F32*, F32*);        // 4x4 -> 3x4
void GXLoadPosMtxImm(F32*, int);
void GXLoadNrmMtxImm(F32*, int);
void GXLoadTexMtxImm(F32*, unsigned, int);
int fn_8020E088(F32*, F32*);         // 4x4 inverse, 0 if singular
int fn_802B217C(void);                   // current texture matrix slot
}
static inline void Transpose(const F32* s, F32* d)
{
    float t[16];
    for (int r = 0; r < 4; r++)
        for (int c = 0; c < 4; c++) t[c * 4 + r] = s[r * 4 + c];
    for (int i = 0; i < 16; i++) d[i] = t[i];
}
// Load the top of the current matrix stack into GX: projection, position + normal (inverse
// transpose), or texture matrix.
extern "C" void fn_802BA304(void)
{
    float a[16];
    float c[16];
    float m34[12];
    int i;
    switch (lbl_804058D8) {
    case 0:
        Transpose(lbl_803DAF58[0].next, a);
        fn_80323890(a, lbl_804060B8);
        break;
    case 1:
        for (i = 0; i < 16; i++) a[i] = lbl_803DAF58[1].next[i];
        fn_802BA698(a, m34);
        GXLoadPosMtxImm(m34, 0);
        if (fn_8020E088(a, c))
            for (i = 0; i < 16; i++) a[i] = c[i];
        Transpose(a, a);
        fn_802BA698(a, m34);
        GXLoadNrmMtxImm(m34, 0);
        break;
    case 2:
        fn_802BA698(lbl_803DAF58[2].next, m34);
        GXLoadTexMtxImm(m34, lbl_803A95CC[fn_802B217C()], 0);
        break;
    }
}
