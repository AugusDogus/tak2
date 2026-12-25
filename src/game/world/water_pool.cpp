// Water pools: wakes behind things that float in a pool, the noise of the surface, ripples and floaters.
#define OWNS_802FFC48
#include "game/functions.h"
#include "game/collision.h"
#include "game/water.h"

// A pool shows at most this many ripples.
enum { kMaxRipples = 10 };

extern "C" {
extern S32 lbl_80405980;                // changes between 0 and 1 with every update; nothing in this file reads it
extern char lbl_803E3BFC[];             // tables of the noise
extern char lbl_803736A8[], lbl_80344EA0[];     // vtables of ObbObbPair and PooledObject

int TestBoxPair(void* pair) asm("ObbObbPair__Test");
void WaterRipple__dtor(WaterRipple* self, int flags);
void WaterRipple__SetPool(WaterRipple* self, WaterPool* pool);
}

// ObbObbPair with an inline destructor, for a test on the stack.
struct LocalPooled {
    GP(MarkPool) pool;
    S32 links[3];
    GP(char) vtable;
    LocalPooled() { vtable = lbl_80344EA0; pool = 0; }
    ~LocalPooled() { vtable = lbl_80344EA0; }
};
struct LocalPair : LocalPooled {
    S32 kind;                   // CollisionPairKind
    GP(ObbShape) a;
    GP(ObbShape) b;
    LocalPair(int k, ObbShape* x, ObbShape* y) { vtable = lbl_803736A8; kind = k; a = x; b = y; }
};
struct LocalObbPair : LocalPair {
    U32 done;
    char results[0x154];
    Vec3f points[48];           // 0x178
    char push[0x28];
    LocalObbPair(ObbShape* x, ObbShape* y) : LocalPair(kPairObbObb, x, y) { done = 0; }
};
SIZE_CHECK(LocalObbPair, sizeof(ObbObbPair));

static inline ObbShape* ShapeOf(WaterPoolVolume& volume) { return (ObbShape*)&volume; }

// Aabb and ObbShape with an int as result of Contains, which the code needs.
struct TestBox : Aabb {
    int Contains(const Vec3f& p) const
    {
        int inside = 0;
        if (!(p.x < Lo().x) && !(p.x > Hi().x) && !(p.y < Lo().y) && !(p.y > Hi().y) && !(p.z < Lo().z) && p.z <= Hi().z) inside = 1;
        return inside;
    }
};
struct TestObb {
    S32 type;
    TestBox box;
    F32 radius;
    GP(Mtx33) rot;
    GP(Vec3f) pos;
    int Contains(const Vec3f& point) const
    {
        Vec3f p = ObbShape::Rows(point - *pos, *rot);
        return box.Contains(p);
    }
};
SIZE_CHECK(TestObb, sizeof(ObbShape));

static inline void SetXZ(Vec2f& v, const Vec3f& from) { float x = from.x, z = from.z; v.x = x; v.y = z; }
static inline void Destroy(WaterRipple* ripple) { if (ripple) WaterRipple__dtor(ripple, 3); }
// RingRef::Delete with the destructor of WaterRipple and the order of branches that this code has.
static inline void RemoveAt(Array<GP(WaterRipple)>* ripples, int i)
{
    if (i >= 0) {
        if (i < ripples->count) goto found;
        return;
    }
    i = ripples->count - 1;
found:
    GP(WaterRipple)* p = ripples->data + i;
    int next = i + 1;
    int tail = ripples->count - next;
    if (tail > 0) memmove(p, p + 1, tail * sizeof(*p));
    ripples->count--;
    if (ripples->clearOnFree) memset(ripples->data + ripples->count, 0, sizeof(*p));
}
static inline void DeleteAt(RingRef<WaterRipple>& ripples, int i)
{
    if (ripples.owns) {
        GP(WaterRipple)* slot = ripples.Slot(i);
        if (slot) Destroy(*slot);
    }
    RemoveAt(ripples.r, i);
}
static inline bool IsSmall(float v, float eps) { return Abs(v) < eps; }
// One Ref() more than Vec3f::Length: keeps the address of the squares in a register over the loop.
static inline float Len(const Vec3f& v) { return sqrtf((v * v).Ref().Ref().Sum()); }

