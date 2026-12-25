#include "port/types.h"
#include "math/vec.h"
extern "C" S32 lbl_80407084;
extern "C" S32 lbl_80407090;
extern "C" int fn_80114794(char*, int, S32*, int, S32*);
extern "C" int Contact__GetPlane(S32, F32*, Vec3f*);
extern "C" void fn_802C2FD8(S32, F32*, Vec3f*, U8*, U8*);
extern "C" void fn_802C217C(S32, F32*, Vec3f*, F32*, F32*);
extern "C" int fn_80167438(char*, int, F32*, Vec3f*, float);
extern "C" int fn_8016A7B4(char* p, int a, S32 x, int y) { S32 h = x; S32 o; if (!fn_80114794(PORT_F(GP(char), p, 0), a, &h, y, &o) || y) return lbl_80407084; F32 q[4]; Vec3f n; U8 b0, b1; F32 u, w; if (!Contact__GetPlane(h, q, &n)) return lbl_80407090; fn_802C2FD8(h, q, &n, &b0, &b1); fn_802C217C(h, q, &n, &u, &w); return fn_80167438(PORT_F(GP(char), p, 0xf0), b1, q, &n, u + w); }
