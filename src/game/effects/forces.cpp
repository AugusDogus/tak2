// Forces that move particles, cloth and leaves: the pool of the force records, their update and their effect on a velocity.
#include "game/functions.h"
#include "math/geom.h"
#include "game/engine.h"
#include "game/particle.h"

enum {
    kForceNextOffset = 0x84,        // of ForceEntry::next
    kForceDefaultFlags = 0x31       // masks of the things that a new force moves
};

// Bits of the `effects` of each kind.
enum PointForceEffect { kPoint_Radial = 1, kPoint_Moves = 2, kPoint_Accelerates = 4 };
enum GlobalWindEffect { kWind_Swings = 1, kWind_Fades = 2, kWind_FadesAtEnd = 4 };
enum VortexWindEffect { kVortex_Fades = 2, kVortex_FadesAtEnd = 4 };
enum RippleEffect { kRipple_Fades = 8, kRipple_FadesAtEnd = 0x10, kRipple_Negative = 0x20 };
enum MovingForceEffect { kForce_Moves = 1, kForce_Accelerates = 2, kGust_PerFrame = 8 };

extern "C" {
extern Vec3f kUpVector;          // up
S32 gDrawForces = 0;            // draws the spheres of the forces
extern S32 gRandomSeed;            // random seed
WindMgr gWindMgr;
}

// Names of the ForceType values. Nothing uses them.
static const char* forceTypeNames[] = {
    "POINT_FORCE", "GLOBAL_WIND", "VORTEX_WIND", "WIND_GUST", "FORCEFIELD", "RIPPLE", "POINT_MULTIPLIER", "POINT_ROTATE", 0
};

#define RANDOM(lo, hi) RandRange(&gRandomSeed, lo, hi)

static inline Vec3f Copy(const Vec3f& v) { return Vec3f(v.x, v.y, v.z); }
static inline ForceEntry* FirstUsed() { return (ForceEntry*)gWindMgr.used.head; }

static inline void AtLeast(Vec3f& v, float k)
{
    if (!(v.x >= k)) v.x = k;
    if (!(v.y >= k)) v.y = k;
    if (!(v.z >= k)) v.z = k;
}
static inline void CopyTo(Vec3f& to, const Vec3f& v) { to.Set(v.x, v.y, v.z); }
// Cross of math/geom.h gives other code in WindMgr__ApplyForces.
static inline Vec3f CrossOf(const Vec3f& a, const Vec3f& b)
{
    Vec3f r;
    float x = Y(a) * Z(b) - Y(b) * Z(a);
    Self(r).Set(x, b.x * a.z - a.x * b.z, a.x * b.y - b.x * a.y);
    return r;
}

// Rotation about z, then x, then y, by angles in degrees.
static inline void SetEulerDegrees(Mtx44& m, const Vec3f& a)
{
    Mtx44 tx;
    Mtx44& x = tx;
    Mtx44 y, z, t;
    x.SetRotX(Rad(a.x));
    y.SetRotY(Rad(a.y));
    z.SetRotZ(Rad(a.z));
    t.Mul(x, y);
    m.Mul(z, t);
}

// `to` is const only so that it can be a temporary (see WindMgr__TransformForces).
static inline Vec3f SetRotated(const Vec3f& to, const Vec3f& v, const Mtx44& m)
{
    Vec3f& r = (Vec3f&)to;
    r.x = v.x * m.m[0][0] + v.y * m.m[1][0] + v.z * m.m[2][0];
    r.y = v.x * m.m[0][1] + v.y * m.m[1][1] + v.z * m.m[2][1];
    r.z = v.x * m.m[0][2] + v.y * m.m[1][2] + v.z * m.m[2][2];
    return r;
}

// Makes a pool for `count` forces; without any there is no pool.
extern "C" int WindMgr__Initialize(int count)
{
    memset(&gWindMgr, 0, sizeof(WindMgr));
    gWindMgr.nextGroup = kFirstGroup;
    gWindMgr.groupsWrapped = 0;
    if (count == 0) return 1;
    gWindMgr.count = count;
    gWindMgr.entries = (ForceEntry*)MemAlloc(count * sizeof(ForceEntry), 8);
    SList__Init(&gWindMgr.free, kForceNextOffset);
    SList__LinkArray(&gWindMgr.free, gWindMgr.entries, gWindMgr.count, sizeof(ForceEntry));
    SList__Init(&gWindMgr.used, kForceNextOffset);
    gWindMgr.active = (ForceEntry**)MemAlloc(gWindMgr.count * sizeof(ForceEntry*), 8);
    ForceEntry* force = gWindMgr.entries;
    for (int i = 0; i < gWindMgr.count; i++, force++) {
        force->unk_00 = 2;
        force->type = kForcePoint;
        force->flags = 0;
        force->id = 0;
    }
    return 1;
}

