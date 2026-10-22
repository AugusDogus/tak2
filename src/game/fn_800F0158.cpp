// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_ARGS=a2=320,a3=40,a4=7,f1=0.75
// ppcdiff: vfill=0 vstk=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/widget.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_8036A1B8[];              // vtable
void fn_800EDED0(char*);
void* fn_801BB8D8(int);                  // new
Widget* fn_802D6D08(void*);              // text widget constructor
}
struct Widget33 { char data[0x198]; VS8(a) VS8(b) VS8(c) VS8(d) VS1(e) virtual void SetStyle(S32 style); };   // slot 33 (+0x110)
// Constructor of a HUD text label (o) at (x, y) with the given size and style: a hidden text widget (+0x10) with
// scale (0, 0.5) and the initial text lbl_8035E240; +0x14 starts at 0. Returns o.
// Owns .rodata 0x8035E240-0x8035E260: the "Wrong Way" text (also referenced by fn_8016BA98, hence a named global
// defined first), then 0, 0.5 and the int-to-float magic double in first-use order.
extern "C" const char lbl_8035E240[10] = { 'W', 'r', 'o', 'n', 'g', ' ', 'W', 'a', 'y', 0 };   // "Wrong Way" (a string literal initialiser would be emitted twice)
extern "C" char* fn_800F0158(char* o, int x, int y, int style, float size)
{
    F(GP(char), o, 0xc) = lbl_8036A1B8;
    F(S32, o, 8) = 0;
    F(S32, o, 0) = 0;
    Widget* w = fn_802D6D08(fn_801BB8D8(0x1ec));
    F(GP(Widget), o, 0x10) = w;
    w->SetFont(1, 0xff, 2, 2);
    F(GP(Widget33), o, 0x10)->SetStyle(style);
    F(GP(Widget), o, 0x10)->SetSize(size, size);
    F(GP(Widget), o, 0x10)->SetScale(0.0f, 0.5f);
    F(GP(Widget), o, 0x10)->SetPos((float)x, (float)y);
    F(GP(Widget), o, 0x10)->SetText(lbl_8035E240);
    F(GP(Widget), o, 0x10)->Hide();
    F(GP(Widget), o, 0x10)->Refresh();
    fn_800EDED0(o);
    F(F32, o, 0x14) = 0.0f;
    return o;
}
