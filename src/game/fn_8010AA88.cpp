#include "port/types.h"
#include "math/vec.h"
extern "C" const F32 lbl_80406F68;
extern "C" float atan2f(float, float);
struct O { char pad[0x34]; Vec3f pos; char pad40[0x32c]; F32 yaw; };
struct C { GP(O) o; char pad[0x158]; Vec3f goal; F32 dist, yaw; };
static inline float Atan2(float y, float x) { if (x == 0.0f) { if (y == 0.0f) return 0.0f; if (!(y <= 0.0f)) return lbl_80406F68 * 0.5f; return -lbl_80406F68 * 0.5f; } return atan2f(y, x); }
extern "C" int fn_8010AA88(C* p, Vec3f* v, float f) { p->goal = *v; p->dist = f; float dx = v->x - p->o->pos.x, dz = v->z - p->o->pos.z; if (!(dx * dx + dz * dz <= 1.0f)) p->yaw = Atan2(dx, dz); else p->yaw = p->o->yaw; }
