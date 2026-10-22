#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern char lbl_803648E8[], lbl_803648FC[], lbl_80364918[];   // tunable names
void fn_8011D1C4(char* tbl, char* slot, char* name, int flag, float a, float b, float c);     // scalar tunable: default, min, max
}
// Registers the three tunables of a player move component (s; *s = player, tunable table at player+0x22c) after
// pointing its four list links at its own buffers.
extern "C" void fn_801590F4(char* s)
{
    char* b = s + 8;
    F(GP(char), b, 0xe4) = s + 0x120;
    F(GP(char), s, 8) = s + 0x140;
    F(GP(char), b, 0xc) = s + 0x140;
    F(GP(char), b, 0x40) = s + 0x180;
    fn_8011D1C4(F(GP(char), s, 0) + 0x22c, s + 0x210, lbl_803648E8, 0, 20.0f, 0.0f, 50.0f);
    fn_8011D1C4(F(GP(char), s, 0) + 0x22c, s + 0x214, lbl_803648FC, 0, 4.0f, 0.0f, 50.0f);
    fn_8011D1C4(F(GP(char), s, 0) + 0x22c, s + 0x218, lbl_80364918, 0, 30.0f, 0.0f, 50.0f);
}
