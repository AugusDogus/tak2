// The update of CSimple: turning, scaling and fading in time, its bounding box, its carrier, its events and its shadow.
#define OWNS_80206BE4
#include "game/functions.h"
#include "game/camera.h"
#include "game/engine.h"
#include "game/lodbounds.h"
#include "game/query.h"
#include "game/script.h"
#include "game/simple.h"
#include "game/weapons.h"
#include "game/world.h"

// Data of the event that a CSimple with an AI script sends itself when a weapon hits it.
struct WeaponHitEvent {
    GP(Weapon) weapon;
    GP(S32) result;                 // 0x04, answer to the weapon
    GP(CSimple) actor;              // 0x08, the one that was hit
    GP(Vec3f) point;                // 0x0C
    GP(Vec3f) vel;                  // 0x10, of the missile or of the actor that was hit
    GP(Model) model;                // 0x14
    GP(Vec3f) normal;               // 0x18
};
SIZE_CHECK(WeaponHitEvent, 0x1C);

// Data of the events about a collision.
struct TouchEvent {
    GP(Vec3f) pos;
    GP(Vec3f) normal;
    S32 surface;                    // 0x08
};

// Bits of CSimple::Simple_v55.
enum {
    kUseCollisionLayers = 1,
    kUseLayerC0000000 = 2,
    kUseLayer20000000 = 4
};

enum { kNoMaterial = 0xFFFF };

// ActorLight::source
enum {
    kLightFloor = 1,
    kLightFloorOnce = 3,
    kLightFloorRead = 4
};

extern "C" {
extern S32 lbl_804056F0;                // 0x2000F: hit by a weapon, sent to itself
extern S32 lbl_804056F4;                // 0x30037: hit by a weapon, sent to the attacker
extern S32 lbl_804056F8;                // 0x20027: collision, sent to itself
extern S32 lbl_804056FC;                // 0x20061: collision, sent to the other actor
extern S32 lbl_80405700;                // 0x200BE: an actor got onto the sender
extern S32 lbl_80405704;                // 0x200BF: and left it
extern S32 lbl_8040570C;                // 0xFFFF: the number in an event id
extern S32 lbl_8040576C;                // EVENT_ACTOR_REMOVED
extern char lbl_803D55A8[0x40];         // name of the last surface type that was set
extern void* gShadows;                  // manager of the projected ground shadows

// Whether now is at or past the target when it started at from.
int Reached(CSimple* self, float target, float from, float now) asm("HasReachedValue");
CActor* StandsOn(CActor* self) asm("CProtagonist__GetParent");
int SetStandsOn(CActor* self, CActor* other) asm("CProtagonist__AttachTo");
Vec3f BoneStart(CActor* actor, int bone) asm("CActor__GetBoneStartPos");
Vec3f BoneEnd(CActor* actor, int bone) asm("CActor__GetBonePos");
int ResolveSurface(CSurfaceTable* table, char* name, int fallback, int size) asm("EnumTable__ResolveName");
int ResolveKineticSurface(CSurfaceTable* table, char* name, int fallback, int size) asm("SurfaceType__ResolveKineticName");
void AdvanceScript(ts_Actor* ts, int thread, unsigned ticks) asm("ts_Advance");

// The shadow is drawn from pos and rot. It fades out while the actor rises from fadeStart to fadeEnd above the ground.
void* CreateShadow(void* mgr, void* model, const Vec3f* pos, const Mtx33* rot, float width, float depth, const F32* alpha, int, int,
    float fadeStart, float fadeEnd, float viewDistance, float startHeight, float lift) asm("Render__CreateProjectedObject");
int SetShadowFade(void* mgr, void* shadow, float start) asm("Render__SetShadowFadeStart");
int FadeShadow(void* mgr, void* shadow, float target, float seconds) asm("Render__FadeShadow");
int HideShadow(void* mgr, void* shadow) asm("Render__HideShadow");
int ShowShadow(void* mgr, void* shadow) asm("Render__ShowShadow");
int SetShadowAlpha(void* mgr, void* shadow, float alpha) asm("Render__SetShadowStrength");
int DeleteShadow(void* mgr, GP(void)* shadow) asm("Render__DeleteShadow");

// sqrtf as an ordinary call, not the built-in function: CSimple__UpdateInstanceBounds needs it.
float SquareRoot(float) asm("sqrtf");

int CSimple__AngleReached(CSimple* self, float target, float from, float now);
void CSimple__UpdateInstanceBounds(CSimple* self);
void CSimple__UpdateObb(CSimple* self);
void CSimple__UpdateObbFromVolumes(CSimple* self, int force, int exact);
void CSimple__SendTouchEvents(CSimple* self, Vec3f* pos, Vec3f* normal, int surface, CActor* other);
void CSimple__UpdateCollisionMask(CSimple* self);
}

