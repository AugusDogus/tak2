// Single particles: ids of emitter groups, spawning a particle from its definition, its update, and access to it by id.
#define OWNS_8028E8C8
#include "game/functions.h"
#include "game/particle.h"
#include "game/path.h"
#include "game/water.h"
#include "math/color.h"

// ParticleDef::flags
enum {
    kDefDirFromVelocity = 0x1,          // Particle::dir follows the velocity
    kDefCameraSpace = 0x4,              // position and velocity are given in camera space
    kDefVaryFps = 0x10,                 // a new texture interval for each texture
    kDefSquare = 0x20,                  // the height is the width
    kDefRandomRotation = 0x40,
    kDefRandomTexture = 0x80,           // starts with any of its textures
    kDefAlongVelocity = 0x200,          // is drawn along its velocity
    kDefNoForces = 0x1000,
    kDefForceMask3 = 0x4000,            // is moved by the forces of mask 3, not only of mask 1
    kDefFlatSpread = 0x20000,           // spreads in the plane across the direction
    kDefHitStopsSpin = 0x40000,
    kDefHitStopsTexture = 0x80000,
    kDefRandomOrbitAngle = 0x100000,
    kDefFacingMask = 0xC00000,
    kDefFaceUp = 0x800000,              // lies flat; 0 faces the camera
    kDefTextureMask = 0x3000000,        // at the last texture:
    kDefTextureLoop = 0,
    kDefTextureBackAndForth = 0x1000000,
    kDefTextureStop = 0x2000000,
    kDefColorCurves = 0x4000000,        // a curve for each of red, green and blue; otherwise the red one blends two colours
    kDefHitMask = 0x18000000,           // when it hits something:
    kDefHitDie = 0,
    kDefHitBounce = 0x8000000,
    kDefHitStick = 0x10000000,
    kDefHitSlowDown = 0x18000000,
    kDefEmitterNoAim = 0x20000000,      // its emitter does not get the velocity as direction
    kDefOrbitMask = 0xC0000000,         // plane of the orbit:
    kDefOrbitCamera = 0,
    kDefOrbitGround = 0x40000000,
    kDefOrbitVelocity = 0x80000000      // across the velocity
};

// ParticleDef::collide
enum {
    kCollideWorldMask = 0x3,
    kCollideWater = 0x4,
    kCollideSplash = 0x8,
    kCollideFloat = 0x10
};

// Particle::flags that particle.h does not name
enum {
    kParticleAlongVelocity = 0x4,
    kParticleKeepsYaw = 0x200000,       // was drawn along its velocity until it stopped falling
    kParticleSettles = 0x400000         // gets kParticleKeepsYaw when it no longer moves up or down
};

// ParticleFollowUp::flags
enum {
    kFollowUpUsed = 0x1,
    kFollowUpMask = 0xC0,
    kFollowUpReflected = 0x40,
    kFollowUpFixed = 0x80,
    kFollowUpAhead = 0xC0
};

// Result of a segment test against the water surfaces.
struct WaterHit {
    Vec3f pos;
    Vec3f normal;
    GP(WaterMesh) mesh;
    F32 t;
};
SIZE_CHECK(WaterHit, 0x20);

extern "C" {
extern const F32 kTwoPi asm("lbl_80406F6C");
extern F32 kHalfPi asm("lbl_80406F70");
extern S32 lbl_80406058;                // random seed
extern Mtx44 lbl_803D5FF8;              // camera to world
extern Vec3f lbl_803D613C;              // zero
extern Vec3f lbl_803D6148;              // up
// Static locals of Particle__Spawn and Particle__GetOrbitPosition with their guards
extern Vec3f sForward asm("lbl_803D5774");
extern S32 sForwardReady asm("lbl_8040601C");
extern Vec3f sOrbitPos asm("lbl_803D5780");
extern S32 sOrbitPosReady asm("lbl_80406020");

int ParticleMgr__IsGroupIdInUse(int group);
void Particle__FreeEntry(Particle* p);
void Particle__ReflectInPlace(Vec3f* v, const Vec3f* axis);
Vec3f Particle__ReflectVelocity(const Vec3f* v, const Vec3f* axis);
void Particle__SpawnFollowUp(Particle* p, int index, const Vec3f* pos, const Vec3f* normal);
float Particle__EvaluateCurve(Particle* p, int curve);
float Particle__RandomizeFloat(float base, int var);
int Particle__RandomizeInt(int base, int var);
int Particle__UpdateColor(Particle* p, float blend);
Vec3f* Particle__GetOrbitPosition(Particle* p);
int Emitter__CreateFromDef(int library, int index, Vec3f* anchor, Vec3f* vel, Vec3f* aim, int liveDir, Vec3f* axis, int ownPos, int group, int view);
int ParticleEmitter__Kill(unsigned id);
void SpawnParticles(int library, int effect, const Vec3f* pos, const Vec3f* dir, const F32* speed, const Vec3f* vel, float age,
                    float size, float alpha, int sizeVar, int flags, float color, int view, ParticlePlanes* planes, Path* path,
                    Emitter* box) asm("ParticleMgr__QueueSpawnRequest");
}