extern "C" void WindMgr__Reset()
{
    WindMgr__FreeAll();
    ForceEntry* force = (ForceEntry*)gWindMgr.free.head;
    WindMgr* mgr = &gWindMgr;
    mgr->nextGroup = kFirstGroup;
    mgr->wind = 0;
    mgr->groupsWrapped = 0;
    for (; force; force = force->next) force->id = 0;
}

extern "C" void WindMgr__Shutdown()
{
    WindMgr__FreeAll();
    WindMgr* mgr = &gWindMgr;
    if (mgr->entries) MemFree(mgr->entries);
    if (mgr->active) MemFree(mgr->active);
    memset(mgr, 0, sizeof(WindMgr));
}

// Takes a record from the pool and gives it an id, which is never 0. Returns 0 if all are in use.
extern "C" ForceEntry* WindMgr__AllocEntry(U16 group)
{
    ForceEntry* force = (ForceEntry*)SList__PopFront(&gWindMgr.free);
    if (!force) return 0;
    force->index = force - gWindMgr.entries;
    force->serial = gWindMgr.nextSerial++;
    if (force->id == 0) force->serial = gWindMgr.nextSerial++;
    SList__PushFront(&gWindMgr.used, force);
    force->group = group;
    force->flags = kForceEnabled;
    return force;
}

// Frees all forces.
extern "C" void WindMgr__FreeAll()
{
    while (gWindMgr.used.head) WindMgr__FreeEntry(FirstUsed());
}

extern "C" void WindMgr__FreeGroup(int group)
{
    ForceEntry* next = FirstUsed();
    while (next) {
        ForceEntry* force = next;
        next = next->next;
        if (force->group == group) WindMgr__FreeEntry(force);
    }
}

// Next group number that no force has.
extern "C" U16 WindMgr__AllocateGroupId()
{
    WindMgr* mgr = &gWindMgr;
    if (mgr->nextGroup > kLastGroup) {
        mgr->groupsWrapped = 1;
        mgr->nextGroup = kFirstGroup;
    }
    while (WindMgr__IsGroupIdInUse(gWindMgr.nextGroup)) gWindMgr.nextGroup++;
    return gWindMgr.nextGroup++;
}

extern "C" int WindMgr__IsGroupIdInUse(int group)
{
    for (ForceEntry* force = FirstUsed(); force; force = force->next)
        if (force->group == group) return 1;
    return 0;
}

