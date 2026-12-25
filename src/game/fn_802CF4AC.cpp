#include "port/types.h"
#include "game/vtab.h"
extern "C" void fn_802D30A8(void* p, float a, float b);
struct E {
    char d[0x198];
    VS8(f0)
    VS8(f1)
    VS8(f2)
    VS4(f3)
    virtual void s28(float a, float b);
};
struct P { char d[0x18]; char sub[0x1ec]; E e[2]; };
struct Oo {
    char d[0x198];
    VS8(f0)
    VS8(f1)
    VS8(f2)
    VS8(f3)
    VS8(f4)
    VS8(f5)
    VS8(f6)
    VS8(f7)
    VS8(f8)
    VS8(f9)
    VS8(f10)
    VS8(f11)
    VS8(f12)
    VS8(f13)
    VS8(f14)
    VS8(f15)
    VS8(f16)
    VS8(f17)
    VS5(f18)
    virtual P* s149(int id);
};
extern "C" void fn_802CF4AC(Oo* o, int id, float a, float b) {
    P* p = o->s149(id);
    if (p) {
        for (int i = 0; i < 2; i++) p->e[i].s28(a, b);
        fn_802D30A8(p->d + 0x18, a, b);
    }
}