static inline U8 ColorByte(float v, float scale) { float c = v * 255.0f; return (U8)(int)(scale * c); }
static inline Vec3f operator+=(Vec3f& v, float d) { v = v + d; return v; }
static inline bool operator==(const Vec3f& a, const Vec3f& b) { return a.x == b.x && a.y == b.y && a.z == b.z; }
// Returns the result by value as well; the unused copy is in the original.
static inline Vec3f RotateTo(Vec3f& out, const Vec3f& v, const Mtx44& m)
{
    out.Set(v.x * m.m[0][0] + v.y * m.m[1][0] + v.z * m.m[2][0],
            v.x * m.m[0][1] + v.y * m.m[1][1] + v.z * m.m[2][1],
            v.x * m.m[0][2] + v.y * m.m[1][2] + v.z * m.m[2][2]);
    return out;
}
// Brings one angle of a rotation between -270 and 90 degrees. The code of Particle__Spawn needs a macro here.
#define WRAP_ANGLE(Get, Set, rot) \
    if (Get(rot) < -kTwoPi * 0.75f) { \
        while (Get(rot) < -kTwoPi * 0.75f) Set(rot, Get(rot) + kTwoPi); \
    } else { \
        while (Get(rot) > kTwoPi * 0.25f) Set(rot, Get(rot) - kTwoPi); \
    }

// Next free group id, 0x9000 to 0x9FFF.
extern "C" unsigned short ParticleMgr__AllocateGroupId()
{
    ParticleMgr* mgr = &gParticleSystem;
    if (mgr->nextGroup > 0x9FFF) {
        mgr->groupsWrapped = 1;
        mgr->nextGroup = 0x9000;
    }
    while (ParticleMgr__IsGroupIdInUse(gParticleSystem.nextGroup)) gParticleSystem.nextGroup++;
    return gParticleSystem.nextGroup++;
}

extern "C" int ParticleMgr__IsGroupIdInUse(int group)
{
    for (Emitter* e = (Emitter*)gParticleSystem.usedEmitters.head; e; e = e->next)
        if (e->group == group) return 1;
    return 0;
}

// Matrix that turns the directions of the next emitter.
extern "C" void ParticleMgr__SetNextEmitterMatrix(Mtx44* mtx) { gParticleSystem.emitterExtra.mtx = mtx; }

// Matrix that turns the directions of the next effect.
extern "C" void ParticleMgr__SetNextEffectMatrix(Mtx44* mtx) { gParticleSystem.effectExtra.mtx = mtx; }

// Point to which the particles of the next effect fly.
extern "C" void ParticleMgr__SetNextEffectTarget(Vec3f* target) { gParticleSystem.effectExtra.target = target; }

