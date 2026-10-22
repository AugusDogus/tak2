#include "port/types.h"
#include "math/vec.h"
extern "C" F32 lbl_8035F2AC[];
extern "C" F32 lbl_8035F2B0[];
extern "C" void fn_80103520(char* p, Vec3f* v) { char* g = PORT_F(GP(char), PORT_F(GP(char), p, 0x10), 0x5bc4); PORT_F(Vec3f, p, 0x3c) = *v; if (!(PORT_F(F32, g, 0x88) >= lbl_8035F2AC[0])) PORT_F(Vec3f, p, 0x20) = PORT_F(Vec3f, p, 0x3c); else { Vec3f d = PORT_F(Vec3f, p, 0x3c) - PORT_F(Vec3f, p, 0x20); PORT_F(Vec3f, p, 0xa4) = d * (lbl_8035F2B0[0] / PORT_F(F32, g, 0x88)); } }