static inline int IsNonZero(const Vec3f& v)
{
    int r = 0;
    if (v.x != 0.0f || v.y != 0.0f || v.z != 0.0f) r = 1;
    return r;
}
static inline float Max(float a, float b, float c) { return Max(a, Max(b, c)); }
static inline float LargestSide(const Vec3f& v) { return Max(v.x, v.y, v.z); }
static inline void Copy(Vec3f& d, const Vec3f& s) { d = s; }
static inline void SetBox(ObbShape& shape, const Aabb& box)
{
    Copy(shape.box.lo, box.lo);
    Copy(shape.box.hi, box.hi);
    shape.radius = shape.box.hi.Length();
}

extern "C" {
// Changes the alpha to the target in the given time; die: the actor is removed when it gets there.
void CSimple__AlphaToTarget(CSimple* self, float target, float seconds, int die)
{
    ts_Actor* ts = self->ts;
    if (ts->alpha == target) return;
    self->targetAlpha = target;
    self->alphaRate = (target - ts->alpha) / seconds;
    self->dieAtTargetAlpha = die;
}

// Advances scale, alpha and rotation from their values at the start of the step.
void CSimple__AdvanceTransform(CSimple* self, float dt)
{
    if (!self->envActive) return;
    self->scale = self->oldScale;
    if (self->scaling) {
        self->scaleDelay = self->oldScaleDelay;
        if (self->scaleDelayed) {
            if (self->scaleDelay.x > 0.0f) {
                self->scaleDelay.x = self->scaleDelay.x - dt;
                if (self->scaleDelay.x < 0.0f) self->scaleDelay.x = 0.0f;
            }
            if (Y(self->scaleDelay) > 0.0f) {
                SetY(self->scaleDelay, Y(self->scaleDelay) - dt);
                if (Y(self->scaleDelay) < 0.0f) SetY(self->scaleDelay, 0.0f);
            }
            if (Z(self->scaleDelay) > 0.0f) {
                SetZ(self->scaleDelay, Z(self->scaleDelay) - dt);
                if (Z(self->scaleDelay) < 0.0f) SetZ(self->scaleDelay, 0.0f);
            }
        }
        if (self->scaleRate.x != 0.0f && self->scaleDelay.x == 0.0f) {
            self->scale.x += self->scaleRate.x * dt;
            if (Reached(self, self->targetScale.x, self->oldScale.x, self->scale.x)) self->scale.x = self->targetScale.x;
        }
        if (Y(self->scaleRate) != 0.0f && Y(self->scaleDelay) == 0.0f) {
            SetY(self->scale, Y(self->scaleRate) * dt + Y(self->scale));
            if (Reached(self, Y(self->targetScale), Y(self->oldScale), Y(self->scale))) SetY(self->scale, Y(self->targetScale));
        }
        if (Z(self->scaleRate) != 0.0f && Z(self->scaleDelay) == 0.0f) {
            SetZ(self->scale, Z(self->scaleRate) * dt + Z(self->scale));
            if (Reached(self, Z(self->targetScale), Z(self->oldScale), Z(self->scale))) SetZ(self->scale, Z(self->targetScale));
        }
        int scaled = 0;
        if (self->scale.x != 1.0f || Y(self->scale) != 1.0f || Z(self->scale) != 1.0f) scaled = 1;
        self->scaled = scaled;
        int flat = 0;
        if (self->scale.x == 0.0f || Y(self->scale) == 0.0f || Z(self->scale) == 0.0f) flat = 1;
        self->flat = flat;
        self->Actor_v11(flat);
    }
    self->ts->alpha = self->oldAlpha;
    if (self->alphaRate != 0.0f) {
        self->ts->alpha += self->alphaRate * dt;
        if ((self->targetAlpha <= self->oldAlpha && self->targetAlpha >= self->ts->alpha) ||
            (self->targetAlpha >= self->oldAlpha && self->targetAlpha <= self->ts->alpha))
            self->ts->alpha = self->targetAlpha;
    }
    int turn = 0;
    if (!self->Simple_v51()) turn = self->carrier == 0;
    if (turn) {
        turn = 0;
        if (self->angVel.x != 0.0f || Y(self->angVel) != 0.0f || Z(self->angVel) != 0.0f) turn = 1;
        Vec3f angVel = self->angVel;
        self->rotateDelay = self->oldRotateDelay;
        if (turn && self->rotateDelayed) {
            if (self->rotateDelay.x > 0.0f) {
                self->rotateDelay.x = self->rotateDelay.x - dt;
                if (self->rotateDelay.x < 0.0f) self->rotateDelay.x = 0.0f;
                else angVel.x = 0.0f;
            }
            if (Y(self->rotateDelay) > 0.0f) {
                SetY(self->rotateDelay, Y(self->rotateDelay) - dt);
                if (Y(self->rotateDelay) < 0.0f) SetY(self->rotateDelay, 0.0f);
                else SetY(angVel, 0.0f);
            }
            if (Z(self->rotateDelay) > 0.0f) {
                SetZ(self->rotateDelay, Z(self->rotateDelay) - dt);
                if (Z(self->rotateDelay) < 0.0f) SetZ(self->rotateDelay, 0.0f);
                else SetZ(angVel, 0.0f);
            }
            turn = 0;
            if (angVel.x != 0.0f || Y(angVel) != 0.0f || Z(angVel) != 0.0f) turn = 1;
        }
        if (turn) {
            self->angles = self->oldAngles + angVel * dt;
            self->turned = 1;
            float x = WrapPi(self->angles.x);
            float y = WrapPi(Y(self->angles));
            float z = WrapPi(Z(self->angles));
            self->angles.Set(x, y, z);
            if (self->rotatingToX && CSimple__AngleReached(self, self->targetAngles.x, self->oldAngles.x, self->angles.x))
                self->angles.x = self->targetAngles.x;
            if (self->rotatingToY && CSimple__AngleReached(self, Y(self->targetAngles), Y(self->oldAngles), Y(self->angles)))
                SetY(self->angles, Y(self->targetAngles));
            if (self->rotatingToZ && CSimple__AngleReached(self, Z(self->targetAngles), Z(self->oldAngles), Z(self->angles)))
                SetZ(self->angles, Z(self->targetAngles));
        } else {
            self->angles = self->oldAngles;
        }
        // Turns with what it stands on.
        if (!self->rotatingToY && self->support) {
            CActor* support = StandsOn(self);
            if (support == self->support) {
                float yaw;
                if (IsType(support, kClass_Simple)) yaw = ((CSimple*)support)->angles.y - self->supportYaw;
                else yaw = self->supportYaw * dt;
                if (yaw != 0.0f) {
                    SetY(self->angles, WrapPi(Y(self->angles) + yaw));
                    self->turned = 1;
                }
            }
        }
        if (self->turned) {
            self->rot.SetRotX(self->angles.x);
            self->rot.RotateZ(Z(self->angles));
            self->rot.RotateY(Y(self->angles));
        } else {
            self->rot.Assign(self->oldRot);
        }
    }
    if (self->carrier && self->alignToCarrier != 0.0f) {
        self->carrierYaw *= Max(1.0f - dt / self->alignToCarrier, 0.0f);
        self->alignToCarrier -= dt;
        self->alignToCarrier = Max(self->alignToCarrier, 0.0f);
    }
}

// Unit vector from a point to the actor.
void CSimple__GetVectorAwayFrom(CSimple* self, const Vec3f* from, Vec3f* out)
{
    Vec3f d = self->pos - *from;
    *out = d;
    float length = out->Length();
    *out *= 1.0f / length;
}

float CSimple__GetDistanceSquaredTo(CSimple* self, const Vec3f* point) { return DistSq(*point, self->pos); }
}

