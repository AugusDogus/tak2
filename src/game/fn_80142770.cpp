#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern char lbl_80362FE8[], lbl_80362FF8[], lbl_8036300C[], lbl_80363020[], lbl_8036302C[], lbl_8036303C[], lbl_80363048[], lbl_8036305C[], lbl_80363070[], lbl_80363084[], lbl_803630A0[], lbl_803630B8[], lbl_803630D4[];   // tunable names
extern F32 lbl_80406F70;                 // pi / 2
void AvatarConfig__RegisterFloatSetting(char* tbl, char* slot, char* name, float a, float b, float c, int flag);     // scalar tunable: default, min, max
void TunableVec3(char* tbl, char* slot, char* name, int flag, float x, float y, float z, float x0, float y0, float z0, float x1, float y1, float z1);   // vector tunable
void fn_80145AB4(char*);
}
// Registers the tunables of the player's vehicle-driving component (s; *s = player, tunable table at player+0x22c):
// three vector values (seat and camera offsets, each with a min and max corner) and ten scalars in s+0x8..s+0x5c;
// then s+0xc8 is cleared and the sub-object s+0xe4 set up.
extern "C" void fn_80142770(char* s)
{
    TunableVec3(F(GP(char), s, 0) + 0x22c, s + 0x8, lbl_80362FE8, 0, 0.0f, 0.3499999940395355f, 0.30000001192092896f, -1.5f, 0.0f, -0.5f, 1.5f, 2.0f, 1.5f);
    AvatarConfig__RegisterFloatSetting(F(GP(char), s, 0) + 0x22c, s + 0x14, lbl_80362FF8, 0.5f, 0.0f, 2.0f, 0);
    AvatarConfig__RegisterFloatSetting(F(GP(char), s, 0) + 0x22c, s + 0x18, lbl_8036300C, 3.0f, 0.0f, 5.0f, 0);
    TunableVec3(F(GP(char), s, 0) + 0x22c, s + 0x1c, lbl_80363020, 0, 0.0f, 0.699999988079071f, 0.0f, -1.5f, 0.0f, -0.5f, 1.5f, 2.0f, 1.5f);
    AvatarConfig__RegisterFloatSetting(F(GP(char), s, 0) + 0x22c, s + 0x28, lbl_8036302C, 0.20000000298023224f, 0.0f, 1.0f, 0);
    TunableVec3(F(GP(char), s, 0) + 0x22c, s + 0x2c, lbl_8036303C, 0, 0.0f, 0.0f, 0.0f, -1.5f, 0.0f, -0.5f, 1.5f, 2.0f, 1.5f);
    AvatarConfig__RegisterFloatSetting(F(GP(char), s, 0) + 0x22c, s + 0x38, lbl_80363048, 3.0f, 0.0f, 5.0f, 0);
    AvatarConfig__RegisterFloatSetting(F(GP(char), s, 0) + 0x22c, s + 0x3c, lbl_8036305C, 1.0f, 0.0f, 5.0f, 0);
    AvatarConfig__RegisterFloatSetting(F(GP(char), s, 0) + 0x22c, s + 0x40, lbl_80363070, 2.5f, 0.0f, 5.0f, 0);
    AvatarConfig__RegisterFloatSetting(F(GP(char), s, 0) + 0x22c, s + 0x44, lbl_80363084, -0.20000000298023224f, -5.0f, 5.0f, 0);
    AvatarConfig__RegisterFloatSetting(F(GP(char), s, 0) + 0x22c, s + 0x48, lbl_803630A0, 1.0f, 0.0f, 5.0f, 0);
    AvatarConfig__RegisterFloatSetting(F(GP(char), s, 0) + 0x22c, s + 0x4c, lbl_803630B8, 2.5f, 0.0f, 5.0f, 0);
    AvatarConfig__RegisterFloatSetting(F(GP(char), s, 0) + 0x22c, s + 0x5c, lbl_803630D4, 0.20000000298023224f, 0.0f, lbl_80406F70, 0);
    F(S32, s, 0xc8) = 0;
    fn_80145AB4(s + 0xe4);
}
