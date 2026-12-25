// Particle emitters: creating them from a definition, switching them on and off, and the update that spawns their particles.
#define OWNS_8028E8C8
#include "game/functions.h"
#include "game/camera.h"
#include "game/particle.h"
#include "game/path.h"

// EmitterDef::flags
enum {
    kEmitterDefVarySize = 0x1,          // for each particle, otherwise once for the emitter
    kEmitterDefVaryInterval = 0x2,
    kEmitterDefNeedsSpeed = 0x4
};

const float kNoInterval = 100.0f;       // Emitter::interval of an emitter that emits nothing
const float kNoNearDist = 1000.0f;      // Emitter::nearDist when the distance to the camera does not count

extern "C" {
extern const F32 kTwoPi asm("lbl_80406F6C");
extern S32 lbl_80406058;                // random seed
extern Sphere lbl_803D616C;             // for visibility tests
extern Mtx33 lbl_803D60B8;              // rotation by 90 degrees about y

void ParticleMgr__SetNextEffectMatrix(Mtx44* mtx);
void ParticleMgr__SetNextEffectTarget(Vec3f* target);
float Particle__RandomizeFloat(float base, int var);
Vec3f* Particle__GetOrbitPosition(Particle* p);
int Emitter__CreateFromDef(int library, int index, Vec3f* anchor, Vec3f* vel, Vec3f* aim, int liveDir, Vec3f* axis, int ownPos, int group, int view);
int Emitter__SetSpinParams(unsigned id, float radius, float speed, Vec3f* axis);
int Emitter__Activate(unsigned id);
int Emitter__IsLocked(unsigned id);
int Emitter__SetEmitRate(unsigned id, float interval, int keepBase);
void Emitter__ResetEmissionState(Emitter* e);
int ParticleEmitter__Kill(unsigned id);
int FindEmitterDef(const char* name, S32* library, S32* index) asm("ParticleMgr__FindEmitter");
void SpawnParticles(int library, int effect, const Vec3f* pos, const Vec3f* dir, const F32* speed, const Vec3f* vel, float age,
                    float size, float alpha, int sizeVar, int flags, float color, int view, ParticlePlanes* planes, Path* path,
                    Emitter* box) asm("ParticleMgr__QueueSpawnRequest");
}

static inline bool IsNanOrInf(float f) { return (*(unsigned*)&f & 0x7F800000) == 0x7F800000; }
// Returns the result by value as well; the unused copy is in the original.
static inline Vec3f Rotate(Vec3f& v, const Mtx44& m)
{
    v.Set(v.x * m.m[0][0] + v.y * m.m[1][0] + v.z * m.m[2][0],
          v.x * m.m[0][1] + v.y * m.m[1][1] + v.z * m.m[2][1],
          v.x * m.m[0][2] + v.y * m.m[1][2] + v.z * m.m[2][2]);
    return v;
}

