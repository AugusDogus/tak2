#include "port/types.h"
#include "math/vec.h"
static inline void Flip(Vec3f& v) { v = Vec3f(-v.x, -v.y, -v.z); }
struct Hit { S32 w[4]; };
struct Box { S32 type; S32 id; };
struct Watcher { S32 f0; S32 hit; Box box; };
struct Contact { char p0[0x14]; S32 kind; S32 p18; S32 id; };
extern "C" void fn_8022B108(Contact*, Hit*, Vec3f*); // out a2=4 a3=3
extern "C" void fn_8013D8B4(Box*, Hit*);
extern "C" int fn_8013D700(Watcher* p, Contact* q) {
    if (q->kind == 3) {
        PORT_TEMP0(Hit, b);
        PORT_TEMP0(Vec3f, n);
        fn_8022B108(q, &b, &n);
        Box* s = &p->box;
        if (q->id == s->id) Flip(n);
        if (n.y > 0.819152f) { fn_8013D8B4(s, &b); p->hit = 1; return 1; }
    }
    p->hit = 0;
    return 0;
}
