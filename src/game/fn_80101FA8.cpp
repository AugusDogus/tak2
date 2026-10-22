#include "port/types.h"
extern "C" F32 lbl_8035F21C[];
extern "C" char lbl_8036E9B0[];
struct V3 { F32 x, y, z; };
extern "C" char* fn_80101FA8(char* p) { PORT_F(GP(char), p, 0xc) = lbl_8036E9B0; PORT_F(S32, p, 8) = 0; PORT_F(S32, p, 0) = 0; PORT_F(S32, p, 4) = 0; float k = lbl_8035F21C[0]; V3* v = (V3*)(p + 0x10); v->x = k; v->y = k; v->z = k; PORT_F(S32, p, 0x1c) = 0; PORT_F(S32, p, 8) = 6; return p; }
