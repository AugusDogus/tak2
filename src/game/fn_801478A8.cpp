#include "port/types.h"
extern "C" char lbl_8034BA74[];
extern "C" F32 lbl_803633F4[];
extern "C" S32 kLayerAll;
extern "C" void fn_80149C24(char*);
extern "C" int Skeleton__FindBoneByName(char*, S32*, char*);
extern "C" void fn_802AD470(int, float);
extern "C" void BoneChainSet__DeactivateAll(char*);
extern "C" void fn_801478A8(char* p) { switch (PORT_F(S32, p, 0xf4)) { case 13: fn_80149C24(p); break; case 21: { S32 h; Skeleton__FindBoneByName(PORT_F(GP(char), PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x80), 0xc), &h, lbl_8034BA74); fn_802AD470(h, lbl_803633F4[0]); char* q = PORT_F(GP(char), PORT_F(GP(char), p, 0), 0xa0); if (q) BoneChainSet__DeactivateAll(q); } break; } PORT_F(S32, PORT_F(GP(char), p, 0), 0x14) = kLayerAll; }
