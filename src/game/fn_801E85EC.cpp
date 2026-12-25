#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
struct Sub { char pad[0xde]; U8 b; };
struct P { GP(Sub) s; };
struct Base { char pad[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) VS4(h) virtual void S60(Mtx33*); };
struct O : Base { char pad2[0x574 - 0x34]; GP(P) p; char pad3[0x5bc - 0x578]; Vec3f v; };
extern "C" Vec3f fn_8023BF5C(O*, int);
// Position of the attachment bone plus the offset at +0x5bc turned by the object's matrix.
extern "C" void fn_801E85EC(O* o, Vec3f* out)
{
    Vec3f pos = fn_8023BF5C(o, o->p->s->b);
    Mtx33 m;
    o->S60(&m);
    pos = pos + o->v * m;
    *out = pos;
}