void CSimple::ProtagonistOn(CActor* who)
{
    if (!protagonistOn) {
        int event = lbl_80405700;
        protagonistOn = who;
        if (event) CEventDispatcher__SendTo(&gEvents, event, 0, who, this);
    }
}

void CSimple::ProtagonistOff(CActor* who)
{
    int event = lbl_80405704;
    protagonistOn = 0;
    if (event) CEventDispatcher__SendTo(&gEvents, event, 0, who, this);
}

static inline void WakeUp(CSimple* self)
{
    if (!self->envActiveLocked) {
        self->envActive = 1;
        CSimple__UpdateCollisionMask(self);
    }
}

// Wakes up when it stands on an actor that is awake.
void CSimple::Simple_v50()
{
    CActor* support = StandsOn(this);
    if (support) {
        if (!IsType(support, kClass_Simple)) WakeUp(this);
        else if (((CSimple*)support)->envActive) WakeUp(this);
    }
}

// Tells the AI script about the hit, if there is one, then the attacker.
int CSimple::Protagonist_v35(CActor* by, Weapon* weapon, Vec3f* point, Vec3f* normal, F32 a, F32 b, char* xf, S32* result, int surface)
{
    if (ts->threads[TS_THREAD_AI]) {
        WeaponHitEvent hit;
        hit.weapon = weapon;
        hit.result = result;
        hit.actor = this;
        hit.model = ts->model;
        hit.point = point;
        hit.vel = (Vec3f*)xf;
        hit.normal = normal;
        EventHandler& handler = *this;
        CEventDispatcher__Send((char*)&gEvents, lbl_804056F0, (int)&hit, by, &handler);
    }
    CEventDispatcher__SendTo(&gEvents, lbl_804056F4, 0, this, by);
    return 1;
}

