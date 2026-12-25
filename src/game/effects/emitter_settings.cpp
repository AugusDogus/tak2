// Emitters that are running: setters for their values, box emitters, and the spawning of the particles of an effect.
#define OWNS_80294C84
#include "game/functions.h"
#include "game/particle.h"

extern "C" {
extern Vec3f lbl_803D613C;      // zero
extern S32 lbl_80406058;        // random state
// Particle__Spawn with the types of its parameters: spawns one particle.
unsigned SpawnParticle(int library, Vec3f* pos, Vec3f* dir, F32* speed, Vec3f* vel, unsigned flags, float age, float size,
                       float alpha, float color, float delay, ParticleDef* def, int view, Mtx44* mtx, Vec3f* target,
                       ParticlePlanes* planes, Path* path, Emitter* box) asm("Particle__Spawn");
float Emitter__FillBox(Emitter* e, int view, Aabb* box, float carry);
}

// The functions that take the id of an emitter do nothing and return 0 if it no longer exists.

// The size of the particles and its variance (255 for the whole size).
extern "C" int Emitter__SetScale(unsigned id, int variance, float size)
{
    Emitter* e = gParticleSystem.GetEmitter(id);
    if (e->id != id) return 0;
    e->size = size;
    e->sizeVar = variance;
    return 1;
}

extern "C" int Emitter__SetWorldPosition(unsigned id, Vec3f* pos)
{
    Emitter* e = gParticleSystem.GetEmitter(id);
    if (e->id != id) return 0;
    e->pos = *pos;
    e->anchor = &e->pos;
    return 1;
}

// The place of an emitter, zero if it no longer exists.
extern "C" Vec3f Emitter__GetWorldPosition(unsigned id)
{
    Emitter* e = gParticleSystem.GetEmitter(id);
    if (e->id != id) return lbl_803D613C;
    return *e->anchor;
}

// Seconds that the emitter has left.
extern "C" int Emitter__SetLife(unsigned id, float life)
{
    Emitter* e = gParticleSystem.GetEmitter(id);
    if (e->id != id) return 0;
    e->life = life;
    return 1;
}

static inline void SetEjectVelocity(Emitter* e, const Vec3f& vel)
{
    e->aim = (Vec3f*)0xfafafafa;    // only has to be set: without kEmitterLiveDir dir and speed are used
    e->speed = vel.Length();
    e->dir = vel;
    NormFast(e->dir);
}
// Direction and speed of the particles.
extern "C" int Emitter__SetEjectVelocity(unsigned id, Vec3f* vel)
{
    Emitter* e = gParticleSystem.GetEmitter(id);
    if (e->id != id) return 0;
    SetEjectVelocity(e, *vel);
    return 1;
}

// Lets the emitter run while the particle system is suspended.
extern "C" int Emitter__SetAlwaysActive(unsigned id)
{
    Emitter* e = gParticleSystem.GetEmitter(id);
    if (e->id != id) return 0;
    e->flags |= kEmitterAlways;
    return 1;
}

// The path that the particles follow.
extern "C" int Emitter__SetPath(unsigned id, Path* path)
{
    Emitter* e = gParticleSystem.GetEmitter(id);
    if (e->id != id) return 0;
    e->path = path;
    return 1;
}

// Distances from the camera within which the emitter runs at its full rate and beyond which it stops. The value 1000
// stands for no limit and leaves the old one.
extern "C" int Emitter__SetDistances(unsigned id, float nearDist, float farDist)
{
    Emitter* e = gParticleSystem.GetEmitter(id);
    if (e->id != id) return 0;
    if (Abs(nearDist - 1000.0f) < 0.5f) nearDist = 1000.0f;
    if (Abs(farDist - 1000.0f) < 0.5f) farDist = 1000.0f;
    if (nearDist != 1000.0f) e->nearDist = Min(nearDist, 1000.0f);
    if (farDist != 1000.0f) e->farDist = Min(farDist, 1000.0f);
    return 1;
}

inline bool operator==(const Vec3f& a, const Vec3f& b) { return a.x == b.x && a.y == b.y && a.z == b.z; }

