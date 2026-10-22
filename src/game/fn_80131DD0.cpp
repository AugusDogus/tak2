#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff_c: vsret=3 vargs=3
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_80361690;
short fn_802ABEEC(char*, int);
}
#define G F(char*, p, 0)
// Object at cam+0x98 (vptr at +0): slots 6, 8 and 9 return a Vec3f by value.
struct Basis {
    VS6(a)
    virtual Vec3f s6(const Vec3f&);
    VS1(b)
    virtual Vec3f s8(const Vec3f&);
    virtual Vec3f s9(const Vec3f&);
};

// Latch the follow target (p+0x2824/0x2828) and derive its aim vectors (p+0x2868..0x28a8).
extern "C" void fn_80131DD0(char* p) {
    F(int, p, 0x2858) = F(int, p, 0x2824);
    F(Vec3f, p, 0x2868) = F(Vec3f, p, 0x2844);
    F(int, p, 0x28d0) = 1;
    F(int, p, 0x285c) = F(int, p, 0x2828);
    F(float, p, 0x2864) = F(float, p, 0x2830);
    if (fn_802ABEEC(F(char*, G, 0x80), 0) == 0x3e00) {
        if (F(float, p, 0x27f8) > lbl_80361690) F(float, p, 0x27f8) = lbl_80361690;
    }
    F(float, p, 0x28ac) = F(float, p, 0x27f8);
    if (F(int, p, 0x2858) != 0) {
        F(unsigned, G, 0x1dc) &= ~4;
        F(int, p, 0x2860) = F(int, p, 0x282c);
        char* c = F(char*, p, 0x2828);
        if (c != 0) {
            Vec3f v = F(Vec3f, c, 0x70) * F(Mtx33, c, 0x40);
            F(float, p, 0x28a8) = F(float, G, 0x3b4) - v.y;
            Basis* o = F(Basis*, c, 0x98);
            v = Vec3f(F(float, G, 0x398), F(float, G, 0x39c), F(float, G, 0x3a0));
            F(Vec3f, p, 0x2878) = o->s9(v);
            F(Vec3f, p, 0x2890) = o->s6(F(Vec3f, p, 0x2868));
            F(Vec3f, p, 0x2884) = o->s9(F(Vec3f, p, 0x2834));
            v = o->s8(F(Vec3f, p, 0x2868));
            v = F(Vec3f, G, 0x3a4) - v;
            float dot = (v * F(Vec3f, p, 0x2834)).Ref().Sum();
            Vec3f f = F(Vec3f, p, 0x2834) * dot;
            v = v - f;
            F(Vec3f, p, 0x289c) = o->s9(v);
        } else {
            float dot = (F(Vec3f, G, 0x3a4) * F(Vec3f, p, 0x2834)).Ref().Sum();
            Vec3f f = F(Vec3f, p, 0x2834) * dot;
            Vec3f h = F(Vec3f, G, 0x3a4) - f;
            F(Vec3f, p, 0x289c) = h;
            F(Vec3f, p, 0x2884) = F(Vec3f, p, 0x2834);
        }
    }
    if (F(int, p, 0x281c) != 0) F(int, p, 0x27e4) = 5;
    if (F(int, p, 0x2820) != 0) F(int, p, 0x27f4) = 4;
}
