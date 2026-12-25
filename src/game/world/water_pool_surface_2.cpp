// Cells of a water pool (WaterPoolSurface): destructor, height of the water and segment tests. Then the wave generators.
#include "game/functions.h"
#include "game/water.h"
#include "game/water_waves.h"
#include "game/inline/render_effect.h"
#include "game/inline/water_helpers.h"
#include "game/inline/water_wave.h"

// Returns a copy that is not used; the code needs it.
static inline Vec3f SetXYZ(Vec3f& v, float x, float y, float z) { v.Set(x, y, z); return v; }
static inline void Transform(const Mtx44& m, Vec3f& out, const Vec3f& v)
{
    SetXYZ(out, v.x * m.m[0][0] + v.y * m.m[1][0] + v.z * m.m[2][0] + m.m[3][0],
                v.x * m.m[0][1] + v.y * m.m[1][1] + v.z * m.m[2][1] + m.m[3][1],
                v.x * m.m[0][2] + v.y * m.m[1][2] + v.z * m.m[2][2] + m.m[3][2]);
}

// The functions named Dropped stand for functions that retail does not have: its linker dropped what nothing calls, but kept their
// constants. Nothing makes a WaterPoolSurface, so all that sets one up is among them. The constants are retail's, the code is a guess.
void WaterPoolSurface__Dropped2(WaterPoolSurface* self)
{
    self->time = 0.0f;
    self->gridDamping = 1.0f;
    self->nodes = 0;
    self->patches = 0;
    self->layers = 0;
    self->lightTexture = 0;
    self->swells.items = 0;
}

WaterPoolSurface::~WaterPoolSurface()
{
    WaterPoolSurface__ClearPhysics(this);
    WaterPoolSurface__FreeInstance(this);
    if (nodes) MemFree(nodes);
    if (patches) MemFree(patches);
    if (layers) delete[] layers;
    if ((U16)lightTexture) TexBind__Release((U16)lightTexture, 0);
    if (swells.items) delete swells.items;
}

