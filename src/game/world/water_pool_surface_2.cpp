// Cells of a water pool (WaterPoolSurface): destructor, height of the water and segment tests. Then the wave generators.
#define OWNS_802FA7AC
#include "game/functions.h"
#include "game/offset.h"
#include "game/water.h"

inline RenderEffect::~RenderEffect() {}
inline RenderBounds::~RenderBounds() {}

extern "C" {
void fn_802FA97C(WaterPoolSurface* self);
float fn_802FA9B4(WaterPoolSurface* self, float x, float z);
void fn_802FAD08(const Segment* seg, const Vec3f* a, const Vec3f* b, const Vec3f* c, Vec3f* hit, F32* best);
int fn_802FB12C(WaterPoolSurface* self, const Segment* seg, const Vec3f* dir, Vec3f* hit);
void fn_802FC7C8(WaterPoolSurface* self);
float fn_802FC844(WaterPoolSurface* self, float x, float z);
float fn_802FFA9C(WaterPool* self, float time, float x, float z);
}

// Returns the vector by value, as the original does.
static inline Vec3f SetXYZ(Vec3f& v, float x, float y, float z) { v.Set(x, y, z); return v; }
static inline void Transform(const Mtx44& m, Vec3f& out, const Vec3f& v)
{
    SetXYZ(out, v.x * m.m[0][0] + v.y * m.m[1][0] + v.z * m.m[2][0] + m.m[3][0],
                v.x * m.m[0][1] + v.y * m.m[1][1] + v.z * m.m[2][1] + m.m[3][1],
                v.x * m.m[0][2] + v.y * m.m[1][2] + v.z * m.m[2][2] + m.m[3][2]);
}

WaterPoolSurface::~WaterPoolSurface()
{
    fn_802FC7C8(this);
    fn_802FA97C(this);
    if (nodes) MemFree(nodes);
    if (patches) MemFree(patches);
    if (layers) delete[] layers;
    if (lightTexture) fn_802BF038(lightTexture, 0);
    if (swells) delete swells;
}

extern "C" {
// Frees the instance that shows the surface.
void fn_802FA97C(WaterPoolSurface* self)
{
    MemFree(self->instance);
    MemFree(self->instanceInfo);
}

// Height of the water at a point of the unit square. The waves, the noise, the wake, the rings and the physics grid fade out with
// the fade map; the level of the pool and the swells do not.
float fn_802FA9B4(WaterPoolSurface* self, float x, float z)
{
    float height = 0.0f;
    int count = self->pool->waves.Count();
    for (int i = 0; i < count; i++)
        height += self->pool->waves.At(i)->GetHeight(self->time, x + self->cellX, z + self->cellZ);
    height += fn_802FFF0C(self->pool, self->time, x + self->cellX, z + self->cellZ);
    height += fn_802FFDD4(self->pool, self->time, x + self->cellX, z + self->cellZ);
    height += fn_802FFA9C(self->pool, self->time, x + self->cellX, z + self->cellZ);
    if (self->usePhysics) height += fn_802FC844(self, x, z);
    float fade = (float)fn_80003D10((char*)&self->fadeMap, x, z) / 255.0f;
    height = height * fade + self->pool->level;
    height += fn_80306524(self, x + self->cellX, z + self->cellZ);
    return height;
}

// Nearest hit of a segment in world space with the surface; 0 if there is none.
int fn_802FAB84(WaterPoolSurface* self, const Segment* seg, Vec3f* hit)
{
    Segment local;
    Transform(self->toLocal, local.a, seg->a);
    Transform(self->toLocal, local.b, seg->b);
    Vec3f dir = local.b - local.a;
    return fn_802FB12C(self, &local, &dir, hit);
}
}

static inline Vec3f TriangleNormal(const Vec3f& a, const Vec3f& b, const Vec3f& c)
{
    Vec3f n = Cross(c - b, a - b);
    Self(n).Normalize();
    return n;
}
static inline bool HitPlane(const Segment* s, const Vec3f& a, const Vec3f& n, float* t, Vec3f* p)
{
    Vec3f d = s->b - s->a;
    float k = Dot(d.Ref(), n);
    if (__builtin_fabsf(k) < 1e-7f) return false;
    *t = Dot(a - s->a, n) / k;
    if (*t < 0.0f || *t > 1.0f) return false;
    *p = s->a + d.Ref() * *t;
    return true;
}
// Sign that tells on which side of the edge a -> b a point is.
static inline int EdgeSide(float bx, float bz, float x, float z, float ax, float az)
{
    float ex = bx - ax, ez = bz - az, dx = x - bx, dz = z - bz;
    return fn_80237A84(ex * dz - ez * dx);
}
static inline int IsInsideXZ(const Vec3f& a, const Vec3f& b, const Vec3f& c, const Vec3f& p)
{
    int ab = EdgeSide(b.x, b.z, p.x, p.z, a.x, a.z);
    int bc = EdgeSide(c.x, c.z, p.x, p.z, b.x, b.z);
    int ca = EdgeSide(a.x, a.z, p.x, p.z, c.x, c.z);
    return Triangle__IsInsideFromEdgeSigns(ab, bc, ca);
}

extern "C" {
// Segment against a triangle, whose inside is tested in x and z. Keeps the hit if it is nearer than *best (0 to 1 along the
// segment).
void fn_802FAD08(const Segment* seg, const Vec3f* a, const Vec3f* b, const Vec3f* c, Vec3f* hit, F32* best)
{
    Vec3f normal = TriangleNormal(*a, *b, *c);
    float t;
    Vec3f pos;
    if (HitPlane(seg, *a, normal, &t, &pos) && t < *best && IsInsideXZ(*a, *b, *c, pos)) {
        *best = t;
        *hit = pos;
    }
}
}

