#include "port/types.h"
#include "math/vec.h"
struct Ob { char p0[0x34]; char h34[0xc]; Mtx33 rot; char p64[0x2abc - 0x64]; Vec3f dir; char p2ac8[12]; S32 on; char p2ad8[0x2c00-0x2ad8]; S32 flip; };
extern "C" int Sfx_Play3DAtPos(const char*, char*, int);
extern "C" char lbl_8035D98C[];
static inline Vec3f Fwd(const Mtx33& r) { return Vec3f(r.m[6], r.m[7], r.m[8]); }
extern "C" void fn_800E68FC(Ob* p) {
  p->dir = Fwd(p->rot);
  if (p->flip) p->dir *= -1.0f;
  p->on = 1;
  Sfx_Play3DAtPos(lbl_8035D98C, p->h34, 0);
}