// Applies the forces of the work list that match the mask to something at `pos` with the velocity `vel`.
// A force field changes the position instead.
extern "C" void WindMgr__ApplyForces(Vec3f* pos, Vec3f* vel, int mask)
{
    Vec3f at = *pos;
    float dt = gTime.dt;
    for (int i = 0; i < gWindMgr.activeCount; i++) {
        ForceEntry* entry = gWindMgr.active[i];
        if (!(entry->flags & mask)) continue;
        Vec3f offset;
        float distance, factor;         // distance is squared where it is compared with radiusSq
        switch (entry->type) {
        case kForcePoint: {
            PointForce* force = (PointForce*)entry;
            offset = at - Copy(force->pos);
            distance = offset.Length();
            if (force->effects & kPoint_Radial) {
                Vec3f scale = Copy(force->force) * (1.0f / distance);
                AtLeast(scale, -0.9f);
                offset = offset * scale;
            } else
                offset = Copy(force->force) * (1.0f / distance);
            *vel += offset;
            break;
        }
        case kForceGlobalWind: {
            GlobalWind* force = (GlobalWind*)entry;
            *vel += Copy(force->swing.vel) * dt;
            break;
        }
        case kForceVortexWind: {
            VortexWind* force = (VortexWind*)entry;
            offset.Set(at.x - force->pos.x, 0.0f, Z(at) - force->pos.z);
            distance = offset.Length();
            if (!(Abs(force->radius - distance) >= force->range)) {
                Vec3f along;
                along = CrossOf(offset, kUpVector);
                factor = 1.0f / along.Length();
                along *= factor;
                factor = force->amplitude * (force->range - distance) / force->range;
                along *= factor;
                *vel += along * dt;
            }
            break;
        }
        case kForceWindGust: {
            WindGust* force = (WindGust*)entry;
            if (force->delayLeft != 0.0f) break;
            offset = at - Copy(force->pos);
            distance = LenSq(offset);
            if (!(distance >= force->radiusSq)) {
                if (force->effects & kGust_PerFrame) factor = 1.0f;
                else {
                    factor = force->radius / sqrtf(distance);
                    factor = factor * dt;
                }
                *vel += Copy(force->force) * factor;
            }
            break;
        }
        case kForceLift: {
            LiftForce* force = (LiftForce*)entry;
            if (!(Y(at) <= Y(force->pos)) && !(Y(at) >= Y(force->pos) + force->height)) {
                Vec3f away = at - Copy(force->pos);
                if (!(away.x * away.x + away.z * away.z >= force->radiusSq)) vel->y += force->height * dt;
            }
            break;
        }
        case kForceField: {
            ForceField* force = (ForceField*)entry;
            offset = at - Copy(force->pos);
            distance = LenSq(offset);
            if (!(distance >= force->radiusSq)) {
                if (Near(distance, 0.0f, 1e-7f)) break;
                factor = force->radius / sqrtf(distance);
                *pos = Copy(force->pos) + offset * factor;
            }
            break;
        }
        case kForceRipple: {
            RippleForce* force = (RippleForce*)entry;
            offset.x = at.x - force->pos.x;
            offset.y = Y(at) - force->pos.y;
            distance = Abs(force->radius - sqrtf(offset.x * offset.x + offset.y * offset.y));
            if (!(distance >= force->range)) vel->z += force->amplitude * (force->range - distance) / force->range;
            break;
        }
        case kForcePointMultiplier: {
            PointMultiplier* force = (PointMultiplier*)entry;
            offset = at - Copy(force->pos);
            distance = LenSq(at);           // not of offset: the distance is that from the origin
            if (!(distance >= force->radiusSq)) *vel *= sqrtf(distance) / force->radius * force->scale + force->base;
            break;
        }
        case kForcePointRotate: {
            PointRotate* force = (PointRotate*)entry;
            offset = at - Copy(force->pos);
            distance = LenSq(offset);
            if (!(distance >= force->radiusSq)) {
                Vec3f turned;
                turned = force->rot->mtx.Transform(*vel);
                distance = sqrtf(distance) / force->radius;
                *vel = turned + (*vel - turned) * distance;
            }
            break;
        }
        }
    }
}

// Dropped by the linker of the original, which kept its constants. The code is a guess.
extern "C" unsigned WindMgr__Dropped1(const Vec3f* pos, const Vec3f* vel, float lifetime, U16 group)
{
    WindGust* force = (WindGust*)WindMgr__AllocEntry(group);
    if (!force) return 0;
    force->localPos = *pos;
    if (vel->x != 0.0f || vel->y != 0.0f || vel->z != 0.0f) force->effects |= kForce_Moves;
    return force->id;
}

// Makes a global wind, whose strength swings between `min` and `max` if sinAngleInc is not 0. Returns its id, or 0.
extern "C" unsigned GlobalWind__Spawn(const Vec3f* dir, float strength, float sinAngle, float sinAngleInc, float min, float max,
                                      float damping, float lifetime, int flags, U8 effects, U16 group)
{
    GlobalWind* force = (GlobalWind*)WindMgr__AllocEntry(group);
    if (force == 0) return 0;
    force->type = kForceGlobalWind;
    force->flags = flags | (force->flags | kForceDefaultFlags);
    force->swing.dir = *dir;
    force->swing.strength = strength;
    force->swing.sinAngle = sinAngle;
    force->swing.middle = (min + max) * 0.5f;
    force->swing.amplitude = (max - min) * 0.5f;
    force->swing.level = 1.0f;
    force->swing.lifetime = lifetime;
    force->swing.sinAngleInc = sinAngleInc;
    force->swing.damping = damping;
    force->swing.effects = effects;
    if (sinAngleInc != 0.0f && !(min >= max)) force->swing.effects = effects | kWind_Swings;
    if (damping != 0.0f && !(force->swing.effects & kWind_FadesAtEnd)) force->swing.effects |= kWind_Fades;
    gWindMgr.wind = &force->swing;
    Wind__EvaluateGustStrength(&force->swing);
    return force->id;
}

