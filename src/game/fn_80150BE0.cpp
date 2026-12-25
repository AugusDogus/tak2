#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_80363CDC[];
extern char lbl_80363CEC[];
extern char lbl_80363CFC[];
extern char lbl_80363D10[];
extern char lbl_80363D20[];
extern char lbl_80363D34[];
extern char lbl_80363D4C[];
extern char lbl_80363D60[];
extern char lbl_80363D74[];
extern char lbl_80363D90[];
extern char lbl_80363DA8[];
extern char lbl_80363DBC[];
extern char lbl_80363DD0[];
extern char lbl_80363DE8[];
extern char lbl_80363DFC[];
extern char lbl_80363E14[];
extern char lbl_80363E30[];
extern char lbl_80363E48[];
extern char lbl_80363E60[];
extern char lbl_80363E80[];
extern char lbl_80363E9C[];
extern char lbl_80363EAC[];
extern char lbl_80363EC0[];
extern char lbl_80363ED0[];
extern char lbl_80363EE4[];
extern char lbl_80363EF8[];
extern char lbl_80363F10[];
extern char lbl_80363F24[];
extern char lbl_80363F3C[];
extern char lbl_80363F50[];
extern char lbl_80363F64[];
extern char lbl_80363F7C[];
extern char lbl_80363F90[];
extern char lbl_80363FA8[];
extern char lbl_80363FC4[];
extern char lbl_80363FDC[];
extern char lbl_80363FF4[];
extern char lbl_80364014[];
extern char lbl_80364030[];
void AvatarConfig__RegisterFloatSetting(char*, F32*, const char*, float, float, float, int);
}

