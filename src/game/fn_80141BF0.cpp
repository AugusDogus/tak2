#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct V { char pad[0x30]; VS8(a) VS8(b) VS1(c) virtual void F17(); VS2(d) virtual void F20(); };
extern "C" F32 lbl_80362F6C[];
extern "C" void fn_80136478(char*);
extern "C" void fn_801E2328(char*, Vec3f*);
extern "C" void fn_80141BF0(char* p) { fn_80136478(PORT_F(GP(char), p, 0xf0)); if (PORT_F(S32, PORT_F(GP(char), p, 0xf0), 0x2824)) return; if ((PORT_F(U32, p, 0x134) & 5) != 5) return; char* g = PORT_F(GP(char), p, 0); Vec3f v = *(Vec3f*)(g + 0x34); Vec3f* q = &v; q->y = q->y + lbl_80362F6C[0]; fn_801E2328(PORT_F(GP(char), g, 0x6364), &v); PORT_F(GP(V), PORT_F(GP(char), p, 0), 0x6364)->F20(); PORT_F(GP(V), PORT_F(GP(char), p, 0), 0x6364)->F17(); }