// Makes a vortex wind. Returns its id, or 0.
extern "C" unsigned VortexWind__Spawn(const Vec3f* pos, float radius, float range, float radiusVelocity, float radiusAcceleration,
                                      float amplitude, float damping, float lifetime, int flags, U8 effects, U16 group)
{
    VortexWind* force = (VortexWind*)WindMgr__AllocEntry(group);
    if (!force) return 0;
    force->type = kForceVortexWind;
    force->flags = flags | (force->flags | kForceDefaultFlags);
    force->localPos = *pos;
    force->radius = radius;
    force->range = range;
    force->radiusVelocity = radiusVelocity;
    force->radiusAcceleration = radiusAcceleration;
    force->amplitude = amplitude;
    force->lifetime = lifetime;
    force->damping = damping;
    force->effects = effects;
    if (damping != 0.0f && !(effects & kVortex_FadesAtEnd)) force->effects = effects | kVortex_Fades;
    return force->id;
}

// Makes a wind gust. Returns its id, or 0.
extern "C" unsigned WindGust__Create(const Vec3f* pos, const Vec3f* vel, const Vec3f* acc, const Vec3f* strength, float radius, float delay,
                           float duration, float lifetime, int flags, int effects, U16 group)
{
    WindGust* force = (WindGust*)WindMgr__AllocEntry(group);
    if (!force) return 0;
    force->type = kForceWindGust;
    force->flags = flags | (force->flags | kForceDefaultFlags);
    force->localPos = *pos;
    force->vel = *vel;
    force->acc = *acc;
    force->strength = *strength;
    force->localForce = *strength;
    force->radius = radius;
    force->radiusSq = radius * radius;
    force->delay = delay;
    force->duration = duration;
    force->delayLeft = 0.0f;
    force->durationLeft = duration;
    force->lifetime = lifetime;
    force->effects = effects;
    if (vel->x != 0.0f || vel->y != 0.0f || vel->z != 0.0f) force->effects |= kForce_Moves;
    if (acc->x != 0.0f || acc->y != 0.0f || acc->z != 0.0f) force->effects |= kForce_Accelerates;
    return force->id;
}

// These were dropped by the linker of the original, which kept their constants. The code is a guess.
extern "C" unsigned WindMgr__Dropped2(const Vec3f* pos, float damping, U16 group)
{
    VortexWind* force = (VortexWind*)WindMgr__AllocEntry(group);
    if (!force) return 0;
    force->type = kForceField;
    force->localPos = *pos;
    if (damping != 0.0f) force->effects = kVortex_Fades;
    return force->id;
}
extern "C" unsigned WindMgr__Dropped3(const Vec3f* pos, float damping, U16 group)
{
    VortexWind* force = (VortexWind*)WindMgr__AllocEntry(group);
    if (!force) return 0;
    force->type = kForceRipple;
    force->localPos = *pos;
    if (damping != 0.0f) force->effects = kVortex_Fades;
    return force->id;
}
extern "C" unsigned WindMgr__Dropped4(const Vec3f* pos, float damping, U16 group)
{
    VortexWind* force = (VortexWind*)WindMgr__AllocEntry(group);
    if (!force) return 0;
    force->type = kForcePointMultiplier;
    force->localPos = *pos;
    if (damping != 0.0f) force->effects = kVortex_Fades;
    return force->id;
}

// Sets the velocity of the global wind for its present angle.
extern "C" void Wind__EvaluateGustStrength(WindSwing* wind)
{
    float speed = 1.0f;
    if (wind->effects & kWind_Swings) {
        if (wind->strength == 0.0f) {
            speed = wind->amplitude * sinf(wind->sinAngle) + wind->middle;
        } else {
            float wave = sinf(wind->sinAngle);
            float strength = wind->strength;
            wave += sinf(strength * (wind->sinAngle - strength));
            wave *= 0.5f;
            speed = wind->amplitude * wave + wind->middle;
        }
    }
    speed *= wind->level;
    wind->localVel = Copy(wind->dir) * speed;
}

