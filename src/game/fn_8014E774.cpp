#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct V { char pad[4]; VS6(a) virtual void F(); };
extern "C" char lbl_80363C2C[]; extern "C" char lbl_80363C6C[];
extern "C" F32 lbl_80363C78[]; extern "C" F32 lbl_80363C7C[];
extern "C" GP(char) lbl_804060DC;
extern "C" void fn_8010F520(char*, int);
extern "C" int fn_801505CC(char*, Vec3f*);
extern "C" void fn_8028D774(char*, Vec3f*, int, int, int, int, float, float, float, float, int, int, int, int);
extern "C" void fn_801C0BFC(char*, Vec3f*, int);
extern "C" void fn_802FC390(char*, int, int, Vec3f*, char*);
extern "C" void fn_8014E774(char* p) { PORT_F(GP(V), p, 0xb0)->F(); PORT_F(S32, p, 0x57c) = 0; fn_8010F520(PORT_F(GP(char), p, 0), 0); Vec3f h; int r = fn_801505CC(p, &h); if (r != -1) { fn_8028D774(lbl_80363C2C, &h, 0, 0, 0, 0, lbl_80363C78[0], lbl_80363C7C[0], lbl_80363C7C[0], lbl_80363C7C[0], 0, -1, 0, 0); fn_801C0BFC(lbl_80363C6C, &h, 0); if (r != -2) fn_802FC390(lbl_804060DC, 1, r, &h, PORT_F(GP(char), p, 0) + 0x64); else fn_802FC390(lbl_804060DC, 1, -2, &h, PORT_F(GP(char), p, 0) + 0x64); } PORT_F(S32, p, 0x560) = 3; }
