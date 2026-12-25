#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern char lbl_80360578[], lbl_8036058C[], lbl_803605A4[], lbl_803605BC[], lbl_803605DC[], lbl_803605FC[], lbl_80360618[], lbl_80360634[], lbl_8036064C[], lbl_80360668[], lbl_80360680[], lbl_80360698[], lbl_803606B0[], lbl_803606D4[], lbl_803606F0[], lbl_80360708[];   // tunable names
void AvatarConfig__RegisterFloatSetting(char* tbl, char* slot, char* name, float a, float b, float c, int flag);     // scalar tunable: default, min, max
}
// Registers 17 tunables of a player move component (s; *s = player, tunable table at player+0x22c) after pointing
// its three list links at its own buffers (s+0xec -> s+0xf4, s+0x3c -> s+0x114, s+0x38 -> s+0x104).
extern "C" void fn_8011E8BC(char* s)
{
    char* l1 = s + 0x104;
    char* l2 = s + 0x114;
    char* lf = s + 0xf4;
    char* b = s + 8;
    F(GP(char), b, 0x30) = l1;
    F(GP(char), b, 0x34) = l2;
    F(GP(char), b, 0xe4) = lf;
    AvatarConfig__RegisterFloatSetting(F(GP(char), s, 0) + 0x22c, s + 0x148, lbl_80360578, 5.0f, 0.0f, 20.0f, 1);
    AvatarConfig__RegisterFloatSetting(F(GP(char), s, 0) + 0x22c, s + 0x14c, lbl_8036058C, -6.0f, -20.0f, 0.0f, 1);
    AvatarConfig__RegisterFloatSetting(F(GP(char), s, 0) + 0x22c, s + 0x150, lbl_803605A4, 0.7850000262260437f, 0.0f, 1.5700000524520874f, 1);
    AvatarConfig__RegisterFloatSetting(F(GP(char), s, 0) + 0x22c, s + 0x154, lbl_803605BC, 0.3930000066757202f, 0.0f, 1.5700000524520874f, 1);
    AvatarConfig__RegisterFloatSetting(F(GP(char), s, 0) + 0x22c, s + 0x158, lbl_803605DC, 0.5f, 0.0f, 20.0f, 1);
    AvatarConfig__RegisterFloatSetting(F(GP(char), s, 0) + 0x22c, s + 0x15c, lbl_803605FC, 0.7850000262260437f, 0.0f, 1.5700000524520874f, 1);
    AvatarConfig__RegisterFloatSetting(F(GP(char), s, 0) + 0x22c, s + 0x160, lbl_80360618, 5.0f, 0.0f, 20.0f, 1);
    AvatarConfig__RegisterFloatSetting(F(GP(char), s, 0) + 0x22c, s + 0x124, lbl_80360634, 6.0f, 0.0f, 10.0f, 0);
    AvatarConfig__RegisterFloatSetting(F(GP(char), s, 0) + 0x22c, s + 0x128, lbl_8036064C, 0.05000000074505806f, 0.0f, 1.0f, 0);
    AvatarConfig__RegisterFloatSetting(F(GP(char), s, 0) + 0x22c, s + 0x12c, lbl_80360668, 6.0f, 0.0f, 10.0f, 0);
    AvatarConfig__RegisterFloatSetting(F(GP(char), s, 0) + 0x22c, s + 0x130, lbl_80360680, 0.20000000298023224f, 0.0f, 2.0f, 0);
    AvatarConfig__RegisterFloatSetting(F(GP(char), s, 0) + 0x22c, s + 0x134, lbl_80360698, 20.0f, 0.0f, 100.0f, 0);
    AvatarConfig__RegisterFloatSetting(F(GP(char), s, 0) + 0x22c, s + 0x138, lbl_803606B0, 1.0f, 0.0f, 2.0f, 0);
    AvatarConfig__RegisterFloatSetting(F(GP(char), s, 0) + 0x22c, s + 0x13c, lbl_803606D4, 0.0f, 0.0f, 2.0f, 0);
    AvatarConfig__RegisterFloatSetting(F(GP(char), s, 0) + 0x22c, s + 0x140, lbl_803606F0, 0.5f, 0.0f, 5.0f, 1);
    AvatarConfig__RegisterFloatSetting(F(GP(char), s, 0) + 0x22c, s + 0x144, lbl_80360708, 0.75f, 0.10000000149011612f, 5.0f, 1);
}
