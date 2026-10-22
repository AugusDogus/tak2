// ppcdiff-run: --sane PPC_ARGS=a2=0
// ppcdiff-run: --sane PPC_ARGS=a2=1
// ppcdiff: vfill=0 vstk=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/widget.h"
extern "C" {
extern char lbl_8036A260[];              // vtable
extern const float lbl_8035E164[], lbl_8035E168[], lbl_8035E16C[], lbl_8035E170[], lbl_8035E174[], lbl_8035E178[];   // 1, 0.5, 320, 40, 550, 0
void fn_800EDED0(char*);
void* fn_801BB8D8(int);                  // new
Widget* fn_802D6D08(void*);              // text widget constructor
}
// Constructor of a HUD message label (o), on the left (x 320) for the first player view or on the right (x 550):
// a hidden centred text widget (+0x18, colour 255 / 255 / 32) with +0x14 = 0. Returns o.
extern "C" char* fn_800EEC68(char* o, int left)
{
    F(S32, o, 8) = 0;
    F(S32, o, 0) = 0;
    F(S32, o, 0x10) = 1;
    F(GP(char), o, 0xc) = lbl_8036A260;
    Widget* w = fn_802D6D08(fn_801BB8D8(0x1ec));
    F(GP(Widget), o, 0x18) = w;
    w->SetFont(1, 0xff, 2, 2);
    F(GP(Widget), o, 0x18)->SetColor(0xff, 0xff, 0x20, 0xff);
    F(GP(Widget), o, 0x18)->SetSize(lbl_8035E164[0], lbl_8035E164[0]);
    F(GP(Widget), o, 0x18)->SetScale(lbl_8035E168[0], lbl_8035E168[0]);
    if (left != 0) F(GP(Widget), o, 0x18)->SetPos(lbl_8035E16C[0], lbl_8035E170[0]);
    else F(GP(Widget), o, 0x18)->SetPos(lbl_8035E174[0], lbl_8035E170[0]);
    F(GP(Widget), o, 0x18)->Hide();
    F(S32, o, 0) = 0;
    F(F32, o, 0x14) = lbl_8035E178[0];
    fn_800EDED0(o);
    return o;
}