// Advances every enabled force by the time of the frame and frees those that have ended.
extern "C" void WindMgr__Update()
{
    if (!gWindMgr.used.head) return;
    float dt = gTime.dt;
    gWindMgr.activeCount = 0;
    ForceEntry* next = FirstUsed();
    while (next) {
        ForceEntry* entry = next;
        next = next->next;
        if (entry->flags & kForceEnabled) {
            gWindMgr.active[gWindMgr.activeCount++] = entry;
            entry->flags |= kForcePending;
        }
    }
    for (int i = 0; i < gWindMgr.activeCount; i++) {
        ForceEntry* entry = gWindMgr.active[i];
        if (!(entry->flags & kForcePending)) continue;
        int done = 0;
        switch (entry->type) {
        case kForcePoint: {
            PointForce* force = (PointForce*)entry;
            if (force->effects & kPoint_Moves) force->localPos = Copy(force->localPos) + Copy(force->vel) * dt;
            if (force->effects & kPoint_Accelerates) force->vel = Copy(force->vel) + Copy(force->acc) * dt;
            if (force->lifetime != 0.0f) {
                force->lifetime -= dt;
                if (force->lifetime <= 0.0f) {
                    force->lifetime = 0.0f;
                    done = 1;
                }
            }
            break;
        }
        case kForceGlobalWind: {
            GlobalWind* force = (GlobalWind*)entry;
            if (force->swing.effects & kWind_Swings) force->swing.sinAngle += force->swing.sinAngleInc * dt;
            if (force->swing.effects & kWind_Fades) {
                force->swing.level += force->swing.damping * dt;
                if (force->swing.level <= 0.0f) done = 1;
            }
            if (force->swing.lifetime != 0.0f) {
                force->swing.lifetime -= dt;
                if (force->swing.lifetime <= 0.0f) {
                    force->swing.lifetime = 0.0f;
                    if ((force->swing.effects & kWind_FadesAtEnd) && force->swing.damping != 0.0f) force->swing.effects |= kWind_Fades;
                    else done = 1;
                }
            }
            if (done && gWindMgr.wind == &force->swing) gWindMgr.wind = 0;
            else gWindMgr.wind = &force->swing;
            Wind__EvaluateGustStrength(&force->swing);
            break;
        }
        case kForceVortexWind: {
            VortexWind* force = (VortexWind*)entry;
            force->radius += force->radiusVelocity * dt;
            if (force->radius <= 0.0f) done = 1;
            if (force->radiusAcceleration != 0.0f) {
                force->radiusVelocity += force->radiusAcceleration * dt;
                if (!(force->radiusVelocity >= 0.0f)) {
                    force->radiusVelocity = 0.0f;
                    force->radiusAcceleration = 0.0f;
                    if (force->damping <= 0.0f) force->damping = 0.1f;
                }
            }
            if (force->effects & kVortex_Fades) {
                force->amplitude += force->damping * dt;
                if (force->amplitude <= 0.0f) done = 1;
            }
            if (force->lifetime != 0.0f) {
                force->lifetime -= dt;
                if (force->lifetime <= 0.0f) {
                    force->lifetime = 0.0f;
                    if ((force->effects & kVortex_FadesAtEnd) && force->damping != 0.0f) force->effects |= kVortex_Fades;
                    else done = 1;
                }
            }
            break;
        }
        case kForceWindGust: {
            WindGust* force = (WindGust*)entry;
            if (force->effects & kForce_Moves) force->localPos = Copy(force->localPos) + Copy(force->vel) * dt;
            if (force->effects & kForce_Accelerates) force->vel = Copy(force->vel) + Copy(force->acc) * dt;
            if (gDrawForces) {
                Vec3f center;
                CopyTo(center, force->localPos);
                DebugDraw__Sphere_801BDB9C(center, kDebugWhite, force->radius);
            }
            // The gust waits for delayLeft, then blows for durationLeft. Every wait and every blow is varied by a quarter.
            if (force->delayLeft != 0.0f) {
                force->delayLeft -= dt;
                if (force->delayLeft <= 0.0f) {
                    force->delayLeft = 0.0f;
                    float k = RANDOM(0.75f, 1.25f);
                    force->localForce = Copy(force->strength) * k;
                    force->durationLeft = force->duration * RANDOM(0.75f, 1.25f);
                }
            } else if (force->durationLeft != 0.0f) {
                force->durationLeft -= dt;
                if (force->durationLeft <= 0.0f) {
                    force->durationLeft = 0.0f;
                    force->delayLeft = force->delay * RANDOM(0.75f, 1.25f);
                }
            }
            if (force->lifetime != 0.0f) {
                force->lifetime -= dt;
                if (force->lifetime <= 0.0f) done = 1;
            }
            break;
        }
        case kForceLift:
            break;
        case kForceField: {
            ForceField* force = (ForceField*)entry;
            if (gDrawForces) DebugDraw__Sphere_801BDB9C(*force->center, kDebugWhite, force->radius);
            if (force->lifetime != 0.0f) {
                force->lifetime -= dt;
                if (force->lifetime <= 0.0f) {
                    force->lifetime = 0.0f;
                    done = 1;
                }
            }
            break;
        }
        case kForceRipple: {
            RippleForce* force = (RippleForce*)entry;
            force->radius += force->radiusVelocity * dt;
            if (force->radiusAcceleration != 0.0f) {
                force->radiusVelocity += force->radiusAcceleration * dt;
                if (!(force->radiusVelocity >= 0.0f)) {
                    force->radiusVelocity = 0.0f;
                    force->radiusAcceleration = 0.0f;
                    if (force->damping <= 0.0f) force->damping = 0.1f;
                }
            }
            if (force->effects & kRipple_Fades) {
                if (force->effects & kRipple_Negative) force->amplitude = -force->amplitude;
                force->amplitude += force->damping * dt;
                if (force->amplitude <= 0.0f) done = 1;
                if (force->effects & kRipple_Negative) force->amplitude = -force->amplitude;
            }
            if (force->lifetime != 0.0f) {
                force->lifetime -= dt;
                if (force->lifetime <= 0.0f) {
                    force->lifetime = 0.0f;
                    if ((force->effects & kRipple_FadesAtEnd) && force->damping != 0.0f) force->effects |= kRipple_Fades;
                    else done = 1;
                }
            }
            break;
        }
        case kForcePointMultiplier: {
            PointMultiplier* force = (PointMultiplier*)entry;
            if (force->effects & kForce_Moves) force->localPos = Copy(force->localPos) + Copy(force->vel) * dt;
            if (force->effects & kForce_Accelerates) force->vel = Copy(force->vel) + Copy(force->acc) * dt;
            if (force->lifetime != 0.0f) {
                force->lifetime -= dt;
                if (force->lifetime <= 0.0f) {
                    force->lifetime = 0.0f;
                    done = 1;
                }
            }
            break;
        }
        case kForcePointRotate: {
            PointRotate* force = (PointRotate*)entry;
            if (force->effects & kForce_Moves) force->localPos = Copy(force->localPos) + Copy(force->vel) * dt;
            if (force->effects & kForce_Accelerates) force->vel = Copy(force->vel) + Copy(force->acc) * dt;
            if (force->lifetime != 0.0f) {
                force->lifetime -= dt;
                if (force->lifetime <= 0.0f) {
                    force->lifetime = 0.0f;
                    done = 1;
                }
            }
            Vec3f angles;
            CopyTo(angles, force->angles);
            SetEulerDegrees(force->localRot->mtx, angles);
            break;
        }
        }
        if (done) WindMgr__FreeEntry(entry);
    }
}

