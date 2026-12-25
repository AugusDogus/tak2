#include "port/types.h"
#include "game/vtab.h"
struct W { char pad[0x198]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS7(g) virtual void S55(int); };
extern "C" {
extern F32 lbl_803853AC[];
void UiAnimator__ClearKeys(char*);
void fn_802C71CC(char*, int);
void UiAnimator__Restart(char*, int);
void fn_802C6DA8(char*, float, float);
}
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802D38D4(W* o, float a, float b, float c, float d, float e) {
    if (!F(char*, o, 0x164)) o->S55(0);
    UiAnimator__ClearKeys(F(char*, o, 0x164) + 0x274);
    fn_802C6DA8(F(char*, o, 0x164) + 0x274, lbl_803853AC[0], F(float, o, 0x54));
    fn_802C6DA8(F(char*, o, 0x164) + 0x274, a, b);
    fn_802C71CC(F(char*, o, 0x164) + 0x274, 1);
    UiAnimator__Restart(F(char*, o, 0x164) + 0x274, 0);
    UiAnimator__ClearKeys(F(char*, o, 0x164) + 0x2a4);
    fn_802C6DA8(F(char*, o, 0x164) + 0x2a4, lbl_803853AC[0], F(float, o, 0x58));
    fn_802C6DA8(F(char*, o, 0x164) + 0x2a4, a, c);
    fn_802C71CC(F(char*, o, 0x164) + 0x2a4, 1);
    UiAnimator__Restart(F(char*, o, 0x164) + 0x2a4, 0);
    UiAnimator__ClearKeys(F(char*, o, 0x164) + 0x2d4);
    fn_802C6DA8(F(char*, o, 0x164) + 0x2d4, lbl_803853AC[0], F(float, o, 0x5c));
    fn_802C6DA8(F(char*, o, 0x164) + 0x2d4, a, d);
    fn_802C71CC(F(char*, o, 0x164) + 0x2d4, 1);
    UiAnimator__Restart(F(char*, o, 0x164) + 0x2d4, 0);
    UiAnimator__ClearKeys(F(char*, o, 0x164) + 0x244);
    fn_802C6DA8(F(char*, o, 0x164) + 0x244, lbl_803853AC[0], F(float, o, 0x50));
    fn_802C6DA8(F(char*, o, 0x164) + 0x244, a, e);
    fn_802C71CC(F(char*, o, 0x164) + 0x244, 1);
    UiAnimator__Restart(F(char*, o, 0x164) + 0x244, 0);
}
