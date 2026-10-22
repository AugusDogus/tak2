#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct I3 { S32 a, b, c; };
extern "C" float fn_8018CF54(float);
// Ballistic arc from *p0 to *p1 with initial vertical speed v->y under acceleration g; fills s.
extern "C" int fn_801B6580(char* s, Vec3f* p0, Vec3f* p1, Vec3f* v, int pick, float g) {
    float ng = -g;
    float y0 = p0->y;
    float disc = v->y * v->y - (ng + ng) * (p1->y - y0);
    if (!(disc >= 0.0f)) {
        F(int, s, 0) = 0;
        return 0;
    }
    float sq = fn_8018CF54(disc);
    float t = (v->y + sq) / ng;
    if (pick && p1->y > p0->y) t = (v->y - sq) / ng;
    v->x = (p1->x - p0->x) / t;
    v->z = (p1->z - p0->z) / t;
    F(I3, s, 0xc) = *(I3*)p0;
    F(I3, s, 0x30) = *(I3*)p1;
    F(I3, s, 0x18) = *(I3*)v;
    F(int, s, 4) = 0;
    F(float, s, 0x28) = 0.0f;
    F(float, s, 0x24) = g;
    F(float, s, 0x2c) = t;
    F(int, s, 8) = 1;
    F(int, s, 0) = 1;
    return 1;
}
