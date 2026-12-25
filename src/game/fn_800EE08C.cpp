// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_ARGS=a2=30,a3=1
// ppcdiff: vfill=0 vstk=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/widget.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_8036A2F0[];              // vtable
extern S32 lbl_8040642C;                 // HUD texture set
void fn_800EDED0(char*);
void* fn_801BB8D8(int);                  // new
void fn_8029F1D4(S32);
Widget* fn_802D208C(void*);              // sprite constructor
}
struct Widget21 { char data[0x198]; VS8(a) VS8(b) VS5(c) virtual void SetPivot(float x, float y); };   // slot 21 (+0xb0)
// Constructor of a HUD timer icon (o) for `seconds` (+0x14 = seconds + 0.99): a hidden sprite (+0x18, frame 0x19
// of the HUD texture set, half scale, pivot 0.5 / 0.5, flags 0x2002, size 1); `mode` goes to +0. Returns o.
struct Icon { S32 mode; S32 w4; S32 w8; GP(char) vt; S32 one; F32 secs; GP(char) sprite; };   // typed stores let the global loads move above them
extern "C" char* fn_800EE08C(char* o, int seconds, S32 mode)
{
    Icon* ic = (Icon*)o;
    ic->secs = (float)seconds;
    ic->vt = lbl_8036A2F0;
    ic->w8 = 0;
    ic->mode = 0;
    ic->one = 1;
    ic->secs += 0.99f;
    fn_8029F1D4(lbl_8040642C);
    Widget* w = fn_802D208C(fn_801BB8D8(0x19c));
    ic->sprite = (char*)w;
    w->Init((void*)lbl_8040642C, 0x19, 0, 1, 1);
    F(GP(Widget), o, 0x18)->SetScale(0.5f, 0.5f);
    F(GP(Widget21), o, 0x18)->SetPivot(0.5f, 0.5f);
    F(GP(Widget), o, 0x18)->SetFlags(0x2002);
    F(GP(Widget), o, 0x18)->SetSize(1.0f, 1.0f);
    F(GP(Widget), o, 0x18)->Hide();
    F(GP(Widget), o, 0x18)->Refresh();
    F(S32, o, 0) = mode;
    fn_800EDED0(o);
    return o;
}
