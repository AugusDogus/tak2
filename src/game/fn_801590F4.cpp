#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern char lbl_803648E8[], lbl_803648FC[], lbl_80364918[];   // tunable names
void AvatarConfig__RegisterFloatSetting(char* tbl, char* slot, char* name, float a, float b, float c, int flag);     // scalar tunable: default, min, max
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
    AvatarConfig__RegisterFloatSetting(F(GP(char), s, 0) + 0x22c, s + 0x210, lbl_803648E8, 20.0f, 0.0f, 50.0f, 0);
    AvatarConfig__RegisterFloatSetting(F(GP(char), s, 0) + 0x22c, s + 0x214, lbl_803648FC, 4.0f, 0.0f, 50.0f, 0);
    AvatarConfig__RegisterFloatSetting(F(GP(char), s, 0) + 0x22c, s + 0x218, lbl_80364918, 30.0f, 0.0f, 50.0f, 0);
}
