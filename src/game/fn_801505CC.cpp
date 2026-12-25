#include "port/types.h"
#include "math/vec.h"
struct Hit { Vec3f pos; Vec3f normal; S32 surface; S32 pad; };
struct Seg { Vec3f a, b; Seg(const Vec3f& p, const Vec3f& q) : a(p), b(q) {} };
struct Body { char p0[0x34]; Vec3f pos; };
struct Actor { GP(Body) body; };
extern "C" GP(char) lbl_80405948;
extern "C" GP(char) lbl_804060DC;
extern "C" int fn_802DD678(char*, const Seg*, Hit*, int);
extern "C" int fn_802FC184(char*, const Seg*, Hit*, int);
extern "C" int fn_801505CC(Actor* o, Vec3f* out) {
  Vec3f a = o->body->pos;
  Vec3f b = a;
  Vec3f& r = a;
  r.y += 10.0f;
  b.y -= 10.0f;
  Seg s(b, a);
  Hit h;
  int hit = fn_802DD678(lbl_80405948, &s, &h, 0);
  int res = -2;
  if (!hit) res = fn_802FC184(lbl_804060DC, &s, &h, 0);
  *out = h.pos;
  return res;
}