// Creates an emitter and returns its id, or 0. anchor, vel and aim are read in each frame, unless ownPos or liveDir say otherwise.
// view is the only view that shows it, or -1.
extern "C" int Emitter__Create(int library, unsigned type, int effect, Vec3f* anchor, Vec3f* vel, float velScale, Vec3f* aim, float accScale,
                           int liveDir, float interval, int intervalVar, float size, float distInterval, float radius, float life,
                           float nearDist, int sizeVar, int ownPos, U16 group, int view, float farDist, float boxSize,
                           float fadeStart, float fadeNear, float scaleNear, float fadeFar, float scaleFar)
{
    Mtx44* mtx = gParticleSystem.emitterExtra.mtx;
    gParticleSystem.emitterExtra.mtx = 0;
    Vec3f* target = gParticleSystem.emitterExtra.target;
    gParticleSystem.emitterExtra.target = 0;
    Emitter* e = (Emitter*)Emitter__AllocEntry(group);
    if (!e) return 0;
    e->library = library;
    e->flags = (e->flags & ~kEmitterTypeMask) | (U16)type | kEmitterRestart;
    if (view != -1) e->flags |= kEmitterView0 << view;
    e->effect = effect;
    e->anchor = anchor;
    e->interval = interval;
    e->timer = Rand__FloatMax(&lbl_80406058, interval);
    e->distInterval = distInterval;
    e->radius = radius;
    e->baseInterval = interval;
    e->intervalVar = intervalVar;
    e->size = size;
    e->sizeVar = sizeVar;
    e->ownAlpha = 1.0f;
    e->alpha = &e->ownAlpha;
    e->ownColor = 1.0f;
    e->color = &e->ownColor;
    e->mtx = mtx;
    e->target = target;
    e->life = life;
    e->farDist = farDist;
    e->planes = 0;
    e->path = 0;
    e->nearDist = nearDist;
    if (!(nearDist < 999.0f)) e->nearDist = kNoNearDist;
    e->boxSize = boxSize;
    e->boxMaxY = 3.39e38f;
    e->fadeStart = fadeStart;
    e->fadeNear = fadeNear;
    e->scaleNear = scaleNear;
    e->fadeFar = fadeFar;
    e->scaleFar = scaleFar;
    Emitter__Activate(e->id);
    e->aim = 0;
    e->vel = 0;
    switch (type) {
    case kEmitterPoint:
    case kEmitterOrbit:
    case kEmitterFade:
        if (aim) {
            e->aim = aim;
            if (liveDir) {
                e->flags |= kEmitterLiveDir;
            } else {
                e->speed = aim->Length();
                e->dir = *aim;
                e->dir.Normalize();
            }
        }
        if (vel) {
            e->vel = vel;
            e->velScale = 0.0f;
            e->accScale = accScale;
        }
        break;
    case kEmitterOrbit4:
        e->vel = vel;
        e->velScale = velScale;
        e->accScale = accScale;
        break;
    case kEmitterWake:
    case kEmitterWakePair:
        e->vel = vel;
        e->velScale = velScale;
        e->accScale = accScale;
        e->flags |= kEmitterNeedsSpeed;
        break;
    case kEmitterBox:
        ownPos = 0;
        e->boxPos.x = 3.39e38f;
        e->accScale = 0.0f;
        e->velScale = 0.0f;
        e->flags |= kEmitterFillBox;
        break;
    }
    if (ownPos) {
        e->pos = *e->anchor;
        e->anchor = &e->pos;
        e->flags |= kEmitterOwnPos;
        e->vel = 0;
        e->distInterval = 0.0f;
        e->velScale = 0.0f;
        e->accScale = 0.0f;
        e->flags &= ~kEmitterNeedsSpeed;
    }
    return e->id;
}

// Creates the emitter with the given name in the libraries; the other arguments and the result are those of Emitter__CreateFromDef.
extern "C" int ParticleEmitter__Create(const char* name, Vec3f* anchor, Vec3f* vel, Vec3f* aim, int liveDir, Vec3f* axis, int ownPos,
                                      int group, int view)
{
    S32 library;
    S32 index;
    int id;
    if (FindEmitterDef(name, &library, &index)) id = Emitter__CreateFromDef(library, index, anchor, vel, aim, liveDir, axis, ownPos, group, view);
    else id = 0;
    return id;
}

static inline float UnpackS16(float max) { return max * (1.0f / 32767.0f); }

// Creates an emitter from its definition in a library and returns its id, or 0. axis is that of the orbit, 0 for y.
extern "C" int Emitter__CreateFromDef(int library, int index, Vec3f* anchor, Vec3f* vel, Vec3f* aim, int liveDir, Vec3f* axis, int ownPos,
                           int groupArg, int view)
{
    U16 group = groupArg;
    if (!gParticleSystem.emitterDefs) return 0;     // never
    EmitterDef* def = (EmitterDef*)dblGetItem(gParticleSystem.emitterDefs[library], index);
    float life = Particle__RandomizeFloat((float)def->life * (30.0f / 255.0f), def->lifeVar);
    float interval = (float)def->interval * (100.0f / 65535.0f);
    int intervalVar = def->intervalVar;
    if (!(def->flags & kEmitterDefVaryInterval)) {
        interval = Particle__RandomizeFloat(interval, intervalVar);
        intervalVar = 0;
    }
    if (def->size == 0) return 0;
    float size = (float)def->size * (10.0f / 255.0f);
    int sizeVar = def->sizeVar;
    if ((def->flags & kEmitterDefVarySize) == 0) {
        size = Particle__RandomizeFloat(size, sizeVar);
        sizeVar = 0;
    }
    int id = Emitter__Create(library, def->type, def->effect, anchor, vel, (float)def->velScale * 0.01f, aim, (float)def->accScale * 0.01f,
                         liveDir, interval, intervalVar, size, (float)def->distInterval * (10.0f / 255.0f),
                         (float)def->radius * (1000.0f / 65535.0f), life, (float)def->nearDist * (1000.0f / 65535.0f), sizeVar, ownPos,
                         group, view, (float)def->farDist * (1000.0f / 65535.0f), (float)def->boxSize * (10.0f / 255.0f),
                         (float)def->fadeStart * (1000.0f / 65535.0f), (float)def->fadeNear * (1000.0f / 65535.0f),
                         (float)def->scaleNear * (10.0f / 255.0f), (float)def->fadeFar * (1000.0f / 65535.0f),
                         (float)def->scaleFar * (10.0f / 255.0f));
    if (!id) return 0;
    Emitter* e = gParticleSystem.GetEmitter(id);
    if (e->vel && (def->flags & kEmitterDefNeedsSpeed)) e->flags |= kEmitterNeedsSpeed;
    if (def->type == kEmitterOrbit || def->type == kEmitterOrbit4)
        Emitter__SetSpinParams(id, (float)def->orbitRadius * (50.0f / 255.0f), (float)def->orbitSpeed * UnpackS16(Rad(10000.0f)), axis);
    return id;
}

