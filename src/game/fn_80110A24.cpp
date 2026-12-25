#include "port/types.h"
#include "math/vec.h"
static inline float Y(const Vec3f& v) { return v.y; }
// local bounding box, moved to a world position by At
struct Box {
    Vec3f lo, hi;
    void At(const Vec3f& p, Vec3f& a, Vec3f& b) const { a = p + lo; b = p + hi; }
};
struct Rider {
    char p0[0x13c];
    Box box;                             // +0x13c
    char p154[0x334 - 0x154];
    Vec3f pos;                           // +0x334
    void Bounds(Vec3f& a, Vec3f& b) const { const Box& c = box; c.At(pos, a, b); }
};
// Height of the point +0x334 above the bottom of the bounding box placed there.
extern "C" float fn_80110A24(Rider* p)
{
    Vec3f a, b;
    p->Bounds(a, b);
    return Y(p->pos) - Y(a);
}
