#include "port/types.h"
extern "C" char lbl_8035BE4C[];
extern "C" char lbl_8035BE54[];
extern "C" F32 lbl_8035BE64[];
extern "C" F32 lbl_8035BE68[];
struct B1 { U8 v; };
extern "C" void fn_800B5F04(char*);
extern "C" int CActor_GetBoneMatrix(char*, char*, U8*);
extern "C" char* fn_8023B9D0(char*, int);
extern "C" int fn_80286054(char*, char*, char*, float, float);
extern "C" void fn_800B5E50(char* p) { PORT_TEMP0(B1, fw); fw.v = 0; if (PORT_F(S32, p, 0x8e4)) fn_800B5F04(p); if (PORT_F(S32, p, 0x824) == 1) { if (!CActor_GetBoneMatrix(p, lbl_8035BE4C, &fw.v)) fw.v = 0; } if (fw.v && PORT_F(S32, p, 0x824) == 1) PORT_F(S32, p, 0x8e4) = fn_80286054(lbl_8035BE54, p, fn_8023B9D0(p, fw.v), lbl_8035BE64[0], lbl_8035BE68[0]); }
