#include "port/types.h"
#include "math/vec.h"
extern "C" F32 lbl_8035F2A4[];
extern "C" F32 lbl_8035F2A8[];
extern "C" void fn_80103444(char* p, Vec3f* v) { char* g = PORT_F(GP(char), PORT_F(GP(char), p, 0x10), 0x5bc4); PORT_F(Vec3f, p, 0x48) = *v; if (!(PORT_F(F32, g, 0x88) >= lbl_8035F2A4[0])) PORT_F(Vec3f, p, 0x2c) = PORT_F(Vec3f, p, 0x48); else { Vec3f d = PORT_F(Vec3f, p, 0x48) - PORT_F(Vec3f, p, 0x2c); PORT_F(Vec3f, p, 0x98) = d * (lbl_8035F2A8[0] / PORT_F(F32, g, 0x88)); } }
