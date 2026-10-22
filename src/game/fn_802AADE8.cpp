#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
struct P { char pad[0x38]; S32 f38; };
struct X {
    char pad[0x1c];
    GP(P) p1c;
    char pad2[0x30 - 0x20];
    GP(S32) st;
    GP(signed char) ty;
};
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" int fn_802AADE8(char* o, int idx, S32* cnt) {
    char* x = F(char*, o + 0xf0, idx * 4);
    if (x && F(P*, x, 0x1c)->f38) *cnt = *cnt + 4;
    signed char top = F(signed char, x, 8);
    signed char* ty = F(signed char*, x, 0x34);
    S32* st = F(S32*, x, 0x30);
    int t1 = (unsigned char)ty[top];
    int t0 = (unsigned char)ty[top - 1];
    signed char nt = top - 1;
    F(signed char, x, 8) = nt;
    F32* fa = (F32*)&st[top];
    F32* fb = (F32*)&st[nt];
    if (t1 == t0) {
        if (t1 == 1) {
            if (st[top] > st[nt]) st[nt] = st[top];
            ty[(signed char)F(signed char, x, 8)] = t1;
            return 0;
        }
    } else if (t1 == 1) {
        *fa = (float)st[top];
    } else {
        *fb = (float)st[nt];
    }
    if (*fa > *fb) *fb = *fa;
    ty[(signed char)F(signed char, x, 8)] = 2;
    return 0;
}
