#include "port/types.h"
#include "math/vec.h"
extern "C" GP(char) lbl_803A3084[];
extern "C" S32 fn_80140F58(char*, int);
extern "C" void fn_8028D774(char*, Vec3f*, int, int, int, int, float, float, float, float, int, int, int, int);
extern "C" void fn_801395CC(char* s) { Vec3f v = *(Vec3f*)(PORT_F(GP(char), s, 0) + 0x34); Vec3f* q = &v; q->y = q->y + 0.25f; S32 k = fn_80140F58(s + 0x128, PORT_F(S32, s, 0x282c)); char* e = lbl_803A3084[k]; if (e) fn_8028D774(e, &v, 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, PORT_F(F32, PORT_F(GP(char), s, 0), 0xc8), 0, -1, 0, 0); }
