#include "port/types.h"
#include "math/vec.h"
struct View { char pad[8]; F32 w, h; };
struct Surface { char pad[8]; GP(Vec3f) normal; char padc[0xc4 - 0xc]; Vec3f eye; };
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline Vec3f Reflect(const Vec3f& n, const Vec3f& v) { return n * (2.0f * Dot(n, v)) - v; }
static inline float ToScreen(float v, float size) { return (v * 0.5f + 0.5f) * size * 2.0f - size; }
// Screen position of the reflection of the eye vector about the surface normal.
extern "C" void fn_80308198(char* self, Surface* a, char* x, View* b, F32* out)
{
    Vec3f e = Reflect(*a->normal, a->eye);
    const Vec3f& r = e;
    out[0] = ToScreen(r.x, b->w);
    out[1] = ToScreen(r.y, b->h);
}
