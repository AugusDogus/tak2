#include "port/types.h"
#include "game/vtab.h"
struct Ov {
    char d[0x10];
    VS8(f0)
    VS8(f1)
    VS8(f2)
    VS8(f3)
    VS1(f4)
    virtual void s33();
    VS5(f5)
    virtual void s39(int a);
    VS8(f6)
    VS4(f7)
    virtual void s52(int* p);
};
struct O : Ov { S32 v14; char a[0x74]; GP(S32) v8c; GP(S32) v90; S32 v94; };
extern "C" S32* BaseMenu__GetFocus(O* o)
{
    if (!o->v90) {
        S32* p = o->v8c;
        if (p) o->s52((S32*)p[1]);
    }
    return o->v90;
}
