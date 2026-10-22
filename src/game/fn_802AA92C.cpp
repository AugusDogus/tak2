#include "port/types.h"
struct P { char pad[0x38]; S32 f38; };
struct X {
    char pad[0x1c];
    GP(P) p1c;
    char pad2[0x30 - 0x20];
    GP(S32) st;
};
struct XX : X { };
struct S { char pad[8]; signed char top; };
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct O { char pad[0xf0]; GP(X) x[4]; };
extern "C" void fn_802A6700(O*, int, int, int, int);
extern "C" void fn_802B02D0(char*, int);
extern "C" int fn_802AA92C(char* o, int idx, S32* cnt) {
    char* x = F(char*, o + 0xf0, idx * 4);
    if (x && F(P*, x, 0x1c)->f38) *cnt = *cnt + 4;
    signed char c = F(signed char, x, 8);
    S32* st = F(S32*, x, 0x30);
    F(signed char, x, 8) = c - 1;
    int v1 = st[c];
    signed char c2 = c - 1;
    F(signed char, x, 8) = c2 - 1;
    int v2 = st[c2];
    signed char c3 = c2 - 1;
    F(signed char, x, 8) = c3 - 1;
    int v3 = st[c3];
    signed char c4 = c3 - 1;
    F(signed char, x, 8) = c4 - 1;
    int v4 = st[c4];
    signed char c5 = c4 - 1;
    F(signed char, x, 8) = c5 - 1;
    int v5 = st[c5];
    if (v5 != 0xffff) {
        int sel;
        switch (v3 & 0x30100) {
        case 0x100: sel = 1; break;
        case 0x10000: sel = 2; break;
        case 0x20000: sel = 3; break;
        default: sel = 0; break;
        }
        fn_802A6700((O*)o, v5, v4, v3, v1);
        fn_802B02D0(o + 0x108 + sel * 0x14, (unsigned short)v2);
    }
    return 0;
}
