#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern char lbl_803609C4[], lbl_803609E0[], lbl_803609F8[], lbl_80360A0C[], lbl_80360A1C[];   // tunable names
void fn_8011D1C4(char* tbl, char* slot, char* name, int flag, float a, float b, float c);     // scalar tunable: default, min, max
}
// Registers the five tunables of a player move component (s; *s = player, tunable table at player+0x22c) after
// pointing its two list links at its own buffers; s+0x1e0 starts at the default of the second tunable.
extern "C" void fn_80123B04(char* s)
{
        F(GP(char), s, 0xec) = s + 0xf4;
    F(GP(char), s, 8) = s + 0x164;
    fn_8011D1C4(F(GP(char), s, 0) + 0x22c, s + 0x1b8, lbl_803609C4, 1, 2.0f, 0.0f, 10.0f);
    fn_8011D1C4(F(GP(char), s, 0) + 0x22c, s + 0x1b4, lbl_803609E0, 1, 1.0f, 0.0f, 10.0f);
    fn_8011D1C4(F(GP(char), s, 0) + 0x22c, s + 0x1bc, lbl_803609F8, 0, 0.25f, 0.0f, 2.0f);
    fn_8011D1C4(F(GP(char), s, 0) + 0x22c, s + 0x1c0, lbl_80360A0C, 1, 2.0f, 0.0f, 10.0f);
    fn_8011D1C4(F(GP(char), s, 0) + 0x22c, s + 0x1c4, lbl_80360A1C, 1, 1.2000000476837158f, 0.0f, 1.5700000524520874f);
    F(F32, s, 0x1e0) = 1.0f;
}