// Spawns one particle and returns its id, or 0. offset, dir, speed and addVel may be 0: then the values of the definition count.
// The particle starts after delay seconds. view is the only view that shows it, or -1.
extern "C" unsigned Particle__Spawn(int library, const Vec3f* offset, const Vec3f* dir, const F32* speed, const Vec3f* addVel, unsigned flags,
                                float firstStep, float size, float alpha, float color, float delay, ParticleDef* def, int view,
                                Mtx44* mtx, Vec3f* target, ParticlePlanes* planes, Path* path, Emitter* box)
{
    Vec3f pos = def->pos;
    if (offset) pos += *offset;
    if (def->spread) {
        float spread = (float)def->spread * (10.0f / 65535.0f);
        Vec3f d;
        d.x = Particle__RandomizeFloat(spread, 255);
        d.z = Particle__RandomizeFloat(spread, 255);
        if (def->flags & kDefFlatSpread) {
            SetY(d, 0.0f);
            if (dir && dir->y < 0.99f && dir->y > -0.99f) {
                Vec3f a, b;
                a = Vec3f(0.0f, 1.0f, 0.0f) - *dir * dir->y;
                NormFast(a);
                b = Cross(a, *dir);
                Mtx33 r;
                r.SetRows(a, *dir, b);
                d = d * r;
            }
        } else {
            d.y = Particle__RandomizeFloat(spread, 255);
        }
        pos += d;
    }
    if (planes) {
        for (int i = 0; i < planes->count; i++) {
            const ParticlePlanes::Item& plane = planes->items[i];
            if (Dot(pos, plane.normal) + plane.dist > 0.0f) return 0;
        }
    }
    if (def->collide & kCollideFloat) {
        Segment line;
        Vec3f surface;
        line.a = pos;
        line.a.y -= 1.0f;
        line.b = pos;
        line.b.y += 1.0f;
        if (Water__CastSegmentPools(gSplashes, &line, &surface, 0) != -1) {
            SetY(pos, surface.y);
        } else {
            WaterHit hit;
            if (!Water__CastSegment(gWater, &line, &hit, 0)) return 0;
            SetY(pos, hit.pos.y);
        }
    }
    Particle* p = (Particle*)Particle__AllocEntry(library);
    if (!p) return 0;
    p->library = library;
    p->flags = flags | kParticleNew;
    if (view != -1) p->flags |= kParticleView0 << view;
    p->def = def;
    p->onFree = 0;
    p->texture = def->firstTexture;
    p->textureStep = 1;
    p->flags |= kParticleAnimateTexture;
    if (def->firstTexture == def->lastTexture) {
        p->flags &= ~kParticleAnimateTexture;
    } else if (def->flags & kDefRandomTexture) {
        p->texture = Rand__RangeInt(&lbl_80406058, def->firstTexture, def->lastTexture);
    }
    if (def->fps == 0) {
        p->flags &= ~kParticleAnimateTexture;
    } else {
        p->textureTime = p->textureInterval = 1.0f / (float)Particle__RandomizeInt(def->fps, def->fpsVar);
    }
    p->delay = delay;
    p->life = (float)def->life * (30.0f / 255.0f);
    p->life = Particle__RandomizeFloat(p->life, def->lifeVar);
    p->invLife = 1.0f / p->life;
    p->radiusSq = (float)def->radius * (500.0f / 65535.0f);
    p->radiusSq = Particle__RandomizeFloat(p->radiusSq, def->radiusVar);
    p->radiusSq *= p->radiusSq;
    if (p->radiusSq != 0.0f) {
        p->flags |= kParticleInRadius;
        p->flags &= ~kParticleInBox;
        p->flags &= ~kParticleOnPath;
    }
    if (path) {
        p->path = path;
        p->pathDist = 0.0f;
        p->flags |= kParticleFixed;
        p->flags |= kParticleOnPath;
        p->flags &= ~kParticleInBox;
        p->flags &= ~kParticleInRadius;
        Vec3f& side = p->origin;
        ZeroVec(side);
        if (def->spread) {
            float spread = (float)def->spread * (10.0f / 65535.0f);
            side.x = Particle__RandomizeFloat(spread, 255);
            side.z = Particle__RandomizeFloat(spread, 255);
            if (!(def->flags & kDefFlatSpread)) side.y = Particle__RandomizeFloat(spread, 255);
        }
    }
    if (p->flags & kParticleInBox) {
        p->emitter = box;
        p->flags &= ~kParticleInRadius;
        p->flags &= ~kParticleOnPath;
    }
    p->firstStep = firstStep;
    p->colorScale = color;
    p->flags |= kParticleAnimateRed | kParticleAnimateGreen | kParticleAnimateBlue | kParticleAnimateAlpha;
    ParticleCurve* curves = p->def->curves;
    if (def->flags & kDefColorCurves) {
        if (curves[kCurveRed].type == ParticleCurve::kConstant || p->life == 0.0f) {
            p->color[0] = ColorByte(curves[kCurveRed].start, color);
            p->flags &= ~kParticleAnimateRed;
        }
        if (curves[kCurveGreen].type == ParticleCurve::kConstant || p->life == 0.0f) {
            p->color[1] = ColorByte(curves[kCurveGreen].start, color);
            p->flags &= ~kParticleAnimateGreen;
        }
        if (curves[kCurveBlue].type == ParticleCurve::kConstant || p->life == 0.0f) {
            p->color[2] = ColorByte(curves[kCurveBlue].start, color);
            p->flags &= ~kParticleAnimateBlue;
        }
    } else {
        p->flags &= ~(kParticleAnimateGreen | kParticleAnimateBlue);
        if (curves[kCurveRed].type == ParticleCurve::kConstant || p->life == 0.0f) {
            Particle__UpdateColor(p, curves[kCurveRed].start);
            p->flags &= ~kParticleAnimateRed;
        }
    }
    p->alphaScale = alpha;
    if (curves[kCurveAlpha].type == ParticleCurve::kConstant || p->life == 0.0f) {
        p->color[3] = ColorByte(curves[kCurveAlpha].start, alpha);
        p->flags &= ~kParticleAnimateAlpha;
    }
    p->sizeScale = size;
    p->flags |= kParticleAnimateWidth;
    p->flags |= kParticleAnimateHeight;
    p->fullWidth = Particle__RandomizeFloat((float)def->width * (100.0f / 65535.0f), def->widthVar) * size * 0.5f;
    if (curves[kCurveWidth].type == ParticleCurve::kConstant || p->life == 0.0f) {
        p->size.x = p->fullWidth * curves[kCurveWidth].start;
        p->flags &= ~kParticleAnimateWidth;
    }
    if (def->flags & kDefSquare) {
        p->fullHeight = p->fullWidth;
        p->size.y = p->size.x;
        if (!(p->flags & kParticleAnimateWidth)) p->flags &= ~kParticleAnimateHeight;
    } else {
        p->fullHeight = Particle__RandomizeFloat((float)def->height * (100.0f / 65535.0f), def->heightVar) * size * 0.5f;
        if (curves[def->heightCurve].type == ParticleCurve::kConstant || p->life == 0.0f) {
            p->size.y = p->fullHeight * curves[def->heightCurve].start;
            p->flags &= ~kParticleAnimateHeight;
        }
    }
    p->pos = pos;
    if (p->flags & (kParticleInBox | kParticleInRadius)) p->origin = pos;

    Vec3f v;
    if (dir) v = *dir;
    else v.Set((float)def->dir[0] * (1.0f / 127.0f), (float)def->dir[1] * (1.0f / 127.0f), (float)def->dir[2] * (1.0f / 127.0f));
    float startSpeed;
    if (speed) startSpeed = *speed;
    else startSpeed = def->speed;
    startSpeed = Particle__RandomizeFloat(startSpeed, def->speedVar);
    // Turn the direction away from the middle of a cone; 255 is 90 degrees.
    if (def->cone || def->coneVar) {
        if (!sForwardReady) {
            sForward.x = 1.0f;
            sForward.y = 0.0f;
            sForward.z = 0.0f;
            sForwardReady = 1;
        }
        Mtx44 turn;
        Mtx44 basis;
        Vec3f y, z;
        float angle = Rand__FloatMax(&lbl_80406058, kTwoPi);
        turn.SetRotX(angle);
        float unit = kHalfPi * (1.0f / 255.0f);
        angle = (float)def->cone * unit;
        if (def->coneVar) angle += Rand__FloatMax(&lbl_80406058, (float)def->coneVar * unit);
        {
            Mtx44 rot;
            Mtx44& r = rot;
            r.SetRotY(angle);
            turn.Mul(r, turn);
        }
        basis.SetIdentity();
        if (v.x != 1.0f) {
            y = Vec3f(1.0f, 0.0f, 0.0f) - v * v.x;
            y.Normalize();
            z = Cross(v, y);
            basis.SetRows(v, y, z);
        }
        v = turn.Transform(sForward);
        v = basis.Transform(v);
    }
    if (mtx) RotateTo(v, v, *mtx);
    p->vel = v * startSpeed;
    p->speed = startSpeed;
    p->target = target;
    if (addVel) p->vel += *addVel;
    if (def->flags & kDefCameraSpace) {
        RotateTo(p->vel, p->vel, lbl_803D5FF8);
        p->pos = lbl_803D5FF8.Transform(p->pos);
    }
    if (def->flags & kDefRandomRotation) {
        p->rot.Set(Particle__RandomizeFloat(kTwoPi, 100), Particle__RandomizeFloat(kTwoPi, 100), Particle__RandomizeFloat(kTwoPi, 100));
        WRAP_ANGLE(X, SetX, p->rot)
        WRAP_ANGLE(Y, SetY, p->rot)
        WRAP_ANGLE(Z, SetZ, p->rot)
    } else {
        memset(&p->rot, 0, sizeof(p->rot));
    }
    Vec3f& spin = p->spin;
    const Vec3f& defSpin = def->spin;
    if (def->spinVar == 0) {
        spin = defSpin;
    } else {
        spin.Set(Particle__RandomizeFloat(defSpin.x, def->spinVar), Particle__RandomizeFloat(defSpin.y, def->spinVar), Particle__RandomizeFloat(defSpin.z, def->spinVar));
    }
    if (p->spin.x != 0.0f || spin.y != 0.0f || spin.z != 0.0f || p->def->spinDrag > 0.0f) p->flags |= kParticleSpins;
    if (def->flags & kDefDirFromVelocity) {
        p->dir = p->vel;
        p->dir.Normalize();
        p->flags |= kParticleHasDir;
    }
    if (def->flags & kDefAlongVelocity) p->flags |= kParticleAlongVelocity;
    if ((def->flags & (kDefFacingMask | kDefAlongVelocity)) == (kDefFaceUp | kDefAlongVelocity) && def->gravity == 0.0f)
        p->flags |= kParticleSettles;
    if (def->orbitRadius || def->orbitRadiusSpeed) {
        p->orbitRadius = (float)def->orbitRadius * (10.0f / 255.0f);
        p->orbitRadius = Particle__RandomizeFloat(p->orbitRadius, def->orbitRadiusVar);
        p->orbitRadiusSpeed = (float)def->orbitRadiusSpeed * (5.0f / 127.0f);
        p->orbitRadiusSpeed = Particle__RandomizeFloat(p->orbitRadiusSpeed, def->orbitRadiusSpeedVar);
        p->orbitAngle = 0.0f;
        if (def->flags & kDefRandomOrbitAngle) p->orbitAngle = Particle__RandomizeFloat(kTwoPi, 100);
        p->orbitSpeed = (float)def->orbitSpeed * (200.0f / 32767.0f);
        p->orbitSpeed = Particle__RandomizeFloat(p->orbitSpeed, def->orbitSpeedVar);
    } else {
        p->orbitRadius = 0.0f;
        p->orbitRadiusSpeed = 0.0f;
        p->orbitAngle = 0.0f;
        p->orbitSpeed = 0.0f;
    }
    if (def->collide & kCollideFloat) {
        p->flags |= kParticleFixed;
        ZeroVec(p->vel);
        p->dir = lbl_803D6148;
        p->flags |= kParticleHasDir;
    }
    // A bubble that rises straight up or is slowed down needs no water test in each frame: it dies at the distance of the surface.
    if ((def->collide & kCollideWater) && def->gravity >= 0.0f) {
        if (LenSqXZ(p->vel) == 0.0f || def->drag < 0.0f) {
            Segment line;
            Vec3f surface;
            line.a = p->pos;
            line.b = p->pos;
            line.b.y += 10.0f;
            int found = 0;
            if (Water__CastSegmentPools(gSplashes, &line, &surface, 0) != -1) {
                found = 1;
            } else {
                WaterHit hit;
                if (Water__CastSegment(gWater, &line, &hit, 0)) {
                    surface = hit.pos;
                    found = 1;
                }
            }
            if (found) {
                float depth = Y(surface) - Y(p->pos);
                depth *= depth;
                if (p->flags & kParticleInRadius) {
                    p->radiusSq = MinN(p->radiusSq, depth);
                } else {
                    p->radiusSq = depth;
                    p->flags |= kParticleInRadius;
                }
                p->flags |= kParticleUnderWater;
            }
        }
    }
    p->child = 0;
    if (def->emitter != 0xFFFF) {
        Vec3f* vel = 0;
        int ownPos = 1;
        if (!(p->flags & kParticleFixed)) {
            vel = &p->vel;
            ownPos = 0;
        }
        Vec3f* aim = 0;
        int liveDir = 0;
        if (!(def->flags & kDefEmitterNoAim)) {
            aim = &p->vel;
            liveDir = 1;
            if (LenSq(*aim) == 0.0f) {
                aim = 0;
                liveDir = 0;
            }
        }
        if ((p->child = Emitter__CreateFromDef(p->library, def->emitter, &p->pos, vel, aim, liveDir, &lbl_803D6148, ownPos, 0, view))) {
            Emitter* e = &gParticleSystem.emitters[p->childIndex];
            e->particle = p;
            e->flags &= ~kEmitterActive;
            if (p->flags & kParticleRealTime) e->flags |= kEmitterRealTime;
            if (p->orbitRadius != 0.0f || p->orbitRadiusSpeed != 0.0f) {
                e->flags |= kEmitterOnParticle;
                e->anchor = &e->pos;
            }
        }
    }
    return p->id;
}