extern "C" {
// Reads the data of the event of a weapon hit; null pointers are left out.
void Simple__GetWeaponHitInfo(WeaponHitEvent* hit, Weapon** weapon, S32** result, CSimple** actor, Vec3f* point, Vec3f* normal,
    Vec3f* velOut, Model** model)
{
    Vec3f* vel = velOut;
    if (weapon) *weapon = hit->weapon;
    if (result) *result = hit->result;
    if (actor) *actor = hit->actor;
    if (model) *model = hit->model;
    if (point) *point = *hit->point;
    if (vel) *vel = *hit->vel;
    if (normal) *normal = *hit->normal;
}

// Sets the surface type by name, "Default" for an empty one. Returns the name of the type that was found. Without any only
// the kinetic types are good.
char* CSimple__SetSurfaceTypeByName(CSimple* self, const char* name, int any)
{
    if (strlen(name) != 0) strncpy(lbl_803D55A8, name, sizeof(lbl_803D55A8));
    else strcpy(lbl_803D55A8, "Default");
    lbl_803D55A8[sizeof(lbl_803D55A8) - 1] = 0;
    if (any) self->surfaceType = ResolveSurface(gSurfaces, lbl_803D55A8, -1, sizeof(lbl_803D55A8));
    else self->surfaceType = ResolveKineticSurface(gSurfaces, lbl_803D55A8, -1, sizeof(lbl_803D55A8));
    return lbl_803D55A8;
}

// Updates the bounding sphere and box of the instance.
void CSimple__UpdateInstanceBounds(CSimple* self)
{
    float box = LenSq(self->box.box.hi);
    float radius = self->boundingRadius * LargestSide(self->scale);
    self->ts->radius = SquareRoot(Max(box, radius * radius));
    self->ts->UpdateBounds();
}

static inline void SetProduct(Vec3f& d, const Vec3f& a, const Vec3f& b) { d.Set(a.x * b.x, a.y * b.y, a.z * b.z); }

static inline void SetScaledBox(ObbShape& shape, const Aabb& box)
{
    { Vec3f a, b, c; }      // not used, but they have a place on the stack
    SetBox(shape, box);
}

// Makes the bounding box for the current scale.
void CSimple__UpdateObb(CSimple* self)
{
    Aabb box;
    SetProduct(box.hi, self->obbHalfSize, self->scale);
    box.lo = -box.hi;
    SetScaledBox(self->box, box);
    self->obbCenterLocal = self->obbCenterUnscaled * Mat33(self->scale);
    self->UpdateObbCenter();
    CSimple__UpdateInstanceBounds(self);
}

// Moves the model relative to the actor; local: the offset turns with the actor.
void CSimple__SetModelOffset(CSimple* self, const Vec3f* offset, int local)
{
    int shifted = 0;
    self->modelOffset = *offset;
    self->shiftIsLocal = local;
    if (offset->x != 0.0f || offset->y != 0.0f || offset->z != 0.0f) shifted = 1;
    self->shifted = shifted;
}

// Whether the target angle lies between two angles that are less than half a turn apart, also across pi.
int CSimple__AngleReached(CSimple*, float target, float from, float now)
{
    if (Abs(from - now) > lbl_80406F68) {
        if (from < 0.0f) {
            if (target < 0.0f) now = now - lbl_80406F6C;
            else from = from + lbl_80406F6C;
        } else {
            if (target < 0.0f) from = from - lbl_80406F6C;
            else now = now + lbl_80406F6C;
        }
    }
    return (target >= from && target <= now) || (target >= now && target <= from);
}

static inline const CollisionVolume& At(const CollisionVolumeSet* volumes, int i) { return volumes->volumes[i]; }

// Makes the bounding box from the volumes on the bones. exact: from the corners of the volumes, not from their spheres.
void CSimple__UpdateObbFromVolumes(CSimple* self, int force, int exact)
{
    CollisionVolumeSet* volumes = self->volumes;
    if (!volumes) return;
    if (!self->useVolumes && !force) return;
    Aabb box;
    AABB__SetEmpty(&box);
    if (exact) {
        for (unsigned i = 0; i < (U32)volumes->count; i++) {
            const CollisionVolume* volume = &volumes->volumes[i];
            Vec3f p[8];
            const ObbShape& shape = volume->box;
            const Aabb& b = shape.box;
            p[0] = b.Lo();
            p[1] = b.Lo(); p[1].z = b.Hi().z;
            p[2] = b.Lo(); p[2].y = b.Hi().y;
            p[3] = b.Hi(); p[3].x = b.Lo().x;
            p[4] = b.Lo(); p[4].x = b.Hi().x;
            p[5] = b.Hi(); p[5].y = b.Lo().y;
            p[6] = b.Hi(); p[6].z = b.Lo().z;
            p[7] = b.Hi();
            Mtx44 m;
            BoneDef* def = ((Bone*)CProtagonist__GetVolumeBone(self, i))->def;
            m.Mul(def->bind, ((Bone*)CProtagonist__GetVolumeBone(self, i))->world);
            for (int k = 0; k < 8; k++) p[k] = m.Transform(p[k] + *CProtagonist__GetVolumeCenter(self, i));
            AABB__AddPoints(&box, p, 8);
        }
    } else {
        for (unsigned i = 0; i < (U32)volumes->count; i++) {
            float r = At(volumes, i).box.radius;
            Mtx44 m;
            BoneDef* def = ((Bone*)CProtagonist__GetVolumeBone(self, i))->def;
            m.Mul(def->bind, ((Bone*)CProtagonist__GetVolumeBone(self, i))->world);
            Vec3f center = m.Transform(*CProtagonist__GetVolumeCenter(self, i));
            Vec3f extent(r, r, r);
            Vec3f lo = center - extent;
            Vec3f hi = center + extent;
            AABB__AddPoint(&box, &lo);
            AABB__AddPoint(&box, &hi);
        }
    }
    Vec3f half = (box.hi - box.lo) * 0.5f;
    self->obbCenterLocal = box.lo + half;
    self->obbCenterUnscaled = self->obbCenterLocal;
    box.lo = -half;
    box.hi = half;
    SetBox(self->box, box);
    self->UpdateObbCenter();
    self->ts->radius = LargestSide(box.hi);
    self->ts->radius *= 2.0f;
    self->ts->UpdateBounds();
}

// Attaches the actor to a bone of the carrier, or detaches it when that is 0. blend is the place between the two ends of the bone.
void CSimple__SetCarrier(CSimple* self, CActor* carrier, U8 bone, float blend)
{
    if (carrier) {
        self->carrierBone = bone;
        self->carrierBoneBlend = blend;
        self->carrier = carrier;
        Vec3f a;
        a = carrier->rot.Fwd();
        float theirs = Yaw(a);
        Vec3f b;
        b = self->rot.Fwd();
        float mine = Yaw(b);
        self->carrierYaw = WrapPi(mine - theirs);
        self->alignToCarrier = 0.0f;
        SetStandsOn(self, carrier);
        if (self->shadow) FadeShadow(gShadows, self->shadow, 0.0f, 1.0f);
    } else {
        if (self->carrier && !IsType(self->carrier, kClass_Simple)) {
            Matrix3__ToEulerAngles(&self->rot, &self->angles);
            float x = WrapPi(X(self->angles));
            float y = WrapPi(Y(self->angles));
            float z = WrapPi(Z(self->angles));
            Self(self->angles).Set(x, y, z);
        }
        self->carrier = 0;
        SetStandsOn(self, 0);
        if (self->shadow) FadeShadow(gShadows, self->shadow, 1.0f, 0.5f);
    }
    CSimple__UpdateCollisionMask(self);
}
}

