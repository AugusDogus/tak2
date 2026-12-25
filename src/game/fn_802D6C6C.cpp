#include "port/types.h"
#include "game/vtab.h"
struct O { S32 v0; GP(char) p4;
    VS1(a)
    virtual void s1(int n);
    VS8(b) VS8(c) VS5(d)
    virtual void s23(char* s);
};
extern "C" {
int EzString__StrLen(char* s);
void* memcpy(void* d, const void* s, ...);
}
extern "C" void EzString__AssignN(O* o, char* s, int n)
{
    if (EzString__StrLen(s) < n) {
        o->s23(s);
    } else {
        if (n > o->v0) o->s1(n);
        memcpy(o->p4, s, n);
    }
}