// Register the tuning variables of the physics table with the editor `a`: one entry per field
// (name, range lo/hi/step, flag) and a table header (+0 = first entry, +4 = end of the table).
extern "C" int fn_80150BE0(char* p, char* a) {
    AvatarConfig__RegisterFloatSetting(a, (F32*)(p + 0x8), lbl_80363CDC, 0.7f, -2.0f, 2.0f, 0);
    AvatarConfig__RegisterFloatSetting(a, (F32*)(p + 0xc), lbl_80363CEC, 0.6f, -2.0f, 2.0f, 0);
    AvatarConfig__RegisterFloatSetting(a, (F32*)(p + 0x10), lbl_80363CFC, 0.5f, -2.0f, 2.0f, 1);
    AvatarConfig__RegisterFloatSetting(a, (F32*)(p + 0x14), lbl_80363D10, 0.7f, 0.0f, 2.0f, 1);
    AvatarConfig__RegisterFloatSetting(a, (F32*)(p + 0x18), lbl_80363D20, 1.0f, 0.0f, 5.0f, 1);
    AvatarConfig__RegisterFloatSetting(a, (F32*)(p + 0x1c), lbl_80363D34, 3.0f, 0.0f, 20.0f, 1);
    AvatarConfig__RegisterFloatSetting(a, (F32*)(p + 0x20), lbl_80363D4C, 0.7f, 0.0f, 3.0f, 1);
    AvatarConfig__RegisterFloatSetting(a, (F32*)(p + 0x24), lbl_80363D60, 0.5f, 0.0f, 3.0f, 1);
    AvatarConfig__RegisterFloatSetting(a, (F32*)(p + 0x28), lbl_80363D74, 4.0f, 0.0f, 10.0f, 1);
    AvatarConfig__RegisterFloatSetting(a, (F32*)(p + 0x2c), lbl_80363D90, 0.2f, 0.0f, 1.0f, 0);
    AvatarConfig__RegisterFloatSetting(a, (F32*)(p + 0x30), lbl_80363DA8, 0.7f, 0.0f, 2.0f, 0);
    AvatarConfig__RegisterFloatSetting(a, (F32*)(p + 0x34), lbl_80363DBC, 0.6f, 0.0f, 2.0f, 0);
    AvatarConfig__RegisterFloatSetting(a, (F32*)(p + 0x38), lbl_80363DD0, 0.5f, 0.0f, 2.0f, 1);
    AvatarConfig__RegisterFloatSetting(a, (F32*)(p + 0x3c), lbl_80363DE8, 0.7f, 0.0f, 2.0f, 1);
    AvatarConfig__RegisterFloatSetting(a, (F32*)(p + 0x40), lbl_80363DFC, 1.0f, 0.0f, 5.0f, 1);
    AvatarConfig__RegisterFloatSetting(a, (F32*)(p + 0x44), lbl_80363E14, 3.0f, 0.0f, 20.0f, 1);
    AvatarConfig__RegisterFloatSetting(a, (F32*)(p + 0x48), lbl_80363E30, 0.7f, 0.0f, 3.0f, 1);
    AvatarConfig__RegisterFloatSetting(a, (F32*)(p + 0x4c), lbl_80363E48, 0.5f, 0.0f, 3.0f, 1);
    AvatarConfig__RegisterFloatSetting(a, (F32*)(p + 0x50), lbl_80363E60, 4.0f, 0.0f, 10.0f, 1);
    AvatarConfig__RegisterFloatSetting(a, (F32*)(p + 0x54), lbl_80363E80, 0.2f, 0.0f, 1.0f, 0);
    AvatarConfig__RegisterFloatSetting(a, (F32*)(p + 0x80), lbl_80363E9C, 3.5f, 0.0f, 10.0f, 0);
    AvatarConfig__RegisterFloatSetting(a, (F32*)(p + 0x84), lbl_80363EAC, 1.0f, 0.0f, 10.0f, 0);
    AvatarConfig__RegisterFloatSetting(a, (F32*)(p + 0x88), lbl_80363EC0, 0.7f, 0.0f, 1.57f, 0);
    AvatarConfig__RegisterFloatSetting(a, (F32*)(p + 0x8c), lbl_80363ED0, 10.0f, 0.0f, 30.0f, 1);
    AvatarConfig__RegisterFloatSetting(a, (F32*)(p + 0x90), lbl_80363EE4, 2.5f, 0.0f, 10.0f, 0);
    AvatarConfig__RegisterFloatSetting(a, (F32*)(p + 0x94), lbl_80363EF8, 1.9f, 0.0f, 10.0f, 0);
    AvatarConfig__RegisterFloatSetting(a, (F32*)(p + 0x98), lbl_80363F10, 1.57f, 0.0f, 1.57f, 0);
    AvatarConfig__RegisterFloatSetting(a, (F32*)(p + 0x9c), lbl_80363F24, 1000.0f, 0.0f, 3000.0f, 1);
    AvatarConfig__RegisterFloatSetting(a, (F32*)(p + 0x58), lbl_80363F3C, 0.7f, -2.0f, 2.0f, 0);
    AvatarConfig__RegisterFloatSetting(a, (F32*)(p + 0x5c), lbl_80363F50, 0.6f, -2.0f, 2.0f, 0);
    AvatarConfig__RegisterFloatSetting(a, (F32*)(p + 0x60), lbl_80363F64, 0.5f, -2.0f, 2.0f, 1);
    AvatarConfig__RegisterFloatSetting(a, (F32*)(p + 0x64), lbl_80363F7C, 0.7f, -2.0f, 2.0f, 1);
    AvatarConfig__RegisterFloatSetting(a, (F32*)(p + 0x68), lbl_80363F90, 1.0f, -5.0f, 5.0f, 1);
    AvatarConfig__RegisterFloatSetting(a, (F32*)(p + 0x6c), lbl_80363FA8, 3.0f, 0.0f, 20.0f, 1);
    AvatarConfig__RegisterFloatSetting(a, (F32*)(p + 0x70), lbl_80363FC4, 0.7f, 0.0f, 3.0f, 1);
    AvatarConfig__RegisterFloatSetting(a, (F32*)(p + 0x74), lbl_80363FDC, 0.5f, 0.0f, 3.0f, 1);
    AvatarConfig__RegisterFloatSetting(a, (F32*)(p + 0x78), lbl_80363FF4, 4.0f, 0.0f, 10.0f, 1);
    AvatarConfig__RegisterFloatSetting(a, (F32*)(p + 0x7c), lbl_80364014, 0.2f, 0.0f, 1.0f, 0);
    AvatarConfig__RegisterFloatSetting(a, (F32*)(p + 0xa0), lbl_80364030, 6.0f, 0.0f, 20.0f, 0);
    F(char*, p, 0) = p + 8;
    F(char*, p, 4) = p + 0x80;
}