// Applies the scale and the offset of the model to the matrix of the instance.
void CSimple::Actor_v21()
{
    if (scaled) ts->mtx.PreScale(scale);
    if (shifted) {
        Vec3f p;
        p = ts->mtx.Pos();
        if (shiftIsLocal) {
            // v * rot written out: the operator gives other code here.
            const Vec3f& v = modelOffset;
            const F32* m = rot.m;
            p += Vec3f(v.x * m[0] + v.y * m[3] + v.z * m[6], v.x * m[1] + v.y * m[4] + v.z * m[7], v.x * m[2] + v.y * m[5] + v.z * m[8]);
        } else {
            p += modelOffset;
        }
        ts->mtx.SetPos(p);
    }
}

// Starts the fade out if one is wanted; 1 when the actor can be removed at once.
int CSimple::Actor_v08()
{
    int removeNow;
    if (!fadeOutBeforeRemoval) {
        removeNow = 1;
    } else {
        CSimple__AlphaToTarget(this, 0.0f, fadeOutTime, 1);
        fadeOutBeforeRemoval = 0;
        removeNow = 0;
    }
    return removeNow;
}

// Wakes the actor up or puts it to sleep by its level of detail, and runs the AI script while it is awake.
void CSimple::Actor_v14()
{
    currentLOD = gWorldObj3818->ComputeLevel(pos);
    int awake = 0;
    if (forceFirstFrame != 0 || currentLOD <= activeLOD || deathDelay > 0.0f) awake = 1;
    if (!envActiveLocked) {
        envActive = awake;
        CSimple__UpdateCollisionMask(this);
    }
    if (!envActive && !envActiveLocked) Simple_v50();
    if (!alwaysOnStage && onActiveList != envActive) {
        if (envActive) {
            Cast__QueueWake((int)(CActorMgr*)gActorMgr, this);
            onActiveList = 1;
        } else {
            Cast__QueueSleep((int)(CActorMgr*)gActorMgr, this);
            onActiveList = 0;
        }
    }
    if (envActive) {
        if (ts->threads[TS_THREAD_AI])
            AdvanceScript(ts, TS_THREAD_AI, (U16)(gTime.dt * (float)kScriptTicksPerSecond + 0.5f));
        touched = 0;
    }
}

