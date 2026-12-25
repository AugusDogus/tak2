#include "port/types.h"
#include "game/vtab.h"
struct Ch {
    char d[0x198];
    VS8(f0)
    VS8(f1)
    VS8(f2)
    VS8(f3)
    VS8(f4)
    VS8(f5)
    VS5(f6)
    virtual void s53();
};
struct O { char a[0x260]; GP(Ch) p0[18]; GP(Ch) p1[18]; GP(Ch) p2[18]; GP(Ch) p3[18]; char b[0xc4]; S32 v444; };
extern "C" void CMenuItem_Draw(void* p);
extern "C" void fn_802CB6EC(O* o)
{
    int n = 18;
    GP(Ch)* q = o->p3;
    do {
        q[-54]->s53();
        q[-36]->s53();
        q[-18]->s53();
        Ch* c = q[0];
        q++;
        c->s53();
    } while (--n);
    CMenuItem_Draw((char*)o + 0xc4);
    o->v444 = n;
}
