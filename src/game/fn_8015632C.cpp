#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern char lbl_80364258[], lbl_80364270[], lbl_80364288[], lbl_803642AC[], lbl_803642D0[], lbl_803642E8[], lbl_80364308[], lbl_80364320[], lbl_8036433C[], lbl_80364358[], lbl_80364374[], lbl_8036439C[], lbl_803643BC[], lbl_803643D8[];   // tunable names
void AvatarConfig__RegisterFloatSetting(char* tbl, char* slot, char* name, float a, float b, float c, int flag);     // scalar tunable: default, min, max
}
// Registers the 14 tunables of a player move component (s; *s = player, tunable table at player+0x22c) after clearing
// s+0x134 and pointing its three list links at its own buffers.
extern "C" void fn_8015632C(char* s)
{
    char* b = s + 8;
    char* l1 = s + 0x104;
    char* l2 = s + 0x114;
    F(S32, s, 0x134) = 0;
    F(GP(char), b, 0x30) = l1;
    F(GP(char), b, 0x34) = l2;
    F(GP(char), b, 0xe4) = s + 0xf4;
    AvatarConfig__RegisterFloatSetting(F(GP(char), s, 0) + 0x22c, s + 0x138, lbl_80364258, 0.5f, 0.0f, 5.0f, 0);
    AvatarConfig__RegisterFloatSetting(F(GP(char), s, 0) + 0x22c, s + 0x13c, lbl_80364270, 0.5f, 0.0f, 5.0f, 0);
    AvatarConfig__RegisterFloatSetting(F(GP(char), s, 0) + 0x22c, s + 0x14c, lbl_80364288, -1.0f, -10.0f, 10.0f, 0);
    AvatarConfig__RegisterFloatSetting(F(GP(char), s, 0) + 0x22c, s + 0x148, lbl_803642AC, 1.0f, -10.0f, 10.0f, 0);
    AvatarConfig__RegisterFloatSetting(F(GP(char), s, 0) + 0x22c, s + 0x144, lbl_803642D0, 2.0f, -10.0f, 10.0f, 0);
    AvatarConfig__RegisterFloatSetting(F(GP(char), s, 0) + 0x22c, s + 0x140, lbl_803642E8, 2.200000047683716f, -10.0f, 10.0f, 0);
    AvatarConfig__RegisterFloatSetting(F(GP(char), s, 0) + 0x22c, s + 0x150, lbl_80364308, 1.0f, 0.0f, 5.0f, 0);
    AvatarConfig__RegisterFloatSetting(F(GP(char), s, 0) + 0x22c, s + 0x154, lbl_80364320, 0.20000000298023224f, 0.0f, 2.0f, 0);
    AvatarConfig__RegisterFloatSetting(F(GP(char), s, 0) + 0x22c, s + 0x158, lbl_8036433C, 4.5f, 0.0f, 10.0f, 0);
    AvatarConfig__RegisterFloatSetting(F(GP(char), s, 0) + 0x22c, s + 0x15c, lbl_80364358, 1.0f, 0.0f, 10.0f, 0);
    AvatarConfig__RegisterFloatSetting(F(GP(char), s, 0) + 0x22c, s + 0x160, lbl_80364374, 0.0f, 0.0f, 2.0f, 0);
    AvatarConfig__RegisterFloatSetting(F(GP(char), s, 0) + 0x22c, s + 0x164, lbl_8036439C, 0.0f, 0.0f, 2.0f, 0);
    AvatarConfig__RegisterFloatSetting(F(GP(char), s, 0) + 0x22c, s + 0x168, lbl_803643BC, -5.0f, -10.0f, 0.0f, 0);
    AvatarConfig__RegisterFloatSetting(F(GP(char), s, 0) + 0x22c, s + 0x16c, lbl_803643D8, 0.15000000596046448f, 0.0f, 2.0f, 0);
}
