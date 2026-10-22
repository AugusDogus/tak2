// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_ARGS=a3=320,a4=40,a5=7,f1=0.75,f2=2.5
// ppcdiff: vfill=0 vstk=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/widget.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_8036A240[];              // vtable
void fn_800EDED0(char*);
void* fn_801BB8D8(int);                  // new
Widget* fn_802D6D08(void*);              // text widget constructor
}
struct Widget33 { char data[0x198]; VS8(a) VS8(b) VS8(c) VS8(d) VS1(e) virtual void SetStyle(S32 style); };   // slot 33 (+0x110)
// Constructor of a HUD text label (o) showing `text` at (x, y) with the given size and style, sibling of
// fn_800F0158: a visible text widget (+0x10) with scale 0.5; `value` goes to +0x14. Returns o.
// Owns .rodata 0x8035E188-0x8035E198 (0.5, the int-to-float magic double): the literals are used only here.
extern "C" char* fn_800EF000(char* o, const char* text, int x, int y, int style, float size, float value)
{
    F(F32, o, 0x14) = value;
    F(GP(char), o, 0xc) = lbl_8036A240;
    F(S32, o, 8) = 0;
    F(S32, o, 0) = 0;
    Widget* w = fn_802D6D08(fn_801BB8D8(0x1ec));
    F(GP(Widget), o, 0x10) = w;
    w->SetFont(1, 0xff, 2, 2);
    F(GP(Widget33), o, 0x10)->SetStyle(style);
    F(GP(Widget), o, 0x10)->SetSize(size, size);
    F(GP(Widget), o, 0x10)->SetScale(0.5f, 0.5f);
    F(GP(Widget), o, 0x10)->SetPos((float)x, (float)y);
    F(GP(Widget), o, 0x10)->SetText(text);
    F(GP(Widget), o, 0x10)->Refresh();
    fn_800EDED0(o);
    return o;
}
