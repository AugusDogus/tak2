#include "port/types.h"
extern "C" {
extern F32 lbl_8038519C[];
extern F32 lbl_803851A0[];
extern F32 lbl_803851A4[];
extern F32 lbl_803851A8[];
extern F32 lbl_803851AC[];
extern F32 lbl_803851B0[];
extern F32 lbl_803851B4[];
extern F32 lbl_803851B8[];
void UiAnimator__ClearKeys(void*);
void fn_802C6DA8(void*, float, float);
void UiAnimator__AppendKey(float, float, void*);
void fn_802C71CC(void*, int);
void UiAnimator__Restart(void*, int);
void fn_802C715C(void*, float);
void fn_802D1F1C(void*);
}
struct O { char pad[0x304]; GP(char) p; };
extern "C" void fn_802CD864(O* o, int a)
{
    if (a) {
        UiAnimator__ClearKeys(o->p + 0x214);
        fn_802C6DA8(o->p + 0x214, lbl_8038519C[0], lbl_803851A0[0]);
        UiAnimator__AppendKey(lbl_803851A4[0], lbl_803851A8[0], o->p + 0x214);
        UiAnimator__AppendKey(lbl_803851AC[0], lbl_803851A0[0], o->p + 0x214);
        fn_802C71CC(o->p + 0x214, 1);
        UiAnimator__Restart(o->p + 0x214, 1);
        UiAnimator__ClearKeys(o->p + 0xf4);
        fn_802C6DA8(o->p + 0xf4, lbl_8038519C[0], lbl_803851B0[0]);
        UiAnimator__AppendKey(lbl_803851B0[0], lbl_803851B4[0], o->p + 0xf4);
        UiAnimator__AppendKey(lbl_803851B0[0], lbl_803851B0[0], o->p + 0xf4);
        fn_802C71CC(o->p + 0xf4, 1);
        UiAnimator__Restart(o->p + 0xf4, 1);
        UiAnimator__ClearKeys(o->p + 0x124);
        fn_802C6DA8(o->p + 0x124, lbl_8038519C[0], lbl_803851B0[0]);
        UiAnimator__AppendKey(lbl_803851B8[0], lbl_803851B0[0], o->p + 0x124);
        UiAnimator__AppendKey(lbl_803851B0[0], lbl_803851B4[0], o->p + 0x124);
        UiAnimator__AppendKey(lbl_803851B0[0], lbl_803851B0[0], o->p + 0x124);
        fn_802C715C(o->p + 0x124, lbl_803851B8[0]);
        fn_802C71CC(o->p + 0x124, 1);
        UiAnimator__Restart(o->p + 0x124, 1);
    } else {
        fn_802D1F1C(o->p);
    }
}