// Remembers the values from which the step starts, and the place on what it stands on.
void CSimple::Protagonist_v25(F32 dt)
{
    if (envActive) {
        oldRot.Assign(rot);
        oldAngles = angles;
        oldRotateDelay = rotateDelay;
        oldScale = scale;
        oldScaleDelay = scaleDelay;
        oldAlpha = ts->alpha;
        if (support) {
            posOnSupport = support->rot * (pos - support->Pos());
            supportYaw = IsType(support, kClass_Simple) ? ((CSimple*)(CActor*)support)->angles.y : support->angVel.y;
        }
    }
}

void CSimple::Protagonist_v26(F32 dt)
{
    if (envActive) {
        CSimple__AdvanceTransform(this, dt);
        UpdateObbCenter();
    }
}

void CSimple::Protagonist_v27(F32 dt)
{
    if (envActive) turned = 0;
}

// Material of what the ray hit, kNoMaterial if there is none.
static inline U16 GetHitMaterial(const RayShape* ray, PooledListChunk* list)
{
    if (ray->KeepsHit()) {
        const CollisionPair* pair = ray->hit;
        switch (pair->kind) {
        case kPairRayMesh:
            return ((const RayMeshPair*)pair)->Best()->triangle->material;
        case kPairRayObb:
            if (IsType(RayHit::FindContact(list, *ray)->b, kClass_40000000))
                return ((StaticBox*)(ObbShape*)((const RayObbPair*)pair)->box)->material;
            break;
        }
    }
    return kNoMaterial;
}

// Ends the turns, scalings and fades that got to their target, and reads the colour of the ground for the light.
void CSimple::Actor_v16()
{
    if (!envActive) return;
    if (rotatingToX && Abs(angles.x - targetAngles.x) < 0.0001f) {
        rotatingToX = 0;
        angVel.x = 0.0f;
    }
    if (rotatingToY && Abs(angles.y - targetAngles.y) < 0.0001f) {
        rotatingToY = 0;
        angVel.y = 0.0f;
    }
    if (rotatingToZ && Abs(angles.z - targetAngles.z) < 0.0001f) {
        rotatingToZ = 0;
        angVel.z = 0.0f;
    }
    if (rotateDelayed) rotateDelayed = IsNonZero(rotateDelay);
    if (scaling) {
        CSimple__UpdateObb(this);
        if (scaleRate.x != 0.0f && Abs(scale.x - targetScale.x) < 0.0001f) {
            scaleRate.x = 0.0f;
            if (dieAtTargetScale[0]) CActor__MarkForDeath(this, 0.0f);
        }
        if (Y(scaleRate) != 0.0f && Abs(scale.y - targetScale.y) < 0.0001f) {
            ::SetY(scaleRate, 0.0f);
            if (dieAtTargetScale[1]) CActor__MarkForDeath(this, 0.0f);
        }
        if (Z(scaleRate) != 0.0f && Abs(scale.z - targetScale.z) < 0.0001f) {
            ::SetZ(scaleRate, 0.0f);
            if (dieAtTargetScale[2]) CActor__MarkForDeath(this, 0.0f);
        }
        int scales = 0;
        if (scaleRate.x != 0.0f || Y(scaleRate) != 0.0f || Z(scaleRate) != 0.0f) scales = 1;
        scaling = scales;
        int delayed = 0;
        const Vec3f& delay = scaleDelay;
        if (delay.x != 0.0f || delay.y != 0.0f || delay.z != 0.0f) delayed = 1;
        scaleDelayed = delayed;
    }
    if (alphaRate != 0.0f && Abs(ts->alpha - targetAlpha) < 0.0001f) {
        alphaRate = 0.0f;
        if (dieAtTargetAlpha) CActor__MarkForDeath(this, 0.0f);
    }
    if (light.source == kLightFloor || light.source == kLightFloorOnce) {
        CQueryXZ query;
        query.includeMask = kLayerC0000000;
        const RayShape* ray = &query.ray;
        query.Above(pos, 1.0f);
        PooledListChunk* list = CastQuery(&query);
        if (list) {
            CActor__SetFloorLightColor(this, GetHitMaterial(ray, list));
            if (light.source == kLightFloorOnce) CActor__SetLightSource(this, kLightFloorRead);
        } else {
            CActor__SetFloorLightColor(this, kNoMaterial);
        }
    }
    CActor__EndStep(this);      // CActor::Actor_v16
    if (frameEvent >= 0) HandleEvent(frameEvent, 0, this);
}

