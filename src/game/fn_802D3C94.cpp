#include "port/types.h"
#include "game/vtab.h"
struct Ov { char z0[0x50]; F32 f50; char z1[0x110]; GP(char) p164; char z[0x30];
    VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS7(g)
    virtual void s55(int a);
};
extern "C" {
extern F32 lbl_803853B4[];
void UiAnimator__ClearKeys(void* p);
void fn_802C6DA8(void* p, float a, float b);
void fn_802C71CC(void* p, int a);
void UiAnimator__Restart(void* p, int a);
}
extern "C" void fn_802D3C94(Ov* o, float a, float b)
{
    if (!o->p164) o->s55(0);
    UiAnimator__ClearKeys(o->p164 + 0x244);
    fn_802C6DA8(o->p164 + 0x244, lbl_803853B4[0], o->f50);
    fn_802C6DA8(o->p164 + 0x244, a, b);
    fn_802C71CC(o->p164 + 0x244, 1);
    UiAnimator__Restart(o->p164 + 0x244, 0);
}
