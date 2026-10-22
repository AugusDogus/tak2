#include "port/types.h"
#include "math/vec.h"
extern "C" F32 lbl_8035F534[];
extern "C" F32 lbl_8035F538[];
extern "C" F32 lbl_8035F53C[];
extern "C" const F32 lbl_80406F68;
extern "C" float fn_8018C24C(float, float);
static inline float Atan2(float y, float x) { float z = lbl_8035F538[0]; if (x == z) { if (y == z) return z; if (y > z) return lbl_80406F68 * lbl_8035F53C[0]; return -lbl_80406F68 * lbl_8035F53C[0]; } return fn_8018C24C(y, x); }
extern "C" void fn_8010AA88(char* p, Vec3f* v, float f) { PORT_F(Vec3f, p, 0x15c) = *v; PORT_F(F32, p, 0x168) = f; char* g = PORT_F(GP(char), p, 0); float dz = v->z - PORT_F(F32, g, 0x3c); float dx = v->x - PORT_F(F32, g, 0x34); if (!(dx * dx + dz * dz <= lbl_8035F534[0])) PORT_F(F32, p, 0x16c) = Atan2(dx, dz); else PORT_F(F32, p, 0x16c) = PORT_F(F32, g, 0x36c); }
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92600000 PPC_POKE=0x92500000=0x92700000,0x92700034=0,0x9270003c=0,0x92600000=0x41200000,0x92600008=0x41200000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92600000 PPC_POKE=0x92500000=0x92700000,0x92700034=0,0x9270003c=0,0x92600000=0x41200000,0x92600008=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92600000 PPC_POKE=0x92500000=0x92700000,0x92700034=0,0x9270003c=0,0x92600000=0xc1200000,0x92600008=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92600000 PPC_POKE=0x92500000=0x92700000,0x92700034=0,0x9270003c=0,0x92600000=0,0x92600008=0x41200000
