// ppcdiff: vfill=3 vstk=0
// ppcdiff_c: vsret=3
// ppcdiff-run: --sane PPC_POKE=a2+0x98=0
// ppcdiff-run: --sane PPC_POKE=a2+0x98=0x92000000
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=a2+0x98=0
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Solid { VS8(a) virtual Vec3f VelocityAt(Vec3f* p); };   // slot 8
struct Body { char p0[0x34]; Vec3f pos; Mtx33 rot; Vec3f vel; Vec3f spin; char p7c[0x1c]; GP(Solid) solid; };
static inline float Det2(float a, float b, float c, float d) { return a * b - c * d; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b)
{
    float x = Det2(a.y, b.z, b.y, a.z);
    float y = Det2(b.x, a.z, a.x, b.z);
    float z = Det2(a.x, b.y, b.x, a.y);
    r.x = x;
    r.z = z;
    r.y = y;
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { Vec3f r; SetCross(r, a, b); return r; }
// Velocity of the body (b) at the world point p: from its physics object (+0x98) when it has one, else its linear
// velocity (+0x64) plus (position - p) x (angular velocity +0x70 turned into world space by +0x40).
extern "C" void fn_8013C474(void* unused, Body* b, Vec3f* p, Vec3f* out)
{
    if (b->solid) *out = b->solid->VelocityAt(p);
    else {
        const Vec3f& c = b->pos;
        float dx = c.x - p->x, dy = c.y - p->y, dz = c.z - p->z;
        const Vec3f& s = b->spin;
        const F32* m = b->rot.m;
        float wx = s.x * m[0] + s.y * m[3] + s.z * m[6];
        float wy = s.x * m[1] + s.y * m[4] + s.z * m[7];
        float wz = s.x * m[2] + s.y * m[5] + s.z * m[8];
        *out = b->vel + Cross(Vec3f(dx, dy, dz), Vec3f(wx, wy, wz));
    }
}
