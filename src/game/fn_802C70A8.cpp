#include "port/types.h"
#include "game/vtab.h"
struct N { char a[8]; F32 f8; F32 fc; char b[0x10]; GP(N) v20; };
struct P { char a[0x20]; GP(N) v20; };
struct O {
    char a[0x2c];
    VS8(a) VS2(b)
    virtual void s10(float x, float y);
};
extern "C" void UiAnimator__CopyKeysOffset(O* o, P* p, float x, float y)
{
    if (!p) return;
    N* n = p->v20;
    if (!n) return;
    do {
        o->s10(n->f8 + x, n->fc + y);
    } while (n);
}