// Puts the enabled forces that match the mask into the work list. Returns how many there are.
extern "C" int WindMgr__CollectActive(int, unsigned mask)
{
    gWindMgr.activeCount = 0;
    ForceEntry* next = FirstUsed();
    while (next) {
        ForceEntry* force = next;
        next = next->next;
        U16 flags = force->flags;
        if ((flags & kForceEnabled) && (flags & mask)) gWindMgr.active[gWindMgr.activeCount++] = force;
    }
    return gWindMgr.activeCount;
}

// Moves the enabled forces from local to world space. Without a matrix, and for forces that are in world space, both are the same.
// The rotated velocity of a global wind and the rotated force of the others go into a copy and are lost.
extern "C" void WindMgr__TransformForces(const Mtx44* world, const Mtx44* rot)
{
    ForceEntry* next = FirstUsed();
    while (next) {
        ForceEntry* entry = next;
        next = next->next;
        unsigned flags = entry->flags;
        if (!(flags & kForceEnabled)) continue;
        switch (entry->type) {
        case kForcePoint: {
            PointForce* force = (PointForce*)entry;
            if (!world || (flags & kForceWorldSpace)) {
                force->pos = force->localPos;
                force->force = force->localForce;
            } else {
                force->pos = world->Transform(Copy(force->localPos));
                if (force->effects & kPoint_Radial) force->force = force->localForce;
                else SetRotated(Copy(force->force), Copy(force->localForce), *world);
            }
            break;
        }
        case kForceGlobalWind: {
            GlobalWind* force = (GlobalWind*)entry;
            if (!world || (flags & kForceWorldSpace)) force->swing.vel = force->swing.localVel;
            else SetRotated(Copy(force->swing.vel), Copy(force->swing.localVel), *world);
            break;
        }
        case kForceVortexWind:
        case kForceRipple: {
            VortexWind* force = (VortexWind*)entry;
            if (!world || (flags & kForceWorldSpace)) force->pos = force->localPos;
            else force->pos = world->Transform(Copy(force->localPos));
            break;
        }
        case kForceWindGust: {
            WindGust* force = (WindGust*)entry;
            if (!world || (flags & kForceWorldSpace)) {
                force->pos = force->localPos;
                force->force = force->localForce;
            } else {
                force->pos = world->Transform(Copy(force->localPos));
                SetRotated(Copy(force->force), Copy(force->localForce), *world);
            }
            break;
        }
        case kForceLift:
            break;
        case kForceField: {
            ForceField* force = (ForceField*)entry;
            if (!world || (flags & kForceWorldSpace)) force->pos = *force->center;
            else force->pos = world->Transform(*force->center);
            break;
        }
        case kForcePointMultiplier: {
            PointMultiplier* force = (PointMultiplier*)entry;
            if (!world || (flags & kForceWorldSpace)) force->pos = force->localPos;
            else force->pos = world->Transform(Copy(force->localPos));
            break;
        }
        case kForcePointRotate: {
            PointRotate* force = (PointRotate*)entry;
            if (!world || (flags & kForceWorldSpace)) {
                force->pos = force->localPos;
                memcpy(&force->rot->mtx, &force->localRot->mtx, sizeof(Mtx44));
            } else {
                force->pos = world->Transform(Copy(force->localPos));
                force->rot->mtx.Mul(force->localRot->mtx, *rot);
            }
            break;
        }
        }
    }
}

