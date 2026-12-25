// Perlin noise in one and two dimensions, about -1 to 1, after Ken Perlin's noise.c.
#include "game/functions.h"
#include "math/perlin_noise.h"

// -1 to 1 in steps of 1 / 256
static inline float RandomSlope() { return (float)(rand() % 512 - 256) * (1.0f / 256.0f); }
static inline void SetRandomDir(Vec2f& v)
{
    v.x = RandomSlope();
    v.y = RandomSlope();
    v.Normalize();
}
static inline Vec2f RandomDir2() { Vec2f v; SetRandomDir(v); return v; }
static inline Vec3f RandomDir3()
{
    Vec3f v;
    v.x = RandomSlope();
    v.y = RandomSlope();
    v.z = RandomSlope();
    Self(v).Normalize();
    return v;
}

PerlinNoise::PerlinNoise()
{
    int i, j, k;
    for (i = 0; i < 256; i++) {
        perm[i] = i;
        grad1[i] = RandomSlope();
        grad2[i] = RandomDir2();
        grad3[i] = RandomDir3();
    }
    while (--i) {
        j = rand() % 256;
        k = perm[i];
        perm[i] = perm[j];
        perm[j] = k;
    }
    for (i = 0; i < 258; i++) {
        perm[256 + i] = perm[i];
        grad1[256 + i] = grad1[i];
        grad2[256 + i] = grad2[i];
        grad3[256 + i] = grad3[i];
    }
}

PerlinNoise gLensFlareNoise;            // for the flicker of the lens flares
PerlinNoise gPerlinNoise;               // for the signals of the water and of the screen effects

static inline float At3(const Vec3f& gradient, float rx, float ry, float rz) { return rx * gradient.x + ry * gradient.y + rz * gradient.z; }
static inline float At2(const Vec2f& gradient, float rx, float ry) { return rx * gradient.x + ry * gradient.y; }

extern "C" {
// Noise in one dimension, for x above -4096.
float PerlinNoise__Noise1(const PerlinNoise* self, float x)
{
    int bx0, bx1;
    float rx0, rx1, sx, t, u, v;
    t = x + 4096.0f;
    bx0 = ((int)t) & 0xff;
    bx1 = (bx0 + 1) & 0xff;
    rx0 = t - (int)t;
    rx1 = rx0 - 1.0f;
    sx = rx0 * rx0 * (3.0f - 2.0f * rx0);
    u = rx0 * self->grad1[self->perm[bx0]];
    v = rx1 * self->grad1[self->perm[bx1]];
    return u + sx * (v - u);
}

// Noise in two dimensions, for x and y above -4096.
float PerlinNoise__Noise2(const PerlinNoise* self, float x, float y)
{
    int bx0, bx1, by0, by1, b00, b10, b01, b11;
    float rx0, rx1, ry0, ry1, sx, sy, a, b, u, v;
    int i, j;
    x += 4096.0f;
    bx0 = ((int)x) & 0xff;
    bx1 = (bx0 + 1) & 0xff;
    rx0 = x - (int)x;
    rx1 = rx0 - 1.0f;
    y += 4096.0f;
    by0 = ((int)y) & 0xff;
    by1 = (by0 + 1) & 0xff;
    ry0 = y - (int)y;
    ry1 = ry0 - 1.0f;
    i = self->perm[bx0];
    j = self->perm[bx1];
    b00 = self->perm[i + by0];
    b10 = self->perm[j + by0];
    b01 = self->perm[i + by1];
    b11 = self->perm[j + by1];
    sx = rx0 * rx0 * (3.0f - 2.0f * rx0);
    sy = ry0 * ry0 * (3.0f - 2.0f * ry0);
    u = At2(self->grad2[b00], rx0, ry0);
    v = At2(self->grad2[b10], rx1, ry0);
    a = u + sx * (v - u);
    u = At2(self->grad2[b01], rx0, ry1);
    v = At2(self->grad2[b11], rx1, ry1);
    b = u + sx * (v - u);
    return a + sy * (b - a);
}

// The functions named Dropped stand for functions that retail does not have: its linker dropped what nothing calls, but kept their
// constants. The constants are retail's, the code is a guess.
// Noise in three dimensions: grad3 has no other use.
float PerlinNoise__Dropped1(const PerlinNoise* self, float x, float y, float z)
{
    int bx0, bx1, by0, by1, bz0, bz1, b00, b10, b01, b11;
    float rx0, rx1, ry0, ry1, rz0, rz1, sx, sy, sz, a, b, c, d, u, v;
    int i, j;
    x += 4096.0f;
    bx0 = ((int)x) & 0xff;
    bx1 = (bx0 + 1) & 0xff;
    rx0 = x - (int)x;
    rx1 = rx0 - 1.0f;
    y += 4096.0f;
    by0 = ((int)y) & 0xff;
    by1 = (by0 + 1) & 0xff;
    ry0 = y - (int)y;
    ry1 = ry0 - 1.0f;
    z += 4096.0f;
    bz0 = ((int)z) & 0xff;
    bz1 = (bz0 + 1) & 0xff;
    rz0 = z - (int)z;
    rz1 = rz0 - 1.0f;
    i = self->perm[bx0];
    j = self->perm[bx1];
    b00 = self->perm[i + by0];
    b10 = self->perm[j + by0];
    b01 = self->perm[i + by1];
    b11 = self->perm[j + by1];
    sx = rx0 * rx0 * (3.0f - 2.0f * rx0);
    sy = ry0 * ry0 * (3.0f - 2.0f * ry0);
    sz = rz0 * rz0 * (3.0f - 2.0f * rz0);
    u = At3(self->grad3[b00 + bz0], rx0, ry0, rz0);
    v = At3(self->grad3[b10 + bz0], rx1, ry0, rz0);
    a = u + sx * (v - u);
    u = At3(self->grad3[b01 + bz0], rx0, ry1, rz0);
    v = At3(self->grad3[b11 + bz0], rx1, ry1, rz0);
    b = u + sx * (v - u);
    c = a + sy * (b - a);
    u = At3(self->grad3[b00 + bz1], rx0, ry0, rz1);
    v = At3(self->grad3[b10 + bz1], rx1, ry0, rz1);
    a = u + sx * (v - u);
    u = At3(self->grad3[b01 + bz1], rx0, ry1, rz1);
    v = At3(self->grad3[b11 + bz1], rx1, ry1, rz1);
    b = u + sx * (v - u);
    d = a + sy * (b - a);
    return c + sz * (d - c);
}

// Noise that repeats: the value at 0 and at `period` is the same. x is between them.
float PerlinNoise__TileableNoise1(const PerlinNoise* self, float x, float period)
{
    float here = PerlinNoise__Noise1(self, x);
    float before = PerlinNoise__Noise1(self, x - period);
    return ((period - x) * here + x * before) / period;
}

}