// Affine matrix times rotation.
static inline Mtx44 operator*(const Mtx44& a, const Mtx33& b)
{
    PORT_TEMP0(Mtx44, r);
    float x0 = a.m[0][0], y0 = a.m[0][1], z0 = a.m[0][2];
    r.m[0][0] = x0 * b.m[0] + y0 * b.m[3] + z0 * b.m[6];
    r.m[0][1] = x0 * b.m[1] + y0 * b.m[4] + z0 * b.m[7];
    r.m[0][2] = x0 * b.m[2] + y0 * b.m[5] + z0 * b.m[8];
    r.m[0][3] = 0.0f;
    float x1 = a.m[1][0], y1 = a.m[1][1], z1 = a.m[1][2];
    r.m[1][0] = x1 * b.m[0] + y1 * b.m[3] + z1 * b.m[6];
    r.m[1][1] = x1 * b.m[1] + y1 * b.m[4] + z1 * b.m[7];
    r.m[1][2] = x1 * b.m[2] + y1 * b.m[5] + z1 * b.m[8];
    r.m[1][3] = 0.0f;
    float x2 = a.m[2][0], y2 = a.m[2][1], z2 = a.m[2][2];
    r.m[2][0] = x2 * b.m[0] + y2 * b.m[3] + z2 * b.m[6];
    r.m[2][1] = x2 * b.m[1] + y2 * b.m[4] + z2 * b.m[7];
    r.m[2][2] = x2 * b.m[2] + y2 * b.m[5] + z2 * b.m[8];
    r.m[2][3] = 0.0f;
    float x3 = a.m[3][0], y3 = a.m[3][1], z3 = a.m[3][2];
    r.m[3][0] = x3 * b.m[0] + y3 * b.m[3] + z3 * b.m[6];
    r.m[3][1] = x3 * b.m[1] + y3 * b.m[4] + z3 * b.m[7];
    r.m[3][2] = x3 * b.m[2] + y3 * b.m[5] + z3 * b.m[8];
    r.m[3][3] = 1.0f;
    return r;
}
static inline Vec3f operator*(float s, const Vec3f& v) { return Vec3f(v.x * s, v.y * s, v.z * s); }
// Rotations that are applied before the matrix.
static inline void PreRotateX(Mtx44& m, float a) { PORT_TEMP0(Mtx44, r); r.Ref().SetRotX(a); m.Mul(r, m); }
static inline void PreRotateY(Mtx44& m, float a) { PORT_TEMP0(Mtx44, r); r.Ref().SetRotY(a); m.Mul(r, m); }
static inline void PreRotateZ(Mtx44& m, float a) { PORT_TEMP0(Mtx44, r); r.Ref().SetRotZ(a); m.Mul(r, m); }

// Moves the actor with the bone of its carrier, then the model and what is attached to it.
void CSimple::Actor_v12()
{
    if (!envActive) return;
    if (carrier) {
        Mtx33& r = rot;
        r.Assign(carrier->rot);
        r.RotateY(carrierYaw);
        Vec3f delta = carrierDelta * rot;
        Vec3f at;
        if (carrierBoneBlend == 0.0f) at = BoneStart(carrier, carrierBone);
        else if (carrierBoneBlend == 1.0f) at = BoneEnd(carrier, carrierBone);
        else at = BoneStart(carrier, carrierBone) + carrierBoneBlend * (BoneEnd(carrier, carrierBone) - BoneStart(carrier, carrierBone));
        pos = at + delta;
        if (carrierOrientToBone) {
            PORT_TEMP0(Mtx44, bone);
            Bone__GetModelMatrix(CActor__GetBoneById(carrier, carrierBone), &bone);
            PORT_TEMP0(Mtx44, m);
            m = bone * carrier->rot;
            const Vec3f& a = carrierBoneAngles;
            PreRotateX(m, a.x);
            PreRotateZ(m, a.z);
            PreRotateY(m, a.y);
            rot.SetRow(0, m.Row(0));
            rot.SetRow(1, m.Row(1));
            rot.SetRow(2, m.Row(2));
        }
        Actor_v20();
        if (IsType(carrier, kClass_Simple)) {
            angles = ((CSimple*)(CActor*)carrier)->angles;
            AddY(angles, carrierYaw);
        }
    }
    CProtagonist__Animate(this, forceFirstFrame);
    CSimple__UpdateObbFromVolumes(this, 0, 0);
    forceFirstFrame = 0;
}