static inline void Die(Particle* p)
{
    Particle__SpawnFollowUp(p, p->def->deathFollowUp, 0, 0);
    Particle__FreeEntry(p);
}

// Update of a particle for one frame. forces is not 0 when any force is active.
extern "C" void Particle__Update(Particle* p, int forces)
{
    Vec3f prev;
    Vec3f hitPos;
    Vec3f hitNormal;
    float dt;
    if (p->flags & kParticleRealTime) dt = gParticleSystem.realDt;
    else dt = gParticleSystem.dt;
    if (p->firstStep >= 0.0f) {
        dt = p->firstStep;
        p->firstStep = -1.0f;
    }
    if (p->life != 0.0f) {
        p->life -= dt;
        if (p->life <= 0.0f) {
            Die(p);
            return;
        }
    }
    if (p->flags & kParticleInRadius) {
        if (LenSq(p->pos - p->origin) > p->radiusSq) {
            Die(p);
            return;
        }
    }
    if ((p->flags & (kParticleNew | kParticleInBox)) == kParticleInBox) {
        if (!AABB__ContainsPoint(&p->emitter->box, &p->origin)) {
            Die(p);
            return;
        }
    }
    p->textureTime -= dt;
    while ((p->flags & kParticleAnimateTexture) && p->textureTime < 0.0f) {
        p->texture += p->textureStep;
        if (p->texture > p->def->lastTexture) {
            switch (p->def->flags & kDefTextureMask) {
            case kDefTextureLoop:
                p->texture = p->def->firstTexture;
                break;
            case kDefTextureBackAndForth:
                p->texture = p->def->lastTexture - 1;
                p->textureStep = -1;
                break;
            case kDefTextureStop:
                p->texture = p->def->lastTexture;
                p->flags &= ~kParticleAnimateTexture;
                break;
            }
        } else if (p->texture < p->def->firstTexture) {
            p->texture = p->def->firstTexture + 1;
            p->textureStep = 1;
        }
        p->textureTime += p->textureInterval;
        if (p->def->flags & kDefVaryFps) p->textureInterval = 1.0f / (float)Particle__RandomizeInt(p->def->fps, p->def->fpsVar);
    }
    if (p->flags & (kParticleAnimateWidth | kParticleAnimateHeight)) {
        if (p->flags & kParticleAnimateWidth) {
            float width = p->fullWidth;
            p->size.x = width * Particle__EvaluateCurve(p, kCurveWidth);
        }
        if (p->flags & kParticleAnimateHeight) {
            float height = p->fullHeight;
            p->size.y = height * Particle__EvaluateCurve(p, p->def->heightCurve);
        }
    }
    if (p->flags & (kParticleAnimateRed | kParticleAnimateGreen | kParticleAnimateBlue | kParticleAnimateAlpha)) {
        if (p->def->flags & kDefColorCurves) {
            if (p->flags & kParticleAnimateRed) p->color[0] = ColorByte(Particle__EvaluateCurve(p, kCurveRed), p->colorScale);
            if (p->flags & kParticleAnimateGreen) p->color[1] = ColorByte(Particle__EvaluateCurve(p, kCurveGreen), p->colorScale);
            if (p->flags & kParticleAnimateBlue) p->color[2] = ColorByte(Particle__EvaluateCurve(p, kCurveBlue), p->colorScale);
        } else if (p->flags & kParticleAnimateRed) {
            Particle__UpdateColor(p, Particle__EvaluateCurve(p, kCurveRed));
        }
        if (p->flags & kParticleAnimateAlpha) p->color[3] = ColorByte(Particle__EvaluateCurve(p, kCurveAlpha), p->alphaScale);
    }
    if (p->target) {
        p->vel = *p->target - p->pos;
        p->vel.Normalize();
        p->vel *= p->speed;
    }
    if (!(p->flags & kParticleFixed)) {
        prev = p->pos;
        p->pos += p->vel * dt;
        if (gParticleSystem.collide && (p->def->collide & kCollideWorldMask) && !(prev == p->pos)) {
            S32 followUp;
            Vec3f pos;
            pos = p->pos;
            if (gParticleSystem.collide(&pos, &prev, &hitPos, &hitNormal, &followUp, p->def->collide & 1, (p->def->collide >> 1) & 1)) {
                Particle__SpawnFollowUp(p, followUp, &hitPos, &hitNormal);
                switch (p->def->flags & kDefHitMask) {
                case kDefHitBounce:
                    p->pos = prev;
                    p->vel = Particle__ReflectVelocity(&p->vel, &hitNormal);
                    p->vel *= (float)p->def->bounce * (4.0f / 255.0f);
                    break;
                case kDefHitDie:
                    Particle__FreeEntry(p);
                    return;
                case kDefHitStick:
                    p->pos = hitPos;
                    p->flags |= kParticleFixed;
                    break;
                case kDefHitSlowDown:
                    p->vel *= (float)p->def->bounce * (4.0f / 255.0f);
                    break;
                }
                if (p->def->flags & kDefHitStopsSpin) {
                    ZeroVec(p->spin);
                    p->flags &= ~kParticleSpins;
                }
                if (p->def->flags & kDefHitStopsTexture) p->flags &= ~kParticleAnimateTexture;
            }
        }
        if ((p->def->collide & kCollideWater) && !(p->flags & kParticleUnderWater) && !(prev == p->pos)) {
            // From two steps back
            Segment line;
            line.a = prev * 3.0f - p->pos * 2.0f;
            line.b = p->pos;
            Vec3f surface;
            int pool = Water__CastSegmentPools(gSplashes, &line, &surface, 0);
            if (pool != -1) {
                if (p->def->collide & kCollideSplash) Water__SpawnSplash(gSplashes, 3, pool, &surface, &p->vel);
                Die(p);
                return;
            }
            WaterHit hit;
            if (Water__CastSegment(gWater, &line, &hit, 0)) {
                Die(p);
                return;
            }
        }
        if (p->def->gravity != 0.0f) SetY(p->vel, p->def->gravity * dt + Y(p->vel));
        if (forces && !(p->def->flags & kDefNoForces)) {
            int mask = 1;
            if (p->def->flags & kDefForceMask3) mask = 3;
            Vec3f pos;
            Vec3f vel;
            pos = p->pos;
            vel = p->vel;
            WindMgr__ApplyForces(&pos, &vel, mask);
            p->pos = pos;
            p->vel = vel;
        }
        if (p->def->drag != 0.0f) {
            float k = p->def->drag * dt;
            if (k > 0.0f) {
                p->vel += k;
            } else {
                if (!(k > -0.9f)) k = -0.9f;
                p->vel += p->vel * k;
                if ((p->flags & kParticleSettles) && Abs(Y(p->vel)) < 1e-7f)
                    p->flags = (p->flags & ~kParticleAlongVelocity) | kParticleKeepsYaw;
            }
        }
    }
    if (p->def->collide & kCollideFloat) {
        Segment line;
        Vec3f surface;
        line.a = p->pos;
        line.a.y -= 1.0f;
        line.b = p->pos;
        line.b.y += 1.0f;
        if (Water__CastSegmentPools(gSplashes, &line, &surface, 0) != -1) {
            SetY(p->pos, surface.y);
        } else {
            WaterHit hit;
            if (!Water__CastSegment(gWater, &line, &hit, 0)) {
                Die(p);
                return;
            }
            SetY(p->pos, hit.pos.y);
            p->dir = hit.normal;
        }
    }
    if (p->flags & kParticleOnPath) {
        p->pathDist += p->speed * dt;
        if (p->pathDist >= CPath__GetLength(p->path)) {
            Die(p);
            return;
        }
        p->pos = p->path->EvaluateAtDistance(p->pathDist) + p->origin;
        p->vel = p->path->GetTangentAtDistance(p->pathDist);
        p->vel *= p->speed;
    }
    if (p->flags & kParticleSpins) {
        p->rot += p->spin * dt;
        WRAP_ANGLE(X, SetX, p->rot)
        WRAP_ANGLE(Y, SetY, p->rot)
        WRAP_ANGLE(Z, SetZ, p->rot)
        if (p->def->spinDrag != 0.0f) {
            float k = p->def->spinDrag * dt;
            if (k > 0.0f) p->spin += k;
            else p->spin += p->spin * k;
        }
    }
    if (p->def->flags & kDefDirFromVelocity) {
        p->dir = p->vel;
        p->dir.Normalize();
    }
    p->orbitRadius += p->orbitRadiusSpeed * dt;
    if (p->orbitRadius < 0.0f) {
        p->orbitRadius = 0.0f;
        p->orbitRadiusSpeed = 0.0f;
    }
    p->orbitAngle += p->orbitSpeed * dt;
    p->flags &= ~kParticleNew;
}

