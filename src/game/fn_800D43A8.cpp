#include "port/types.h"
#include "math/vec.h"
extern "C" GP(char) gActorMgr;
extern "C" U32 kClass_Pickup[];
static inline char* Next(char* l, char* e) { if (e) return PORT_F(GP(char), e, 0x14); else return PORT_F(GP(char), l, 0x2c); }
extern "C" int fn_800D43A8(char* p, float r) { int n = 0; char* l = gActorMgr; for (char* e = PORT_F(GP(char), l, 0x2c); e; e = Next(gActorMgr, e)) { char* o = PORT_F(GP(char), e, 0);  int t3 = ((*(U32*)(o + 0)) & kClass_Pickup[1]) == kClass_Pickup[0]; if (t3 && PORT_F(S32, o, 0x1fc) == 0x67) { int t2 = 0x34; Vec3f* t4 = (Vec3f*)(p + 0x34); Vec3f d = *t4 - *(Vec3f*)(o + 0x34); Vec3f* pd = &d; if (!(d.x * d.x + pd->z * pd->z >= r * r)) n++; } } return n; }
