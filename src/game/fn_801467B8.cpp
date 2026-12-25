#include "port/types.h"
extern "C" char lbl_8034BA74[];
extern "C" F32 lbl_80363278[];
extern "C" int Skeleton__FindBoneByName(char*, GP(char)*, char*);
extern "C" void fn_802AD470(char*, float);
extern "C" void BoneChainSet__DeactivateAll(char*);
extern "C" int fn_80146D00(char*, int);
extern "C" void fn_8010F520(char*, int);
extern "C" void fn_801467B8(char* p) { char* m = p + 8; if (!PORT_F(S32, m, 0xf8)) PORT_F(S32, m, 0xf4) = 0; if (PORT_F(S32, m, 0xf4) == 0x15 && PORT_F(S32, p, 0x280)) { GP(char) h; Skeleton__FindBoneByName(PORT_F(GP(char), PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80), 0xc), &h, lbl_8034BA74); fn_802AD470(h, lbl_80363278[0]); if (PORT_F(GP(char), PORT_F(GP(char), p, 0), 0xa0)) BoneChainSet__DeactivateAll(PORT_F(GP(char), PORT_F(GP(char), p, 0), 0xa0)); } fn_80146D00(p + 8, 0xe); fn_8010F520(PORT_F(GP(char), p, 0), 0); PORT_F(S32, PORT_F(GP(char), p, 0), 0x28) = 0; PORT_F(S32, p, 0x27c) = 0; PORT_F(S32, p, 0x280) = -1; }
