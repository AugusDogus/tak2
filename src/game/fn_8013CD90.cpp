// ppcdiff-run: PPC_ARGS=a3=0
// ppcdiff-run: PPC_ARGS=a3=1
// ppcdiff-run: PPC_ARGS=a3=0 PPC_SEEDSTUB=1
#include "port/types.h"
extern "C" {
int fn_8013D230(void*);
void fn_80138A7C(void*);
void fn_8013D374(void*, int);
int fn_8013CD4C(void*);
void fn_8013D648(void*, void*, int);
int fn_8013CD54(void*);
}
static inline void Copy3(char* d, char* s)
{
    int a = PORT_F(S32, s, 0), b = PORT_F(S32, s, 4), c = PORT_F(S32, s, 8);
    PORT_F(S32, d, 0) = a;
    PORT_F(S32, d, 4) = b;
    PORT_F(S32, d, 8) = c;
}
#define VECS(X) X(0x4, 0x2834) X(0x10, 0x2844) X(0x1c, 0x2868) X(0x28, 0x2878) X(0x34, 0x2884) X(0x40, 0x2890) X(0x4c, 0x289c) X(0x58, 0x28b0)
#define FLTS(X) X(0x64, 0x2830) X(0x68, 0x2840) X(0x6c, 0x2864) X(0x70, 0x28a8) X(0x74, 0x28d8) X(0x78, 0x28dc) X(0x7c, 0x28e4) X(0x80, 0x28e8) X(0x84, 0x2970)
#define INTS(X) X(0x88, 0x282c) X(0x8c, 0x2860) X(0x90, 0x2958) X(0x94, 0x296c)
#define BITS(X) X(0x8000, 0x281c) X(0x4000, 0x2820) X(0x2000, 0x2824) X(0x1000, 0x2858) X(0x800, 0x28bc) X(0x400, 0x28c0) X(0x200, 0x28c4) X(0x100, 0x28c8) X(0x80, 0x28d4)
#define BITS2(X) X(0x20, 0x2960) X(0x10, 0x2964)
// controller state block: save (save != 0) into / restore from the buffer b, then the derived part
extern "C" int fn_8013CD90(char* o, char* b, int save)
{
    if (save) {
        PORT_F(S32, b, 0) = fn_8013D230(o);
#define SV(bo, oo) Copy3(b + bo, o + oo);
        VECS(SV)
#define SF(bo, oo) PORT_F(F32, b, bo) = PORT_F(F32, o, oo);
        FLTS(SF)
#define SI(bo, oo) PORT_F(S32, b, bo) = PORT_F(S32, o, oo);
        INTS(SI)
        PORT_F(U8, b, 0x98) = PORT_F(U8, o, 0x28e0);
        PORT_F(U8, b, 0x99) = PORT_F(U8, o, 0x28e1);
        unsigned w = PORT_F(U32, b, 0x98);
#define SB(m, oo) if (PORT_F(U32, o, oo) & 1) w |= m; else w &= ~(unsigned)m;
        BITS(SB)
        if (PORT_F(S32, o, 0x2974) != 0) w |= 0x40; else w &= ~0x40u;
        BITS2(SB)
        PORT_F(U32, b, 0x98) = w;
    } else {
#define RV(bo, oo) Copy3(o + oo, b + bo);
        VECS(RV)
#define RF(bo, oo) PORT_F(F32, o, oo) = PORT_F(F32, b, bo);
        FLTS(RF)
#define RI(bo, oo) PORT_F(S32, o, oo) = PORT_F(S32, b, bo);
        INTS(RI)
        PORT_F(U8, o, 0x28e0) = PORT_F(U8, b, 0x98);
        PORT_F(U8, o, 0x28e1) = PORT_F(U8, b, 0x99);
        unsigned w = PORT_F(U32, b, 0x98);
#define RB(m, oo) PORT_F(U32, o, oo) = (w & m) ? 1 : 0;
        BITS(RB)
        BITS2(RB)
        if (w & 0x40)
            fn_80138A7C(o);
        fn_8013D374(o, PORT_F(S32, b, 0));
    }
    int n = fn_8013CD4C(o);
    fn_8013D648(o, b + n, save);
    return fn_8013CD54(o);
}
