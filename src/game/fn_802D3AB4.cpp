#include "port/types.h"
#include "game/vtab.h"
struct W { char pad[0x198]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS7(g) virtual void S55(int); };
extern "C" {
extern F32 lbl_803853B0[];
void fn_802C7000(char*);
void fn_802C71CC(char*, int);
void fn_802C722C(char*, int);
void fn_802C6DA8(float, float, char*);
}
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802D3AB4(W* o, float a, float b, float c, float d, float e) {
    if (!F(char*, o, 0x164)) o->S55(0);
    fn_802C7000(F(char*, o, 0x164) + 0x334);
    fn_802C6DA8(lbl_803853B0[0], F(float, o, 0x64), F(char*, o, 0x164) + 0x334);
    fn_802C6DA8(a, b, F(char*, o, 0x164) + 0x334);
    fn_802C71CC(F(char*, o, 0x164) + 0x334, 1);
    fn_802C722C(F(char*, o, 0x164) + 0x334, 0);
    fn_802C7000(F(char*, o, 0x164) + 0x364);
    fn_802C6DA8(lbl_803853B0[0], F(float, o, 0x68), F(char*, o, 0x164) + 0x364);
    fn_802C6DA8(a, c, F(char*, o, 0x164) + 0x364);
    fn_802C71CC(F(char*, o, 0x164) + 0x364, 1);
    fn_802C722C(F(char*, o, 0x164) + 0x364, 0);
    fn_802C7000(F(char*, o, 0x164) + 0x394);
    fn_802C6DA8(lbl_803853B0[0], F(float, o, 0x6c), F(char*, o, 0x164) + 0x394);
    fn_802C6DA8(a, d, F(char*, o, 0x164) + 0x394);
    fn_802C71CC(F(char*, o, 0x164) + 0x394, 1);
    fn_802C722C(F(char*, o, 0x164) + 0x394, 0);
    fn_802C7000(F(char*, o, 0x164) + 0x304);
    fn_802C6DA8(lbl_803853B0[0], F(float, o, 0x60), F(char*, o, 0x164) + 0x304);
    fn_802C6DA8(a, e, F(char*, o, 0x164) + 0x304);
    fn_802C71CC(F(char*, o, 0x164) + 0x304, 1);
    fn_802C722C(F(char*, o, 0x164) + 0x304, 0);
}
