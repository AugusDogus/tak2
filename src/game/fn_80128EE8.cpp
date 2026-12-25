#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct V { char pad[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS1(g) virtual void F(char*); };
extern "C" F32 lbl_80406F8C;
extern "C" int CAvatar_StartAnimation(char*, int, int, int, int, int);
extern "C" void MathUtil__OffsetPointXZByAngle(float, float, Vec3f*, char*);
extern "C" void fn_80128EE8(char* p) { PORT_F(S32, p, 0xc) = 0; PORT_F(U32, p, 0x10) &= ~1; CAvatar_StartAnimation(PORT_F(GP(char), p, 0), 0xa01, 0, 0, 0, 1); Vec3f v(0.0f, 0.0f, 0.0f); char* g = PORT_F(GP(char), p, 0); MathUtil__OffsetPointXZByAngle(PORT_F(F32, g, 0x36c) * lbl_80406F8C + 180.0f, 1.25f, &v, g + 0x64); if (PORT_F(GP(V), p, 0x1c)) { PORT_F(GP(V), p, 0x1c)->F(PORT_F(GP(char), p, 0)); PORT_F(S32, p, 0x1c) = 0; } }