// The next functions take the id of a particle and return 0 when it is gone.
extern "C" int Particle__SetOwnedWorldPosition(unsigned id, const Vec3f* pos)
{
    Particle* p = gParticleSystem.GetParticle(id);
    if (p->id != id) return 0;
    p->pos = *pos;
    return 1;
}

extern "C" Vec3f Particle__GetOwnedWorldPosition(unsigned id)
{
    Particle* p = gParticleSystem.GetParticle(id);
    if (p->id != id) return lbl_803D613C;
    return p->pos;
}

extern "C" int Particle__SetOwnedVelocity(unsigned id, const Vec3f* vel)
{
    Particle* p = gParticleSystem.GetParticle(id);
    if (p->id != id) return 0;
    p->vel = *vel;
    return 1;
}

extern "C" int Particle__SetOwnedOrbitSpeed(unsigned id, float speed)
{
    Particle* p = gParticleSystem.GetParticle(id);
    if (p->id != id) return 0;
    p->orbitSpeed = speed;
    return 1;
}

extern "C" float Particle__GetOwnedOrbitSpeed(unsigned id)
{
    Particle* p = gParticleSystem.GetParticle(id);
    if (p->id != id) return 0.0f;
    return p->orbitSpeed;
}

// Has no effect on a particle that is drawn along its velocity.
extern "C" int Particle__SetOwnedDirection(unsigned id, const Vec3f* dir)
{
    Particle* p = gParticleSystem.GetParticle(id);
    if (p->id != id) return 0;
    if (p->flags & kParticleAlongVelocity) return 0;
    p->dir = *dir;
    p->flags = p->flags | kParticleHasDir;
    return 1;
}

