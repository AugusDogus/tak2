#include "port/types.h"
struct V3 {
    F32 x, y, z;
    V3() {}
    V3(float a, float b, float c) : x(a), y(b), z(c) {}
};
struct O {
    char pad[0x138]; F32 f138; V3 neg; V3 v148; F32 len; char pad2[0x27c - 0x158]; V3 mid; char pad3[0x428 - 0x288]; V3 a; V3 b;
};
extern "C" {
extern const F32 lbl_8037D2E4[];
float fn_8018CF54(float);
}
extern "C" void fn_8020041C(O* o)
{
    V3 s(o->a.x + o->b.x, o->a.y + o->b.y, o->a.z + o->b.z);
    float h = lbl_8037D2E4[0];
    V3 m(s.x * h, s.y * h, s.z * h);
    o->mid = m;
    o->v148.x = h;
    o->v148.z = h;
    o->v148.y = h;
    V3 d(o->b.x - o->mid.x, o->b.y - o->mid.y, o->b.z - o->mid.z);
    V3 n(o->v148.x + d.x, o->v148.y + d.y, o->v148.z + d.z);
    o->v148 = n;
    V3 c = n;
    V3 g(-o->v148.x, -o->v148.y, -o->v148.z);
    o->neg = g;
    V3 q(o->v148.x * o->v148.x, o->v148.y * o->v148.y, o->v148.z * o->v148.z);
    o->len = fn_8018CF54(q.x + q.y + q.z);
}
