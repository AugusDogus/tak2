#include "port/types.h"
extern "C" F32 lbl_8035F21C[];
extern "C" char SpectatorCamera__vtable[];
struct V3 { F32 x, y, z; };
extern "C" char* SpectatorCamera__ctor(char* p) { PORT_F(GP(char), p, 0xc) = SpectatorCamera__vtable; PORT_F(S32, p, 8) = 0; PORT_F(S32, p, 0) = 0; PORT_F(S32, p, 4) = 0; float k = lbl_8035F21C[0]; V3* v = (V3*)(p + 0x10); v->x = k; v->y = k; v->z = k; PORT_F(S32, p, 0x1c) = 0; PORT_F(S32, p, 8) = 6; return p; }
