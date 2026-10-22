#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct P8 { S32 a, b; };
struct V { char pad[4]; virtual void F(Vec3f*, Vec3f*); };
extern "C" F32 lbl_803640D4[]; extern "C" F32 lbl_803640D8[]; extern "C" P8 lbl_803640CC;
extern "C" void fn_8011E8BC(char*); extern "C" void fn_8015632C(char*); extern "C" void fn_80156FA4(char*); extern "C" void fn_8017B578(char*);
extern "C" void fn_801517D4(char* p) { float k = lbl_803640D4[0]; Vec3f a(k, k, k); char* s = p + 0x6f0; PORT_F(P8, s, 0xc) = lbl_803640CC; PORT_F(GP(char), s, 8) = p; PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x3ec) = s; Vec3f b(lbl_803640D8[0], k, k); Vec3f c = a; PORT_F(GP(V), PORT_F(GP(char), p, 0), 0x3ec)->F(&b, &c); PORT_F(S32, p, 0x6e0) = 0; ((Vec3f*)(p + 0x6e4))->Set(k, k, k); fn_8011E8BC(p + 0x10); fn_8015632C(p + 0x354); fn_80156FA4(p + 0x1bc); fn_8017B578(p + 0x4c4); }