// The next functions take the id of an emitter and return 0 when it is gone.

// Orbit of the place where the particles start. speed is in radians per second; it begins at a random angle.
extern "C" int Emitter__SetSpinParams(unsigned id, float radius, float speed, Vec3f* axis)
{
    ParticleMgr* mgr = &gParticleSystem;
    Emitter* e = mgr->GetEmitter(id);
    if (e->id != id) return 0;
    e->orbitAngle = Rand__FloatMax(&lbl_80406058, kTwoPi);
    e->orbitRadius = radius;
    e->orbitSpeed = speed;
    e->axis = axis;
    return 1;
}

extern "C" int Emitter__Activate(unsigned id)
{
    Emitter* e = gParticleSystem.GetEmitter(id);
    unsigned current = e->id;
    if (current != id) return 0;
    if (Emitter__IsLocked(current) != 0) return 0;
    e->flags |= kEmitterActive;
    Emitter__ResetEmissionState(e);
    return 1;
}

extern "C" int Emitter__Deactivate(unsigned id)
{
    Emitter* e = gParticleSystem.GetEmitter(id);
    unsigned current = e->id;
    if (current != id) return 0;
    if (Emitter__IsLocked(current) != 0) return 0;
    e->flags &= ~kEmitterActive;
    return 1;
}

extern "C" int Emitter__IsActive(unsigned id)
{
    Emitter* e = gParticleSystem.GetEmitter(id);
    if (e->id != id) return 0;
    return (e->flags & kEmitterActive) != 0;
}

// Whether kEmitterLocked is set.
extern "C" int Emitter__IsLocked(unsigned id)
{
    Emitter* e = gParticleSystem.GetEmitter(id);
    if (e->id != id) return 0;
    return (e->flags & kEmitterLocked) != 0;
}

// Sets the seconds between two particles. With keepBase the change is for the moment: the update starts from the old value again.
extern "C" int Emitter__SetEmitRate(unsigned id, float interval, int keepBase)
{
    Emitter* e = gParticleSystem.GetEmitter(id);
    if (e->id != id) return 0;
    if (e->Type() == kEmitterBox) {
        Emitter__FreeParticles(e, interval);
    } else {
        if (!keepBase) e->baseInterval = interval;
        float left = e->timer;
        e->interval = interval;
        if (left > interval) e->timer = interval;
    }
    return 1;
}

// Forgets the way since the last particle, so that the emitter does not fill it with particles.
extern "C" void Emitter__ResetEmissionState(Emitter* e)
{
    if (e->timer < 1.695e38f) e->timer = 0.0f;
    e->prev = *e->anchor;
    e->last = *e->anchor;
}

