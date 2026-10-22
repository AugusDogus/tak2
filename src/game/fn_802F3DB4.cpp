#include "port/types.h"
extern "C" float lbl_8038A40C[];         // 1.0
#define VEC_ONE lbl_8038A40C[0]
#include "math/vec.h"
extern "C" {
extern const F32 lbl_8038A408[];       // 1/256
int fn_8030C594(void);                   // rand
}
// Perlin noise tables (B = 256, entries B + 2 mirrored).
struct Noise {
    S32 p[0x202];                        // +0x0000 permutation
    Vec3f g3[0x202];                     // +0x0808 3D gradients
    Vec2f g2[0x202];                     // +0x2020 2D gradients
    F32 g1[0x202];                     // +0x3030 1D gradients
};
static inline float Rnd() { return (float)(fn_8030C594() % 512 - 256) * lbl_8038A408[0]; }
// Noise ctor: random unit gradients, shuffled permutation, first B + 2 entries mirrored.
extern "C" Noise* fn_802F3DB4(Noise* n)
{
    int i;
    for (i = 0; i <= 0xff; i++) {
        n->p[i] = i;
        n->g1[i] = Rnd();
        Vec2f v2;
        v2.x = Rnd();
        v2.y = Rnd();
        float inv = VEC_ONE / fn_8018CF54(v2.x * v2.x + v2.y * v2.y);
        v2.x *= inv;
        v2.y *= inv;
        n->g2[i] = v2;
        Vec3f v3;
        v3.x = Rnd();
        v3.y = Rnd();
        v3.z = Rnd();
        v3.Normalize();
        n->g3[i] = v3;
    }
    while (--i) {
        int k = n->p[i];
        int j = fn_8030C594() % 256;
        n->p[i] = n->p[j];
        n->p[j] = k;
    }
    for (i = 0; i < 0x102; i++) {
        n->p[0x100 + i] = n->p[i];
        n->g1[0x100 + i] = n->g1[i];
        n->g2[0x100 + i] = n->g2[i];
        n->g3[0x100 + i] = n->g3[i];
    }
    return n;
}
