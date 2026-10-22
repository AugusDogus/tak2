#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct V { char pad[4]; VS1(a) virtual void F(S32*); };
extern "C" F32 lbl_80363BC8[]; extern "C" F32 lbl_80363BCC[];
extern "C" GP(GP(char)) lbl_804060DC;
extern "C" void fn_801550F8(char*, float);
extern "C" void fn_802FC390(GP(GP(char)), int, int, char*, Vec3f*);
extern "C" void fn_8014C078(char*);
extern "C" void fn_8014BF64(char* p) { fn_801550F8(p + 0xf4, lbl_80363BC8[0]); if (PORT_F(F32, p, 0x108) > lbl_80363BCC[0]) return; S32 b[3]; PORT_F(GP(V), PORT_F(GP(char), p, 0), 0x3d4)->F(b); if (b[0] != -1) { Vec3f v = *(Vec3f*)(PORT_F(GP(char), p, 0) + 0x64); char* l = *lbl_804060DC; int n = PORT_F(S32, l, 4); int j = b[0]; while (j < 0) j += n; GP(char)* d = PORT_F(GP(GP(char)), l, 0); while (j >= n) j -= n; if (PORT_F(S32, PORT_F(GP(char), d[j], 0x10), 4) <= 9) fn_802FC390(lbl_804060DC, 0, b[0], PORT_F(GP(char), p, 0) + 0x34, &v); } fn_8014C078(p); }