static inline CActor* AsProtagonist(CActor* actor) { return IsType(actor, kClass_Protagonist) ? actor : 0; }

// Reports a collision, with the normal of the terrain or up.
void CSimple::Protagonist_v33(CActor* other, Contact* contact)
{
    CActor* protagonist = AsProtagonist(other);
    Vec3f at = pos;
    Vec3f normal(0.0f, 1.0f, 0.0f);
    if (contact->touches && contact->touches->pair->kind == kPairObbMesh) {
        normal = *ObbMeshPair__GetNormalSum(contact->touches->pair);
        if (!Normalize(normal)) normal.Set(0.0f, 1.0f, 0.0f);
    }
    CSimple__SendTouchEvents(this, &at, &normal, 0, protagonist);
    touched = 1;
}

extern "C" {
// Sends the events of a collision to the actor itself and to the other one, if there is one.
void CSimple__SendTouchEvents(CSimple* self, Vec3f* pos, Vec3f* normal, int surface, CActor* other)
{
    TouchEvent touch;
    touch.pos = pos;
    touch.normal = normal;
    touch.surface = surface;
    EventHandler& handler = *self;
    CEventDispatcher__Send((char*)&gEvents, lbl_804056F8, (int)&touch, other, &handler);
    if (other) CEventDispatcher__SendTo(&gEvents, lbl_804056FC, (int)&touch, self, other);
}

// Sets the layers that the actor collides with.
void CSimple__UpdateCollisionMask(CSimple* self)
{
    int use = self->Simple_v55();
    Flags layers;
    layers.v = 0;
    if (use & kUseCollisionLayers) layers = self->collisionLayers;
    if (use & kUseLayerC0000000) layers |= kLayerC0000000;
    if (use & kUseLayer20000000) layers |= kLayer20000000;
    if (self->alwaysOnStage) layers |= kLayer20000000;
    layers |= self->collisionLayers.Only(kLayer00400000);
    self->includeMask = layers;
}
}

static inline int IsCarried(const CSimple* self)
{
    int r = 1;
    if (!self->carrier) r = 0;
    return r;
}

// No collision while it is asleep or carried.
int CSimple::Simple_v55()
{
    int use = collisionParticipating;
    if (use != -1) return use;
    if (!envActive) return 0;
    if (IsCarried(this)) return 0;
    return kUseCollisionLayers | kUseLayer20000000;
}

// Forgets the ignored actor when that is removed, then calls the entry point of the AI script for events.
void CSimple::HandleEvent(int id, void* data, CActor* sender)
{
    int removed = lbl_8040576C;
    if (removed && (id & lbl_8040570C) == removed) {
        CActor* ignored = ignoredActor;
        if (ignored && sender == ignored) {
            ignoreInterface = 0;
            ignoreActor = 0;
            ignoredActor = 0;
        }
    }
    if (ts->threads[TS_THREAD_AI]) {
        int label = eventLabel;
        if (label >= 0) AnimScript__CallActorLabel((char*)(ts_Actor*)ts, label, id, (int)data, (int)sender);
    }
}

extern "C" {
// Stops all rotation.
void CSimple__ClearRotateToAngle(CSimple* self)
{
    self->rotatingToX = 0;
    self->rotatingToY = 0;
    self->rotatingToZ = 0;
    ZeroVec(self->angVel);
    ZeroVec(self->rotateDelay);
    self->rotateDelayed = 0;
}

void CSimple__AddShadow(CSimple* self, float width, float depth)
{
    self->shadow = CreateShadow(gShadows, 0, &self->pos, &self->rot, width, depth, &self->ts->alpha, 0, 0, 1.0f, 10.0f, 20.0f, 0.5f, 0.05f);
    SetShadowFade(gShadows, self->shadow, 0.8f);
}

void CSimple__HideShadow(CSimple* self, int hide)
{
    void* shadow = self->shadow;
    if (shadow) {
        if (hide) HideShadow(gShadows, shadow);
        else ShowShadow(gShadows, shadow);
    }
}

void CSimple__SetShadowAlpha(CSimple* self, float alpha)
{
    void* shadow = self->shadow;
    if (shadow) SetShadowAlpha(gShadows, shadow, alpha);
}

void CSimple__DestroyShadow(CSimple* self)
{
    if (self->shadow) {
        if (gShadows) {
            DeleteShadow(gShadows, &self->shadow);
            self->shadow = 0;
        }
    }
}

// CSimple::GetTypeName. As a member it would put the vtables of the class into this file.
const char* CSimple__GetTypeName(CSimple*) { return "Simple"; }
}

// Appends the name in parentheses.
void CSimple::StageEntity_v05(char* text)
{
    strcat(text, "(");
    strcat(text, name);
    strcat(text, ")");
}