extern "C" int Particle__SetOwnedColor(unsigned id, Color color)
{
    Particle* p = gParticleSystem.GetParticle(id);
    if (p->id != id) return 0;
    *(Color*)p->color = color;
    return 1;
}

// With notify 0 the callback of the owner is not called.
extern "C" int Particle__KillOwned(unsigned id, int notify)
{
    Particle* p = gParticleSystem.GetParticle(id);
    if (p->id != id) return 0;
    if (!notify) p->onFree = 0;
    Particle__FreeEntry(p);
    return 1;
}

extern "C" void Particle__FreeEntry(Particle* p)
{
    if (p->child) ParticleEmitter__Kill(p->child);
    if (p->onFree) p->onFree(p->onFreeArg, p->id);
    float delay = p->delay;
    p->id = 0;
    if (delay > 0.0f) IntrusiveList__Remove(&gParticleSystem.delayed[p->library], p);
    else IntrusiveList__Remove(&gParticleSystem.active[p->library], p);
    IntrusiveList__PushFront(&gParticleSystem.freeParticles, p);
    p->flags = 0;
}

// v mirrored at the plane with the normal axis. A vector without length stays as it is.
extern "C" Vec3f Particle__ReflectVelocity(const Vec3f* v, const Vec3f* axis)
{
    float len = v->Length();
    Vec3f out = *v;
    if (!(Abs(len) < 1e-7f)) {
        Vec3f back = *v;
        Vec3f n = *axis;
        back *= 1.0f / -len;
        float d = Dot(n, back);
        n *= d + d;
        out = n - back;
        out *= len;
    }
    return out;
}

