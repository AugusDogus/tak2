#include "port/types.h"
#include "game/vtab.h"
struct O { S32 v0; GP(char) p4;
    VS1(a)
    virtual void s1(int n);
    VS8(b) VS8(c) VS5(d)
    virtual void s23(char* s);
};
extern "C" {
int fn_802D6350(char* s);
void* memcpy(void* d, const void* s, ...);
}
extern "C" void fn_802D6C6C(O* o, char* s, int n)
{
    if (fn_802D6350(s) < n) {
        o->s23(s);
    } else {
        if (n > o->v0) o->s1(n);
        memcpy(o->p4, s, n);
    }
}
