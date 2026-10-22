// ppcdiff-run: --sane PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0x23
// ppcdiff-run: --sane PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100004=0x22
// ppcdiff: vfill=0 vstk=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/widget.h"
extern "C" {
extern char* lbl_80404F64;
S32 fn_800F0F1C(int);                    // texture of marker i
void* fn_801BB8D8(int);                  // new
void fn_8029F1D4(S32);
Widget* fn_802D208C(void*);              // sprite constructor
}
// Creates the icon sprite (+0x1c) of a HUD marker (o: texture set +0x10, position +0x14 / +0x18): frame 0x10 in
// level 0x23, else the frame of marker `idx`; half scale, flags 0x2002, size 1.
// Owns .rodata 0x8035E1B0-0x8035E1C8: a dead 0 keeps the pool 8-aligned, then 0.5, the int-to-float magic double
// and 1.0 in first-use order; the dead 0.5 of the next pool is defined after the function to fill the alignment tail.
extern "C" const float lbl_8035E1B0[1] __attribute__((section(".rodata"))) = { 0.0f };
struct Marker { char pad[0x1c]; GP(Widget) icon; };   // typed store: the global load may move above it
extern "C" void fn_800EF590(char* o, int idx)
{
    fn_8029F1D4(F(S32, o, 0x10));
    Widget* w = fn_802D208C(fn_801BB8D8(0x19c));
    ((Marker*)o)->icon = w;
    if (F(S32, F(GP(char), lbl_80404F64, 0x3a0), 4) == 0x23) {
        w->Init((void*)F(S32, o, 0x10), 0x10, 0, 1, 1);
    } else {
        S32 tex = F(S32, o, 0x10);
        w->Init((void*)tex, fn_800F0F1C(idx), 0, 1, 1);
    }
    F(GP(Widget), o, 0x1c)->SetScale(0.5f, 0.5f);
    F(GP(Widget), o, 0x1c)->SetPos((float)F(S32, o, 0x14), (float)F(S32, o, 0x18));
    F(GP(Widget), o, 0x1c)->SetFlags(0x2002);
    F(GP(Widget), o, 0x1c)->SetSize(1.0f, 1.0f);
    F(GP(Widget), o, 0x1c)->Refresh();
}
extern "C" const float lbl_8035E1C4[1] __attribute__((section(".rodata"))) = { 0.5f };
