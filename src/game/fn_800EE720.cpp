// ppcdiff-run: --sane PPC_ARGS=a3=0
// ppcdiff-run: --sane PPC_ARGS=a3=1
// ppcdiff: vfill=0 vstk=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/widget.h"
extern "C" {
extern char lbl_8036A298[];              // vtable
void fn_800EDED0(char*);
void* fn_801BB8D8(int);                  // new
Widget* fn_802D6D08(void*);              // text widget constructor
}
// Constructor of the countdown label (o) for `seconds`, on the left (x 320) for the first player view or on the
// right (x 550): a hidden centred text widget (+0x1c), time seconds + 1 (+0x14), rate 6 (+0x18), fade 0 / 1.
extern "C" char* fn_800EE720(char* o, int seconds, int left)
{
    F(S32, o, 8) = 0;
    F(S32, o, 0) = 0;
    F(S32, o, 0x10) = 1;
    F(GP(char), o, 0xc) = lbl_8036A298;
    Widget* w = fn_802D6D08(fn_801BB8D8(0x1ec));
    F(GP(Widget), o, 0x1c) = w;
    w->SetFont(1, 0xff, 2, 2);
    F(GP(Widget), o, 0x1c)->SetColor(0xff, 0x20, 0x20, 0xff);
    F(GP(Widget), o, 0x1c)->SetSize(1.0f, 1.0f);
    F(GP(Widget), o, 0x1c)->SetScale(0.5f, 0.5f);
    if (left != 0) F(GP(Widget), o, 0x1c)->SetPos(320.0f, 40.0f);
    else F(GP(Widget), o, 0x1c)->SetPos(550.0f, 40.0f);
    F(GP(Widget), o, 0x1c)->Hide();
    F(F32, o, 0x14) = (float)seconds + 1.0f;
    F(F32, o, 0x18) = 6.0f;
    F(F32, o, 0x24) = 0.0f;
    F(F32, o, 0x28) = 1.0f;
    F(S32, o, 0) = 0;
    F(S32, o, 0x20) = 0;
    fn_800EDED0(o);
    return o;
}