// Rectangle in x and z that cuts segments. Each end is in one of nine regions; for each pair of them a table has the
// method that finds the two ends of the part inside, or none.
struct ClipRect {
    F32 minX, minZ, maxX, maxZ;

    typedef int (ClipRect::*ClipMethod)(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB);

    int Region(const Vec3f& p) const
    {
        int region = 0;
        if (p.x > maxX) region = 2;
        else if (p.x > minX) region = 1;
        if (p.z > maxZ) region += 6;
        else if (p.z > minZ) region += 3;
        return region;
    }
    int Clip(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB);
};
extern ClipRect::ClipMethod lbl_803A6C10[9][9];
inline int ClipRect::Clip(const Vec3f* a, const Vec3f* b, Vec3f* outA, Vec3f* outB)
{
    int regionA = Region(*a);
    int regionB = Region(*b);
    ClipMethod method = lbl_803A6C10[regionA][regionB];
    if (!method) return 0;
    if (regionA < regionB) return (this->*method)(a, b, outA, outB);
    return (this->*method)(b, a, outB, outA);
}

static inline void ClampCell(int& i, float count)
{
    if (i < 0) i = 0;
    else if ((float)i >= count) i = (int)(count - 1.0f);
}
static inline void Swap(int& a, int& b) { int t = a; a = b; b = t; }
static inline void SetOnWater(WaterPoolSurface* self, Vec3f& p, float x, float z) { p.Set(x, fn_802FA9B4(self, x, z), z); }

extern "C" {
// Nearest hit of a segment in the unit square with the surface, which is sampled on the finest cells of the quadtree: four
// triangles in each. The hit is in world space. The clipped segment is not used, all cells around the whole segment are tested.
int fn_802FB12C(WaterPoolSurface* self, const Segment* seg, const Vec3f* dir, Vec3f* hit)
{
    Segment inside;
    if (!((ClipRect*)&self->minX)->Clip(&seg->a, &seg->b, &inside.a, &inside.b)) return 0;
    F32 best = 1.0f;
    float count = (float)(1 << (self->maxDepth + 1));
    float size = 1.0f / count;
    int x0 = (int)(seg->a.x * count);
    int z0 = (int)(seg->a.z * count);
    int x1 = (int)(seg->b.x * count);
    int z1 = (int)(seg->b.z * count);
    ClampCell(x0, count);
    ClampCell(z0, count);
    ClampCell(x1, count);
    ClampCell(z1, count);
    if (x0 > x1) Swap(x0, x1);
    if (z0 > z1) Swap(z0, z1);
    float half = size * 0.5f;
    float z = (float)z0 * size;
    for (int j = z0; j <= z1; j++) {
        Vec3f p[5];      // centre, near left, near right, far right, far left
        float farZ = z + size;
        float x = (float)x0 * size;
        SetOnWater(self, p[2], x, z);
        SetOnWater(self, p[3], x, farZ);
        for (int i = x0; i <= x1; i++) {
            SetOnWater(self, p[0], x + half, z + half);
            float right = x + size;
            p[1] = p[2];
            SetOnWater(self, p[2], right, z);
            p[4] = p[3];
            SetOnWater(self, p[3], right, z + size);
            x = right;
            fn_802FAD08(seg, &p[0], &p[1], &p[2], hit, &best);
            fn_802FAD08(seg, &p[0], &p[1], &p[4], hit, &best);
            fn_802FAD08(seg, &p[0], &p[3], &p[4], hit, &best);
            fn_802FAD08(seg, &p[0], &p[3], &p[2], hit, &best);
        }
        z = farZ;
    }
    if (best < 1.0f) {
        Transform(self->instance->mtx, *hit, *hit);
        return 1;
    }
    return 0;
}
}

// Counts the time down; 1 when it has ended.
int WaterWaveGenerator::Step(float dt, float dx, float dz)
{
    if (timeLeft != 0.0f) {
        float left = timeLeft - dt;
        timeLeft = left;
        if (left <= 0.0f) return 1;
    }
    return 0;
}

extern "C" {
extern const char lbl_8038B0F8[];   // vtable of WaterWaveGenerator

// ~WaterRingWave
void fn_802FB7F4(WaterRingWave* self, int flags)
{
    OFF(const char*, self, 0x28) = lbl_8038B0F8;
    if (flags & 1) delete (char*)self;
}
}

// Cosine waves in a band around the ring, highest in its middle. They rise during `attack` seconds, stay for `sustain` and fall
// during `release`.
float WaterRingWave::GetHeight(float time, float px, float pz)
{
    float dx = px - x;
    float dz = pz - z;
    float age = duration - timeLeft;
    float phase = (sqrtf(dx * dx + dz * dz) - growRate * age + startPosition) * waveNumber;
    if (phase < 0.0f || phase > length) return 0.0f;
    float edge = 1.0f - fabsf(2.0f * (phase * invLength) - 1.0f);
    float height = cosf(phase) * edge * amp;
    if (age < attack) return height * (age / attack);
    age -= attack;
    if (age < sustain) return height;
    age -= sustain;
    age -= release;
    return height * (age / -release);
}

void WaterRingWave::WaterWaveGenerator_v03() {}

// The ring drifts by (dx, dz).
int WaterRingWave::Step(float dt, float dx, float dz)
{
    x += dx;
    z += dz;
    return WaterWaveGenerator::Step(dt, dx, dz);
}
