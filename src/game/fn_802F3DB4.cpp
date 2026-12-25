#include "port/types.h"
#include "math/vec.h"
extern "C" int fn_8030C594(void);                   // rand
static inline float Rnd() { return (float)(fn_8030C594() % 512 - 256) * 0.00390625f; }
struct Vec2 {
    F32 x, y;
    Vec2() {}
    void Normalize()
    {
        float inv = 1.0f / fn_8018CF54(x * x + y * y);
        x *= inv;
        y *= inv;
    }
};
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline void SetRandomDir(Vec2& v)
{
    v.x = Rnd();
    v.y = Rnd();
    v.Normalize();
}
static inline Vec2 RandomDir2() { Vec2 v; SetRandomDir(v); return v; }
static inline Vec3f RandomDir3()
{
    Vec3f v;
    v.x = Rnd();
    v.y = Rnd();
    v.z = Rnd();
    Self(v).Normalize();
    return v;
}
// Perlin noise tables: 256 entries, repeated once plus two.
struct Perlin {
    S32 p[514];                          // +0x0000 permutation
    Vec3f g3[514];                       // +0x0808 3D gradients
    Vec2 g2[514];                        // +0x2020 2D gradients
    F32 g1[514];                         // +0x3030 1D gradients
    Perlin() {}
};
#ifdef TAK2_HOST
inline void* operator new(size_t, Perlin* p) throw() { return p; }
#else
inline void* operator new(unsigned, Perlin* p) { return p; }
#endif
extern "C" Perlin* fn_802F3DB4(Perlin* n)
{
    new (n) Perlin;
    int i, j, k;
    for (i = 0; i < 256; i++) {
        n->p[i] = i;
        n->g1[i] = Rnd();
        n->g2[i] = RandomDir2();
        n->g3[i] = RandomDir3();
    }
    while (--i) {
        j = fn_8030C594() % 256;
        k = n->p[i];
        n->p[i] = n->p[j];
        n->p[j] = k;
    }
    for (i = 0; i < 258; i++) {
        n->p[256 + i] = n->p[i];
        n->g1[256 + i] = n->g1[i];
        n->g2[256 + i] = n->g2[i];
        n->g3[256 + i] = n->g3[i];
    }
    return n;
}