// Keeps the box around the anchor of a kEmitterBox filled. When the anchor has moved, only the parts of the box that are
// new are filled; the fraction of a particle that is left over is kept for each axis.
extern "C" void Emitter__UpdateBox(Emitter* e, int view)
{
    if (*e->anchor == e->boxPos) return;
    Vec3f extent(e->boxSize, e->boxSize, e->boxSize);
    Aabb now;
    e->flags |= kEmitterBoxMoved;
    now.hi = *e->anchor + extent;
    now.lo = *e->anchor - extent;
    now.hi.y = Min(e->boxMaxY, now.hi.y);
    now.lo.y = Min(e->boxMaxY, now.lo.y);
    if (e->flags & kEmitterFillBox) {
        Emitter__FillBox(e, view, &now, 0.0f);
        e->flags &= ~kEmitterFillBox;
        ZeroVec(e->boxCarry);
    } else {
        Aabb rest = now;
        if (Y(now.hi) > Y(e->box.hi)) {
            Aabb part = rest;
            part.lo.y = Max(part.lo.y, Y(e->box.hi));
            SetY(e->boxCarry, Emitter__FillBox(e, view, &part, Y(e->boxCarry)));
            rest.hi.y = Y(e->box.hi);
        }
        if (Y(now.lo) < Y(e->box.lo)) {
            Aabb part = rest;
            part.hi.y = Min(part.hi.y, Y(e->box.lo));
            SetY(e->boxCarry, Emitter__FillBox(e, view, &part, Y(e->boxCarry)));
            rest.lo.y = Y(e->box.lo);
        }
        if (now.hi.x > e->box.hi.x) {
            Aabb part = rest;
            part.lo.x = Max(part.lo.x, e->box.hi.x);
            e->boxCarry.x = Emitter__FillBox(e, view, &part, e->boxCarry.x);
            rest.hi.x = e->box.hi.x;
        }
        if (now.lo.x < e->box.lo.x) {
            Aabb part = rest;
            part.hi.x = Min(e->box.lo.x, part.hi.x);
            e->boxCarry.x = Emitter__FillBox(e, view, &part, e->boxCarry.x);
            rest.lo.x = e->box.lo.x;
        }
        if (Z(now.hi) > Z(e->box.hi)) {
            Aabb part = rest;
            part.lo.z = Max(Z(e->box.hi), part.lo.z);
            SetZ(e->boxCarry, Emitter__FillBox(e, view, &part, Z(e->boxCarry)));
            rest.hi.z = Z(e->box.hi);
        }
        if (Z(now.lo) < Z(e->box.lo)) {
            Aabb part = rest;
            part.hi.z = Min(Z(e->box.lo), part.hi.z);
            SetZ(e->boxCarry, Emitter__FillBox(e, view, &part, Z(e->boxCarry)));
            rest.lo.z = Z(e->box.lo);
        }
    }
    e->box = now;
    e->boxPos = *e->anchor;
}

static inline float Volume(const Vec3f& lo, const Vec3f& hi) { return (hi.x - lo.x) * (hi.y - lo.y) * (hi.z - lo.z); }
static inline float Random(float range) { return Rand__FloatMax(&lbl_80406058, range); }

// Spawns effects at random places in a box, one for each 10 * baseInterval of its volume. `carry` is the fraction left over
// from the last call; returns the new one.
extern "C" float Emitter__FillBox(Emitter* e, int view, Aabb* box, float carry)
{
    float volume = Volume(box->lo, box->hi);
    if (Abs(volume) < 1e-7f) return carry;
    Vec3f size = box->hi - box->lo;
    float count = volume * (1.0f / e->baseInterval) * 0.1f + carry;
    while (count >= 1.0f) {
        count -= 1.0f;
        // The corner of the box is overwritten here, so the place is not moved to the box.
        Vec3f pos = box->lo;
        pos.Set(Random(1.0f), Random(1.0f), Random(1.0f));
        pos = pos * size;
        int flags = kParticleInBox;
        if (e->flags & kEmitterRealTime) flags = kParticleInBox | kParticleRealTime;
        ParticleMgr__QueueSpawnRequest(e->library, e->effect, &pos, 0, 0, 0, 0.0f, e->size, 1.0f, e->sizeVar, flags, 1.0f, view, 0, 0, (int)e);
    }
    return count;
}

// Sets the volume per effect of a kEmitterBox and starts it again with an empty box.
extern "C" void Emitter__FreeParticles(Emitter* e, float interval)
{
    if (interval == e->baseInterval) return;
    Particle* next = (Particle*)gParticleSystem.active[e->library].head;
    while (next) {
        Particle* p = next;
        next = p->next;
        if (p->emitter == e) Particle__FreeEntry(p);
    }
    e->baseInterval = interval;
    e->flags |= kEmitterFillBox;
    e->boxPos.x = 3.39e38f;     // the anchor is never here
}

// Spawns the particles of a requested effect. Those of one item are spread over its duration.
extern "C" int ParticleMgr__SpawnRequest(ParticleSpawnRequest* r)
{
    ParticleEffectDef* def = (ParticleEffectDef*)dblGetItem(gParticleSystem.effectDefs[r->library], r->effect);
    ParticleEffectDef::Item* item = def->items;
    for (int i = 0; i < def->count; i++, item++) {
        float delay = item->delay;
        float step = item->duration / (float)item->count;
        int count = item->count;
        for (int k = 0; k < count; k++) {
            if (!(item->flags & 2)) {
                SpawnParticle(r->library, r->pos, r->dir, r->speed, r->vel, r->flags, r->age, r->size, r->alpha, r->color,
                              delay, item->particle, r->view, r->mtx, r->target, r->planes, r->path, r->box);
                delay += step;
            }
        }
    }
    return 1;
}
