#include "port/types.h"
#include "game/vtab.h"
struct OB { char pad[0x10]; VS8(a) VS8(b) VS8(c) VS8(d) VS4(e) virtual void S36(); };
struct O : OB { char pad2[0x178 - 0x14]; GP(char) p178; char pad3[0x6a4c - 0x17c]; S32 i6a4c; };
extern "C" {
extern F32 lbl_8038517C[];
extern F32 lbl_80385180[];
extern F32 lbl_80385184[];
void fn_802D1F1C(char*);
void fn_802C71CC(char*, int);
void UiAnimator__Restart(char*, int);
void fn_802C6DA8(char*, float, float);
}
extern "C" void fn_802CD268(O* o, int a, float t) {
    o->i6a4c = 0;
    fn_802D1F1C(o->p178);
    if (!a) {
        fn_802C71CC(o->p178 + 0xf4, 1);
        fn_802C6DA8(o->p178 + 0xf4, lbl_8038517C[0], lbl_80385180[0]);
        fn_802C6DA8(o->p178 + 0xf4, t, lbl_8038517C[0]);
        UiAnimator__Restart(o->p178 + 0xf4, 0);
        fn_802C71CC(o->p178 + 0x124, 1);
        fn_802C6DA8(o->p178 + 0x124, lbl_8038517C[0], lbl_80385180[0]);
        fn_802C6DA8(o->p178 + 0x124, t, lbl_8038517C[0]);
        UiAnimator__Restart(o->p178 + 0x124, 0);
        fn_802C71CC(o->p178 + 0x304, 1);
        fn_802C6DA8(o->p178 + 0x304, lbl_8038517C[0], lbl_80385180[0]);
        fn_802C6DA8(o->p178 + 0x304, t * lbl_80385184[0], lbl_80385180[0]);
        fn_802C6DA8(o->p178 + 0x304, t, lbl_8038517C[0]);
        UiAnimator__Restart(o->p178 + 0x304, 0);
    }
    o->S36();
}
