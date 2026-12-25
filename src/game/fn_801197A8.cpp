#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
int CActor_GetBoneMatrix(void*, const char*, unsigned char*);   // out a3=1   bone index by name
extern const char lbl_80354E38[];   // "thwark"
extern const char lbl_8035F6D0[];   // "snowboard"
extern const char lbl_8035F6DC[];   // "barrel"
extern const char lbl_8035F6B4[];   // "kayak"
extern const char lbl_80354E68[];   // "dreamshaker"
extern const char lbl_8034F32C[];   // "bolas"
extern const char lbl_8035F6E4[];   // "claws"
extern const char lbl_8035F6EC[];   // "bigf!2"
extern const char lbl_8035C058[];   // "spine1"
extern const char lbl_8034B96C[];   // "head"
extern const char lbl_80350034[];   // "handright"
extern const char lbl_8035F6F4[];   // "footLeft"
extern const char lbl_8035F700[];   // "footRight"
}
// Looks up the player's attachment bones by name into the byte table at +0x6324 (thwark looked up twice).
extern "C" void fn_801197A8(char* p)
{
    U8* bones = (U8*)(p + 0x6324);
    CActor_GetBoneMatrix(p, lbl_80354E38, bones);
    CActor_GetBoneMatrix(p, lbl_8035F6D0, (unsigned char*)(p + 0x6327));
    CActor_GetBoneMatrix(p, lbl_8035F6DC, (unsigned char*)(p + 0x6328));
    CActor_GetBoneMatrix(p, lbl_8035F6B4, (unsigned char*)(p + 0x6329));
    CActor_GetBoneMatrix(p, lbl_80354E68, (unsigned char*)(p + 0x632a));
    CActor_GetBoneMatrix(p, lbl_80354E38, bones);
    CActor_GetBoneMatrix(p, lbl_8034F32C, (unsigned char*)(p + 0x6325));
    CActor_GetBoneMatrix(p, lbl_8035F6E4, (unsigned char*)(p + 0x6326));
    CActor_GetBoneMatrix(p, lbl_8035F6EC, (unsigned char*)(p + 0x632c));
    CActor_GetBoneMatrix(p, lbl_8035C058, (unsigned char*)(p + 0x632b));
    CActor_GetBoneMatrix(p, lbl_8034B96C, (unsigned char*)(p + 0x632d));
    CActor_GetBoneMatrix(p, lbl_80350034, (unsigned char*)(p + 0x632e));
    CActor_GetBoneMatrix(p, lbl_8035F6F4, (unsigned char*)(p + 0x632f));
    CActor_GetBoneMatrix(p, lbl_8035F700, (unsigned char*)(p + 0x6330));
}
