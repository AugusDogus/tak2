#include "port/types.h"
extern "C" char lbl_8035C058[];
extern "C" F32 lbl_80362F9C[];
extern "C" F32 lbl_80362FA0[];
extern "C" int Skeleton__FindBoneByName(char*, S32*, char*);
extern "C" void fn_802AD470(int, float);
extern "C" void SheepWearShrinkDave(char* p) { S32 h; Skeleton__FindBoneByName(PORT_F(GP(char), PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80), 0xc), &h, lbl_8035C058); if (!(PORT_F(U32, p, 0x134) & 8)) { fn_802AD470(h, lbl_80362F9C[0]); PORT_F(U32, p, 0x134) |= 8; } else { fn_802AD470(h, lbl_80362FA0[0]); PORT_F(U32, p, 0x134) &= ~8; } }