// The same in place, without the special case.
extern "C" void Particle__ReflectInPlace(Vec3f* v, const Vec3f* axis)
{
    Vec3f back = *v;
    Vec3f n = *axis;
    back *= -1.0f;
    float d = Dot(n, back);
    n *= d + d;
    *v = n - back;
}

// Starts the effect that follows when a particle dies or hits something. pos and normal may be 0.
extern "C" void Particle__SpawnFollowUp(Particle* p, int index, const Vec3f* pos, const Vec3f* normal)
{
    if (index >= p->def->followUpCount) return;
    if ((p->def->followUps[index].flags & kFollowUpUsed) == 0) return;
    if (!pos) {
        if (p->orbitRadius == 0.0f) pos = &p->pos;
        else pos = Particle__GetOrbitPosition(p);
    }
    Vec3f dirValue;
    F32 speedValue;
    Vec3f* dir = 0;
    F32* speed = 0;
    int flags = 0;
    switch (p->def->followUps[index].flags & kFollowUpMask) {
    case 0:
        break;
    case kFollowUpFixed:
        flags = kParticleFixed;
        break;
    case kFollowUpReflected:
    case kFollowUpAhead: {
        dirValue = p->vel;
        dirValue.Normalize();
        speedValue = p->vel.Length();
        dir = &dirValue;
        speed = &speedValue;
        float scale = (float)p->def->followUps[index].speed * (4.0f / 255.0f);
        switch (p->def->followUps[index].flags & kFollowUpMask) {
        case kFollowUpReflected:
            if (normal) Particle__ReflectInPlace(&dirValue, normal);
            else dirValue *= -1.0f;
            speedValue *= scale;
            break;
        case kFollowUpAhead:
            speedValue *= scale;
            break;
        }
        break;
    }
    }
    SpawnParticles(p->library, p->def->followUps[index].effect, pos, dir, speed, 0, 0.0f, p->sizeScale, p->alphaScale, 0, flags,
                   p->colorScale, -1, 0, 0, 0);
}

