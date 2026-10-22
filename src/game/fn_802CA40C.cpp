#include "port/types.h"
#include "game/vtab.h"
struct W { char pad[0x198]; virtual ~W(); };
struct Y { char pad[0x2c]; virtual ~Y(); };
static inline W*& WP(char* b, int off) { return *(GP(W)*)(b + off); }
static inline Y*& YP(char* b, int off) { return *(GP(Y)*)(b + off); }
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_803876C0[];
extern S32 lbl_8040592C;
void fn_802CA5FC(char*);
void fn_802C68FC(char*, int);
void fn_802D2124(char*, int);
void fn_802C9548(char*, int);
}
extern "C" void fn_802CA40C(char* o, int a) {
    F(char*, o, 0x10) = lbl_803876C0;
    fn_802CA5FC(o);
    int off = 0;
    for (int n = 0x12; n; n--) {
        W* w;
        w = WP(o + 0x338, off); if (w) delete w;
        w = WP(o + 0x260, off); if (w) delete w;
        w = WP(o + 0x2a8, off); if (w) delete w;
        w = WP(o + 0x2f0, off); if (w) delete w;
        Y* y;
        y = YP(o + 0x3b0, off); if (y) delete y;
        y = YP(o + 0x3f8, off); if (y) delete y;
        off += 4;
    }
    lbl_8040592C = lbl_8040592C - 0x458;
    fn_802C68FC(o + 0x380, 2);
    fn_802D2124(o + 0xc4, 2);
    fn_802C9548(o, a);
}