// Velocity of the last global wind, 0 if there is none.
extern "C" Vec3f* WindMgr__GetWindVelocity()
{
    WindSwing* wind = gWindMgr.wind;
    if (wind) return &wind->localVel;
    return 0;
}

// Direction of the last global wind, 0 if there is none.
extern "C" Vec3f* WindMgr__GetWindDirection()
{
    WindSwing* wind = gWindMgr.wind;
    if (wind) return &wind->dir;
    return 0;
}

extern "C" void WindMgr__FreeEntry(Force* force)
{
    if (force->type == kForcePointRotate) {
        PointRotate* rotate = (PointRotate*)force;
        if (rotate->localRot) {
            MatrixPool__Free(rotate->localRot);
            rotate->localRot = 0;
        }
        if (rotate->rot) {
            MatrixPool__Free(rotate->rot);
            rotate->rot = 0;
        }
    }
    force->id = 0;
    force->flags = 0;
    SList__Remove(&gWindMgr.used, force);
    SList__PushFront(&gWindMgr.free, force);
}

// Frees the force with this id if it still exists.
extern "C" void WindMgr__FreeByHandle(unsigned id)
{
    ForceEntry* force = gWindMgr.Get(id);
    if (force->id == id) WindMgr__FreeEntry(force);
}

extern "C" void WindMgr__SetEnabledByHandle(unsigned id, int on)
{
    ForceEntry* force = gWindMgr.Get(id);
    if (force->id != id) return;
    if (on) force->flags = force->flags | kForceEnabled;
    else force->flags = force->flags & ~kForceEnabled;
}

// Makes a wind gust without acceleration, in no group.
extern "C" unsigned WindGust__Spawn(const Vec3f* pos, const Vec3f* vel, const Vec3f* strength, int effects, float radius, float delay,
                               float duration, float lifetime)
{
    Vec3f acc;
    ZeroVec(acc);
    return WindGust__Create(pos, vel, &acc, strength, radius, delay, duration, lifetime, 0, effects, 0);
}