// Update of an emitter for one frame. Particles that were due since the last frame start on the way of the emitter.
extern "C" void Emitter__Update(Emitter* e)
{
    Vec3f place;
    Vec3f start;
    Vec3f sideStart;
    Vec3f dirValue;
    Vec3f velValue;
    Vec3f side;
    Vec3f leftDir;
    Vec3f rightDir;
    Vec3f way;
    Mtx44 orbit;
    F32 speedValue;
    F32* speed = 0;
    unsigned type = e->Type();
    int view = e->View();
    float dt;
    if (e->flags & kEmitterRealTime) dt = gParticleSystem.realDt;
    else dt = gParticleSystem.dt;
    if (e->life != 0.0f) {
        e->life -= dt;
        if (e->life <= 0.0f) {
            ParticleEmitter__Kill(e->id);
            return;
        }
    }
    e->timer -= dt;
    if (type == kEmitterBox) e->timer = 0.0f;
    e->orbitAngle += e->orbitSpeed * dt;
    e->flags &= ~kEmitterBoxMoved;

    // Distance to the nearest camera
    float dist = 3.39e38f;
    if (e->nearDist < kNoNearDist || type == kEmitterFade) {
        for (Scene* scene = (Scene*)SceneMgr__FindSceneByType(kSceneScreen); scene;
             scene = (Scene*)SceneMgr__FindSceneInListByType(scene, kSceneScreen)) {
            if (scene->type == kSceneScreen) {
                float d = LenSq(*e->anchor - Self(scene->pos));
                if (!(d >= dist)) dist = d;
            }
        }
        dist = sqrtf(dist);
    }
    if (!(e->nearDist >= kNoNearDist)) {
        float interval = e->baseInterval;
        if (dist >= e->farDist) interval = kNoInterval;
        else if (!(dist <= e->nearDist)) {
            float rate = 1.0f / interval;
            rate = rate * (e->farDist - dist) / (e->farDist - e->nearDist);
            interval = 1.0f / rate;
            if (!(interval <= kNoInterval)) interval = kNoInterval;
        }
        Emitter__SetEmitRate(e->id, interval, 1);
        if (interval == kNoInterval) return;
    }
    float scale = 1.0f;
    float alpha = *e->alpha;
    if (type == kEmitterFade) {
        if (!(dist >= e->fadeStart)) {
            alpha = 0.0f;
            Emitter__SetEmitRate(e->id, kNoInterval, 1);
        } else {
            if (e->interval == kNoInterval) Emitter__SetEmitRate(e->id, e->baseInterval, 1);
            if (!(dist >= e->fadeNear)) {
                scale = e->scaleNear;
                alpha *= (dist - e->fadeStart) / (e->fadeNear - e->fadeStart);
            } else if (!(dist >= e->fadeFar)) {
                scale = e->scaleNear + (e->scaleFar - e->scaleNear) * (dist - e->fadeNear) / (e->fadeFar - e->fadeNear);
            } else {
                scale = e->scaleFar;
            }
        }
    }
    if (e->flags & kEmitterNeedsSpeed) {
        if (!(LenSq(*e->vel) >= 1.0f)) {
            Emitter__ResetEmissionState(e);
            return;
        }
    }
    if (e->flags & kEmitterOnParticle) {
        e->pos = *Particle__GetOrbitPosition(e->particle);
        if (e->particle->flags & kParticleNew) return;
    }

    int visible = 0;
    lbl_803D616C.center = *e->anchor;
    lbl_803D616C.radius = e->radius;
    char* frustum = SceneMgr__FirstFrustum();
    while (frustum) {
        if (Frustum__TestSphereIn(frustum, &lbl_803D616C, 0)) {
            visible = 1;
            frustum = 0;
        } else {
            frustum = SceneMgr__NextFrustum();
        }
    }
    if (!visible) {
        Emitter__ResetEmissionState(e);
        e->flags &= ~kEmitterVisible;
        return;
    }
    e->flags |= kEmitterVisible;
    if (e->flags & kEmitterRestart) {
        Emitter__ResetEmissionState(e);
        e->flags &= ~kEmitterRestart;
    }

    switch (type) {
    case kEmitterPoint:
    case kEmitterWake:
    case kEmitterWakePair:
    default:
        place = *e->anchor;
        break;
    case kEmitterOrbit:
    case kEmitterOrbit4: {
        float c = cosf(e->orbitAngle);
        float s = sinf(e->orbitAngle);
        place.Set(c, 0.0f, s);
        if (e->axis && !(e->axis->y >= 0.999f)) {
            Vec3f right, fwd;
            right = Vec3f(0.0f, 1.0f, 0.0f) - *e->axis * e->axis->y;
            NormFast(right);
            fwd = Cross(right, *e->axis);
            orbit.SetRow(0, right);
            orbit.SetRow(1, *e->axis);
            orbit.SetRow(2, fwd);
            Rotate(place, orbit);
        }
        place *= e->orbitRadius;
        place += *e->anchor;
        break;
    }
    }

    float step = e->interval;
    if (e->intervalVar) step = Particle__RandomizeFloat(step, e->intervalVar);
    // A fast emitter emits by its way instead.
    if (e->distInterval != 0.0f && (e->nearDist == kNoNearDist || !(dist >= e->nearDist))) {
        way = place - e->last;
        float sinceLastSq = LenSq(way);
        if (!(sinceLastSq <= e->distInterval * e->distInterval)) {
            way = place - e->prev;
            float moved = way.Length();
            float sinceLast = sqrtf(sinceLastSq);
            if (!(Abs(moved) >= 1e-7f)) moved = sinceLast;
            float wayStep = dt * (e->distInterval / moved);
            if (e->timer > 0.0f || !(wayStep >= step)) {
                step = wayStep;
                e->timer = -dt * (sinceLast / moved) + step;
            }
        }
    }
    if (!(e->timer <= 0.0f)) {
        e->unk_044 -= dt;
    } else {
        Vec3f* dir = 0;
        if (e->aim) {
            if (e->flags & kEmitterLiveDir) {
                dirValue = *e->aim;
                speedValue = dirValue.Length();
                dir = &dirValue;
                speed = &speedValue;
                dirValue.Normalize();
            } else {
                dir = &e->dir;
                speed = &e->speed;
            }
        } else if (e->vel) {
            switch (type) {
            case kEmitterWake:
            case kEmitterWakePair:
                dirValue = *e->vel;
                dir = &dirValue;
                speed = &speedValue;
                dirValue *= e->velScale;
                speedValue = dirValue.Length();
                NormFast(dirValue);
                if (type == kEmitterWakePair) {
                    side = dirValue;
                    NormFast(side);
                    side = side * lbl_803D60B8;
                    leftDir = side;
                    leftDir.y += 0.7f;
                    side.x *= 0.1f;
                    side.z *= 0.1f;
                    NormFast(leftDir);
                    rightDir.Set(-leftDir.x, leftDir.y, -leftDir.z);
                } else {
                    dirValue = -dirValue;
                    dirValue.y += 0.25f;
                    NormFast(dirValue);
                }
                break;
            }
        }
        Vec3f* vel = 0;
        if (e->accScale != 0.0f && e->vel) {
            velValue = *e->vel;
            vel = &velValue;
            velValue *= e->accScale;
        }
        way = place - e->prev;
        while (e->timer <= 0.0f) {
            if (IsNanOrInf(e->timer) || e->timer < -1000.0f || !(step > 0.0f)) {
                e->timer = 0.0f;
                step = 0.01f;
            }
            float back = e->timer / dt;
            int flags = 0;
            start = place + way * back;
            if (e->flags & kEmitterRealTime) flags = kParticleRealTime;
            switch (e->flags & kEmitterTypeMask) {
            case kEmitterPoint:
            case kEmitterOrbit:
            case kEmitterWake:
            case kEmitterOrbit4:
            case kEmitterFade:
                ParticleMgr__SetNextEffectMatrix(e->mtx);
                ParticleMgr__SetNextEffectTarget(e->target);
                SpawnParticles(e->library, e->effect, &start, dir, speed, vel, -e->timer, e->size * scale, alpha, e->sizeVar, flags,
                               e->ownColor, view, e->planes, e->path, 0);
                break;
            case kEmitterBox:
                Emitter__UpdateBox(e, view);
                break;
            case kEmitterWakePair:
                sideStart = start;
                sideStart.x += side.x;
                sideStart.z += side.z;
                ParticleMgr__SetNextEffectMatrix(e->mtx);
                ParticleMgr__SetNextEffectTarget(e->target);
                SpawnParticles(e->library, e->effect, &sideStart, &leftDir, speed, vel, -e->timer, e->size * scale, alpha, e->sizeVar,
                               flags, e->ownColor, view, e->planes, e->path, 0);
                sideStart = start;
                sideStart.x -= side.x;
                sideStart.z -= side.z;
                ParticleMgr__SetNextEffectMatrix(e->mtx);
                ParticleMgr__SetNextEffectTarget(e->target);
                SpawnParticles(e->library, e->effect, &sideStart, &rightDir, speed, vel, -e->timer, e->size * scale, alpha, e->sizeVar,
                               flags, e->ownColor, view, e->planes, e->path, 0);
                break;
            }
            e->last = start;
            e->unk_044 = e->timer;
            e->timer += step;
        }
    }
    e->prev = place;
    if (e->flags & kEmitterOnce) ParticleEmitter__Kill(e->id);
}

// Removes an emitter at once; its particles live on.
extern "C" int ParticleEmitter__Kill(unsigned id)
{
    ParticleMgr* mgr = &gParticleSystem;
    Emitter* e = mgr->GetEmitter(id);
    if (e->id != id) return 0;
    e->id = 0;
    if (e->flags & kEmitterOwnsPlanes) {
        MemFree(e->planes);
        e->planes = 0;
    }
    SList__Remove(&mgr->usedEmitters, e);
    SList__PushFront(&mgr->freeEmitters, e);
    return 1;
}