extern "C" {
// Starts a wake point at the world point `pos`; the oldest one makes room.
void WaterPool__AddWakePoint(WaterPool* self, Vec3f pos, Vec3f vel, float amp)
{
    Vec3f p = self->InvWorld().Transform(pos);
    Vec3f v = self->InvWorld().Rotate(vel);
    SetXZ(self->wakePoints[self->wakeNext].pos, p);
    self->wakePoints[self->wakeNext].vel.Set(v.x * self->invCellSizeX, v.z * self->invCellSizeZ);
    self->wakePoints[self->wakeNext].life = 1.0f;
    self->wakePoints[self->wakeNext].amp = amp * self->wakeHeight;
    if (++self->wakeNext == self->wakePointCount) self->wakeNext = 0;
    self->wakeActive = 1;
}

// Height that the wakes add at (x, z): the highest one counts. Notes whether any wake point is left.
float WaterPool__GetWakeHeight(WaterPool* self, float time, float x, float z)
{
    if (!self->wakeActive) return 0.0f;
    Vec2f point(x, z);
    float height = 0.0f;
    int found = 0;
    for (int i = 0; i < self->wakePointCount; i++) {
        if (self->wakePoints[i].life < 0.0f) continue;
        found = 1;
        Vec2f d = self->wakePoints[i].pos - point;
        float distSq = d.x * d.x + d.y * d.y;
        if (distSq >= self->wakeRadiusSq) continue;
        float falloff = (self->wakeRadiusSq - distSq) * (1.0f / self->wakeRadiusSq);
        float fade = self->wakePoints[i].life;
        fade *= self->wakeFade + 1.0f;
        if (fade > 1.0f) fade = 1.0f - (fade - 1.0f);   // fade in, then out
        height = Max(height, falloff * fade * self->wakePoints[i].amp);
    }
    self->wakeActive = found;
    return height;
}

// Height that the noise adds at (x, z).
float WaterPool__GetNoiseHeight(WaterPool* self, float time, float x, float z)
{
    char* noise = lbl_803E3BFC;
    Vec3f* scale = &self->noiseScale;
    float amp = scale->y;
    float height = PerlinNoise__Noise2(noise, time * self->noiseFrequency, x * self->noiseScale.x);
    height *= PerlinNoise__Noise2(noise, time * self->noiseFrequency, z * scale->z + 100.0f);
    return amp * height;
}

// Adds a ripple. When the pool is full, the one with the least time left makes room, which can be the new one. A ripple that does not
// end has 0 there and goes first.
void WaterPool__AddRipple(WaterPool* self, WaterRipple* ripple)
{
    int n = self->ripples.r->count;
    if (n == kMaxRipples) {
        float least = ripple->timeLeft;
        WaterRipple* oldest = ripple;
        int at;
        for (int i = 0; i < n; i++) {
            WaterRipple* other = self->ripples.At(i);
            if (other->timeLeft < least) {
                least = other->timeLeft;
                oldest = other;
                at = i;
            }
        }
        if (oldest != ripple) {
            DeleteAt(self->ripples, at);
        } else {
            Destroy(ripple);
            return;
        }
    }
    self->ripples.Add(ripple);
    WaterRipple__SetPool(ripple, self);
}

void WaterPool__AddWakeActor(WaterPool* self, WaterPoolFloater* floater)
{
    self->floaters.Add(floater);
}

// Lets the floaters disturb the pool: those in its box push the grids of the surfaces, and those whose box touches it and that are fast
// enough start two wake points, one on each side.
void WaterPool__UpdateFloaters(WaterPool* self)
{
    int surfaceCount = self->surfaces.r->count;
    int floaterCount = self->floaters.r->count;
    if (self->dt == 0.0f || surfaceCount == 0) return;
    lbl_80405980 = lbl_80405980 ^ 1;
    for (int i = 0; i < floaterCount; i++) {
        WaterPoolFloater* floater = self->floaters.At(i);
        if (floater->weight == 0.0f) continue;
        Vec3f pos = floater->GetPos();
        int inside = ((TestObb*)&self->prevVolume)->Contains(pos);
        LocalObbPair pair(ShapeOf(self->prevVolume), (ObbShape*)floater->GetShape());
        int touches = TestBoxPair(&pair);
        if (!inside && !touches) continue;
        {
            Vec3f vel = floater->GetVel();
            vel.y *= 3.0f;
            float speed = Clamp(Len(vel) / floater->topSpeed, 0.0f, 1.0f) * floater->weight;
            pos -= vel * self->physicsTrailAffector;
            float force = speed * self->physicsForce;
            if (!IsSmall(force, 1e-7f)) {
                for (int j = 0; j < surfaceCount; j++) WaterPoolSurface__SetPhysicsHeightAt(self->surfaces.At(j), &pos, force);
            }
        }
        if (self->wakePoints && touches) {
            Vec3f dir = floater->GetVel();
            SetY(dir, 0.0f);
            float speed = Clamp(dir.Length() / floater->topSpeed, 0.0f, 1.0f);
            if (speed > self->wakeMinSpeed) {
                pos = floater->GetPos();
                pos -= dir * self->wakeLag;
                Vec3f up;
                Self(up).Set(0.0f, 1.0f, 0.0f);
                Vec3f side = Cross(dir, up) * speed * self->wakePerpendicularContribution;
                Vec3f ahead = dir * (1.0f - speed) * self->wakeForwardContribution;
                WaterPool__AddWakePoint(self, pos, side + ahead, speed);
                WaterPool__AddWakePoint(self, pos, -side + ahead, speed);
            }
        }
    }
}
}