// Value of a curve of the definition at the age of the particle.
extern "C" float Particle__EvaluateCurve(Particle* p, int curve)
{
    ParticleCurve* c = &p->def->curves[curve];
    float t = 1.0f - p->life * p->invLife;
    float v;
    switch (c->type) {
    case ParticleCurve::kCubic: {
        // The factor 3 of a Bezier curve is not here.
        float s = 1.0f - t;
        v = s * s * s * c->start + s * s * t * c->mid[0].value + s * (t * t) * c->mid[1].value + t * t * t * c->end;
        break;
    }
    case ParticleCurve::kPieces: {
        ParticleCurve::Knot* k0 = &c->mid[0];
        if (t < k0->time) {
            v = c->start + (k0->value - c->start) * t / k0->time;
        } else {
            ParticleCurve::Knot* k1 = &c->mid[1];
            if (t < k1->time) v = k0->value + (k1->value - k0->value) * (t - k0->time) / (k1->time - k0->time);
            else v = k1->value + (c->end - k1->value) * (t - k1->time) / (1.0f - k1->time);
        }
        break;
    }
    case ParticleCurve::kLine:
        v = (c->end - c->start) * t + c->start;
        break;
    case ParticleCurve::kConstant:
        return c->start;
    default:
        return 1.0f;
    }
    if (v > c->max) return c->max;
    if (v < c->min) return c->min;
    return v;
}

// base changed at random by up to var percent; the sign stays. A var of 255 gives any value from -base to base.
extern "C" float Particle__RandomizeFloat(float base, int var)
{
    if (var) {
        float r = RandRange(&lbl_80406058, -1.0f, 1.0f);
        if (var == 255) {
            base *= r;
        } else if (base >= 0.0f) {
            float percent = base * 0.01f;
            base = percent * (float)var * r + base;
            if (!(base > 0.0f)) base = 0.001f;
        } else {
            float percent = base * 0.01f;
            base = percent * (float)var * r + base;
            if (!(base < 0.0f)) base = -0.001f;
        }
    }
    return base;
}

// The same for whole numbers, not below 0 except with a var of 255.
extern "C" int Particle__RandomizeInt(int base, int var)
{
    if (var) {
        float r = RandRange(&lbl_80406058, -1.0f, 1.0f);
        if (var == 255) {
            base = (int)((float)base * r);
        } else {
            float percent = (float)base * 0.01f;
            base += (int)(percent * (float)var * r);
            if (base < 0) base = 0;
        }
    }
    return base;
}

// Sets the colour between colorStart (blend 0) and colorEnd (blend 1) of the definition.
extern "C" int Particle__UpdateColor(Particle* p, float blend)
{
    ParticleDef* def = p->def;
    float scale = p->colorScale;
    float* to = def->colorEnd;
    float* from = def->colorStart;
    p->color[0] = (int)(scale * (blend * (to[0] - from[0]) + from[0]));
    p->color[1] = (int)(scale * (blend * (to[1] - from[1]) + from[1]));
    p->color[2] = (int)(scale * (blend * (to[2] - from[2]) + from[2]));
}

// Place on the orbit around the position of the particle. The result is overwritten by the next call.
extern "C" Vec3f* Particle__GetOrbitPosition(Particle* p)
{
    if (sOrbitPosReady == 0) sOrbitPosReady = 1;
    float angle = p->orbitAngle;
    float s = sinf(angle);
    float c = cosf(angle);
    switch (p->def->flags & kDefOrbitMask) {
    case kDefOrbitVelocity:
        if (X(p->vel) != 0.0f || Y(p->vel) != 0.0f || Z(p->vel) != 0.0f) {
            sOrbitPos.Set(p->orbitRadius * s, 0.0f, p->orbitRadius * -c);
            Vec3f n = p->vel;
            NormFast(n);
            if (!(Y(n) >= -0.99f)) {
                sOrbitPos.Set(p->orbitRadius * -s, 0.0f, p->orbitRadius * c);
            } else if (!(Y(n) >= 0.99f)) {
                Vec3f right, fwd;
                right = Vec3f(0.0f, 1.0f, 0.0f) - n * Y(n);
                NormFast(right);
                fwd = Cross(right, n);
                Mtx33 r;
                r.SetRows(right, n, fwd);
                sOrbitPos = (sOrbitPos * r).Ref();
            }
            sOrbitPos += p->pos;
            break;
        }
        // Without velocity as kDefOrbitCamera
    case kDefOrbitCamera:
        sOrbitPos.Set(p->orbitRadius * c, p->orbitRadius * s, 0.0f);
        RotateTo(sOrbitPos, sOrbitPos, lbl_803D5FF8);
        sOrbitPos += p->pos;
        break;
    case kDefOrbitGround:
        sOrbitPos.Set(p->orbitRadius * s + X(p->pos), Y(p->pos), p->orbitRadius * c + Z(p->pos));
        break;
    }
    return &sOrbitPos;
}
