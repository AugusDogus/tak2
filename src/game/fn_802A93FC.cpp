#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_ARGS=a1=2
struct P { char pad[0x38]; S32 f38; };
struct X {
    char pad[0x1c];
    GP(P) p1c;
    char pad2[0x30 - 0x20];
    GP(S32) st;
    GP(signed char) ty;
};
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" float lbl_80384218[];
extern "C" int fn_802A93FC(char* o, int idx, S32* cnt) {
    char* x = F(char*, o + 0xf0, idx * 4);
    if (x && F(P*, x, 0x1c)->f38) *cnt = *cnt + 4;
    signed char top = F(signed char, x, 8);
    signed char* ty = F(signed char*, x, 0x34);
    S32* st = F(S32*, x, 0x30);
    int t1 = (unsigned char)ty[top];
    int t0 = (unsigned char)ty[top - 1];
    F32* fs = (F32*)st;
    if (t1 == 1) fs[top] = (float)st[top];
    if (t0 == 1) fs[(signed char)F(signed char, x, 8) - 1] = (float)st[(signed char)F(signed char, x, 8) - 1];
    F(signed char, x, 8) = F(signed char, x, 8) - 1;
    int r;
    if (fs[top] != lbl_80384218[0] && fs[top - 1] != lbl_80384218[0]) r = 1;
    else r = 0;
    st[(signed char)F(signed char, x, 8)] = r;
    ty[(signed char)F(signed char, x, 8)] = 1;
    return 0;
}
