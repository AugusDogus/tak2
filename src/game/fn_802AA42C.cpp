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
extern "C" int fn_802AA42C(char* o, int idx, S32* cnt) {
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
    if (v4 != 0xffff) {
        int sel;
        switch (v2 & 0x30100) {
        case 0x100: sel = 1; break;
        case 0x10000: sel = 2; break;
        case 0x20000: sel = 3; break;
        default: sel = 0; break;
        }
        F(int, o + 0x178, sel * 4) = v4;
        F(int, o + 0x198, sel * 4) = v3;
        F(int, o + 0x188, sel * 4) = v2;
        fn_802A6700((O*)o, v4, v3, v2, v1);
    }
    return 0;
}
