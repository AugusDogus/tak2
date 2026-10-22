#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct V { char pad[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS1(g) virtual void F(char*); };
extern "C" F32 lbl_80360B80[];
extern "C" F32 lbl_80360B84[];
extern "C" F32 lbl_80360B88[];
extern "C" F32 lbl_80406F8C;
extern "C" void fn_801187FC(char*, int, int, int, int, int);
extern "C" void fn_801B74A0(Vec3f*, char*, float, float);
extern "C" void fn_80128EE8(char* p) { PORT_F(U32, p, 0x10) &= ~1; PORT_F(S32, p, 0xc) = 0; fn_801187FC(PORT_F(GP(char), p, 0), 0xa01, 0, 0, 0, 1); float k = lbl_80360B80[0]; Vec3f v(k, k, k); char* g = PORT_F(GP(char), p, 0); fn_801B74A0(&v, g + 0x64, PORT_F(F32, g, 0x36c) * lbl_80406F8C + lbl_80360B84[0], lbl_80360B88[0]); if (PORT_F(GP(V), p, 0x1c)) { PORT_F(GP(V), p, 0x1c)->F(PORT_F(GP(char), p, 0)); PORT_F(S32, p, 0x1c) = 0; } }
