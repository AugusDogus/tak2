#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern S32 lbl_803D5298[];
extern U32 lbl_803D5268[];
void fn_802C69C4(int);
void fn_800640E8(char*, float);
void fn_8003CD2C(void);
}
struct Widget { char pad[0x198]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void Update(); };
struct Panel { char pad[8]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void Update(); };
struct Hud { char pad[0x3878]; GP(Panel) panel; GP(Widget) a; GP(Widget) b; char pad3884[8]; GP(char) meter; };
// Per-frame HUD update: the two widgets, the optional panel, then the meter fill.
extern "C" void fn_80066C10(Hud* h)
{
    if (lbl_803D5298[0] == 0) fn_802C69C4(0);
    else fn_802C69C4(-1);
    h->a->Update();
    h->b->Update();
    if (h->panel) h->panel->Update();
    fn_800640E8(h->meter + 0x276E0, (float)lbl_803D5268[0] * 0.001f);
    fn_8003CD2C();
}
