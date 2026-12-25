#include "port/types.h"
#include "math/vec.h"
extern "C" const F32 lbl_80406F68;
extern "C" float fn_8018C24C(float, float);
struct O { char pad[0x34]; Vec3f pos; char pad40[0x32c]; F32 yaw; };
struct C { GP(O) o; char pad[0x158]; Vec3f goal; F32 dist, yaw; };
static inline float Atan2(float y, float x) { if (x == 0.0f) { if (y == 0.0f) return 0.0f; if (!(y <= 0.0f)) return lbl_80406F68 * 0.5f; return -lbl_80406F68 * 0.5f; } return fn_8018C24C(y, x); }
extern "C" void fn_8010AA88(C* p, Vec3f* v, float f) { p->goal = *v; p->dist = f; float dx = v->x - p->o->pos.x, dz = v->z - p->o->pos.z; if (!(dx * dx + dz * dz <= 1.0f)) p->yaw = Atan2(dx, dz); else p->yaw = p->o->yaw; }
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92600000 PPC_POKE=0x92500000=0x92700000,0x92700034=0,0x9270003c=0,0x92600000=0x41200000,0x92600008=0x41200000
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92600000 PPC_POKE=0x92500000=0x92700000,0x92700034=0,0x9270003c=0,0x92600000=0x41200000,0x92600008=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92600000 PPC_POKE=0x92500000=0x92700000,0x92700034=0,0x9270003c=0,0x92600000=0xc1200000,0x92600008=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92600000 PPC_POKE=0x92500000=0x92700000,0x92700034=0,0x9270003c=0,0x92600000=0,0x92600008=0x41200000