extern "C" {
// Frees the instance that shows the surface.
void WaterPoolSurface__FreeInstance(WaterPoolSurface* self)
{
    MemFree(self->instance);
    MemFree(self->instanceInfo);
}

// Creates the instance that draws the surface.
void WaterPoolSurface__Dropped3(WaterPoolSurface* self)
{
    self->instance = (Instance*)MemAlloc(sizeof(Instance), 8);
    self->instanceInfo = (InstanceInfo*)MemAlloc(sizeof(InstanceInfo), 8);
    strncpy(self->name, "Water", sizeof(self->name) - 1);
    self->box.lo.Set(0.0f, -1.0f, 0.0f);
    self->box.hi.Set(1.0f, 1.0f, 1.0f);
    Instance__InitFromEffect(self, self->instance, self->instanceInfo, 1);
}

// Sets up a layer from the settings.
void WaterPoolSurface__Dropped4(WaterPoolSurface* self, int index, const WaterPoolLayerDef* def, int texture)
{
    WaterPoolLayer* layer = &self->layers[index];
    layer->mapType = kPoolMap_Planar;
    if (strcasecmp(def->mapType, "DISTORT") == 0) layer->mapType = kPoolMap_Screen;
    layer->blendMode = kBlend_Alpha;
    if (strcasecmp(def->blend, "ADDITIVE") == 0 || strcasecmp(def->blend, "ADD") == 0) layer->blendMode = kBlend_Multiply;
    layer->uWrap = def->uWrap * (float)texture;
    layer->opacityPeriod = 0.0f;
    layer->opacity = 1.0f;
}

// Corners of the unit square, at rest
void WaterPoolSurface__Dropped5(WaterPoolSurface* self)
{
    self->corners[0].Set(0.0f, 0.0f, 0.0f);
    self->corners[1].Set(1.0f, 0.0f, 0.0f);
    self->corners[2].Set(0.0f, 0.0f, 1.0f);
    self->corners[3].Set(1.0f, 0.0f, 1.0f);
    self->corners[4].Set(0.5f, 0.0f, 0.5f);
}

// Scales of the physics grid: the points on the edge do not move.
void WaterPoolSurface__Dropped6(WaterPoolSurface* self)
{
    float step = 1.0f;
    step /= (float)self->grid.cells;
    for (int z = 0; z < self->grid.width; z++) {
        for (int x = 0; x < self->grid.width; x++)
            self->gridScales[x + z * self->grid.width] = x == 0 || z == 0 || x == self->grid.cells || z == self->grid.cells ? 0.0f : step;
    }
}

// Puts a slope into the physics grid, from 1 at x = 0 to -1.
void WaterPoolSurface__Dropped7(WaterPoolSurface* self)
{
    for (int x = 0; x < self->grid.width; x++) {
        float height = (float)x / (float)self->grid.cells;
        self->gridVels[x] = 0.0f;
        self->gridHeights[x] = height > 1.0f ? -1.0f : height;
    }
}

// Height of the water at a point of the unit square. The waves, the noise, the wake, the rings and the physics grid fade out with
// the fade map; the level of the pool and the swells do not.
float WaterPoolSurface__GetHeight(WaterPoolSurface* self, float x, float z)
{
    float height = 0.0f;
    int count = self->pool->waves.Count();
    for (int i = 0; i < count; i++)
        height += self->pool->waves.At(i)->GetHeight(self->time, x + self->cellX, z + self->cellZ);
    height += WaterPool__GetNoiseHeight(self->pool, self->time, x + self->cellX, z + self->cellZ);
    height += WaterPool__GetWakeHeight(self->pool, self->time, x + self->cellX, z + self->cellZ);
    height += WaterPool__GetRingHeight(self->pool, self->time, x + self->cellX, z + self->cellZ);
    if (self->usePhysics) height += WaterPoolSurface__SamplePhysicsHeight(self, x, z);
    float fade = (float)Bilinear__SampleByteGrid(&self->fadeMap, x, z) / 255.0f;
    height = height * fade + self->pool->level;
    height += WaterPoolSurface__GetSwellHeight(self, x + self->cellX, z + self->cellZ);
    return height;
}

// Fills a texture of size x size pixels for the light layer: bright in the middle.
void WaterPoolSurface__Dropped8(WaterPoolSurface* self, U8* pixels, int size)
{
    DebugPrintf("Generated Water Shadow");
    for (int y = 0; y < size; y++) {
        for (int x = 0; x < size; x++) {
            float u = (float)x / (float)size, v = (float)y / (float)size;
            float edge = 1.0f;
            edge -= (u * u + v * v) * 0.707f;
            if (edge < 0.0f) edge = 0.0f;
            pixels[x + y * size] = (int)(edge * 64.0f + 0.5f);
        }
    }
}

// Where a segment crosses the height of the water at rest; 0 if it does not.
int WaterPoolSurface__Dropped9(const Segment* seg, Vec3f* hit)
{
    float t = seg->a.y - 0.0f;
    float height = seg->a.y - seg->b.y;
    if (t < 0.0f || t > 1.0f || __builtin_fabsf(height) < 1e-7f) return 0;
    *hit = (seg->a + seg->b) * 0.5f;
    return 1;
}

float WaterPoolSurface__Dropped10(float t)
{
    if (t < 0.0f || t > 1.0f || __builtin_fabsf(t) < 1e-7f) return t;
    return t * t;
}

void WaterPoolSurface__Dropped11(WaterPoolSurface* self) { self->time = 0.0f; }

// Nearest hit of a segment in world space with the surface; 0 if there is none.
int WaterPoolSurface__CastSegment(WaterPoolSurface* self, const Segment* seg, Vec3f* hit)
{
    Segment local;
    Transform(self->toLocal, local.a, seg->a);
    Transform(self->toLocal, local.b, seg->b);
    Vec3f dir = local.b - local.a;
    return WaterPoolSurface__CastLocalSegment(self, &local, &dir, hit);
}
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
void WaterPoolSurface__CastSegmentTriangle(const Segment* seg, const Vec3f* a, const Vec3f* b, const Vec3f* c, Vec3f* hit, F32* best)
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

static inline void ClampCell(int& i, float count)
{
    if (i < 0) i = 0;
    else if ((float)i >= count) i = (int)(count - 1.0f);
}
static inline void Swap(int& a, int& b) { int t = a; a = b; b = t; }
static inline void SetOnWater(WaterPoolSurface* self, Vec3f& p, float x, float z) { p.Set(x, WaterPoolSurface__GetHeight(self, x, z), z); }

extern "C" {
// Nearest hit of a segment in the unit square with the surface, which is sampled on the finest cells of the quadtree: four
// triangles in each. The hit is in world space. The clipped segment is not used, all cells around the whole segment are tested.
int WaterPoolSurface__CastLocalSegment(WaterPoolSurface* self, const Segment* seg, const Vec3f* dir, Vec3f* hit)
{
    Segment inside;
    if (!self->clip.Clip(&seg->a, &seg->b, &inside.a, &inside.b)) return 0;
    float count = (float)(1 << (self->maxDepth + 1));
    F32 best = 1.0f;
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
            WaterPoolSurface__CastSegmentTriangle(seg, &p[0], &p[1], &p[2], hit, &best);
            WaterPoolSurface__CastSegmentTriangle(seg, &p[0], &p[1], &p[4], hit, &best);
            WaterPoolSurface__CastSegmentTriangle(seg, &p[0], &p[3], &p[4], hit, &best);
            WaterPoolSurface__CastSegmentTriangle(seg, &p[0], &p[3], &p[2], hit, &best);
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

// Part of the way at which something that moves by d reaches the end, 0 to 1.
extern "C" float WaterPoolSurface__Dropped12(float d, float end)
{
    if (__builtin_fabsf(d) < 1e-7f) return 0.0f;
    return 1.0f - end / d;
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

WaterRingWave::~WaterRingWave() {}

// Shape of a ring with some waves in it.
extern "C" void WaterRingWave__Dropped1(WaterRingWave* self, int waves, float waveLength)
{
    self->length = (float)waves * waveLength;
    self->invLength = 1.0f / self->length;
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
