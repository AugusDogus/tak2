// Attachers: models, particle emitters, winds and actors that are kept at a place on a bone of another actor.
#define OWNS_80284100
#include "game/functions.h"
#include "game/actor.h"
#include "game/collision.h"
#include "game/light.h"
#include "game/lodbounds.h"
#include "game/model.h"
#include "game/offset.h"
#include "game/script.h"

// The two halves of Attacher::id.
struct AttacherId {
    U16 index;
    U16 serial;
};

// The lights of an instance, set up by their constructor.
struct NewLightSet : LightSet {
    NewLightSet() asm("LightSet__Construct");
};

extern "C" {
extern char lbl_80344EA0[];             // vtable of PooledObject
extern char lbl_8037FE18[];             // vtable of RayObbPair
// kRaySideMask and kRayModeMask, not const here: the order of the loads depends on it, and one is read again after a call.
extern U32 raySideMask asm("lbl_80406FD4");
extern U32 rayModeMask asm("lbl_80406FD8");

U32 CreateEmitter(const char* effect, const Vec3f* pos, const Vec3f* vel, int, int, int, int, int, int) asm("ParticleEmitter__Create");
Vec3f GetBoneStart(CActor* actor, int bone) asm("CActor__GetBoneStartPos");
Vec3f GetBoneEnd(CActor* actor, int bone) asm("CActor__GetBonePos");

void Attacher__FreeAll();
int Attacher__PlaceAtHit(CProtagonist* actor, const Vec3f* start, const Vec3f* dir, Attacher* self);
int Attacher__PlaceOnBone(CActor* actor, Bone* bone, float t, Attacher* self);
void Attacher__Free(Attacher* self);
void Attacher__SetEnabled(U32 id, int enable);
}

static inline AttacherId* IdParts(Attacher* self) { return (AttacherId*)&self->id; }

// Mtx44::SetEulerZXY; that one stands before Mul in its class, so its products would not be inlined.
static inline void SetEulerZXY(Mtx44& m, const Vec3f& a)
{
    Mtx44 rotX;
    Mtx44& x = rotX;
    Mtx44 y;
    Mtx44 z;
    Mtx44 xy;
    x.SetRotX(a.x);
    y.SetRotY(a.y);
    z.SetRotZ(a.z);
    xy.Mul(x, y);
    m.Mul(z, xy);
}

static inline void SetRecords(AttacherMgr& mgr, Attacher* records) { mgr.records = records; }

// Instance::UpdateBounds with the distance passed on as a double, which the code of Attacher__AttachActorToBone needs.
static inline Model* Lod(Instance* inst, double distance)
{
    if (!(inst->flags & kInstanceLods)) return inst->model;
    if (!(distance >= inst->lods->distance[0])) return inst->lods->models[0];
    if (!((float)distance >= inst->lods->distance[1])) return inst->lods->models[1];
    return inst->lods->models[2];
}
static inline void UpdateBounds(Instance* inst, float distance)
{
    if (inst->state & kInstanceEffect) {
        inst->effect->UpdateBounds(inst);
    } else {
        Model* model = Lod(inst, distance);
        if (model) {
            inst->center = inst->mtx.Transform(model->center);
            inst->box.lo = inst->center - inst->radius;
            inst->box.hi = inst->center + inst->radius;
        }
    }
}

// RayShape with a constructor that sets no limits and no flags.
struct LocalRay : CollisionShape {
    Vec3f start;
    Vec3f dir;
    U32 flags;
    F32 t0, t1;
    F32 t;
    GP(CollisionPair) hit;
    S32 active;

    Vec3f& Start() { return start; }
    Vec3f& Dir() { return dir; }
    void SetFlags(U32 bits, U32 mask) { flags = (flags & ~mask) | (bits & mask); }
    void Set(const Vec3f& s, const Vec3f& d) { start = s; dir = d; }
    LocalRay()
    {
        type = kShapeRay;
        Start().Set(0.0f, 0.0f, 0.0f);
        Dir().Set(1.0f, 0.0f, 0.0f);
        flags = 0;
        active = 0;
    }
};
SIZE_CHECK(LocalRay, sizeof(RayShape));

// RayObbPair on the stack, with its constructor and destructor inline.
struct LocalRayObbPair {
    U32 data[sizeof(RayObbPair) / 4];

    RayObbPair* Get() { return (RayObbPair*)data; }
    void SetVtable(char* vtable) { OFF(char*, this, 0x10) = vtable; }
    LocalRayObbPair()
    {
        SetVtable(lbl_80344EA0);
        Get()->pool = 0;
        Get()->kind = kPairRayObb;
        Get()->ray = 0;
        Get()->box = 0;
        SetVtable(lbl_8037FE18);
        Get()->linked = 0;
        Get()->done = 0;
    }
    ~LocalRayObbPair()
    {
        SetVtable(lbl_8037FE18);
        if (Get()->linked) {
            RayShape* ray = Get()->ray;
            CollisionPair* hit = Get()->prevHit;
            float limit = Get()->prevLimit;
            if (ray->active && Get() == ray->hit) {
                ray->hit = hit;
                switch (ray->flags & rayModeMask) {
                case 0x10: ray->t1 = limit; break;
                case 0x20: ray->t0 = limit; break;
                case 0x30: ray->t = limit; break;
                }
            }
        }
        SetVtable(lbl_80344EA0);
    }
};

extern "C" {

// Sets up the manager with room for count attachers.
int AttacherMgr__Initialize(int count)
{
    memset(&lbl_803D61E8, 0, sizeof(AttacherMgr));
    if (!count) return 1;
    AttacherMgr* mgr = &lbl_803D61E8;
    mgr->count = count;
    SetRecords(lbl_803D61E8, (Attacher*)MemAlloc(count * sizeof(Attacher), 8));
    SList__Init(&mgr->free, 4);
    SList__LinkArray(&mgr->free, mgr->records, mgr->count, sizeof(Attacher));
    SList__Init(&mgr->used, 4);
    Attacher* a = lbl_803D61E8.records;
    for (int i = 0; i < lbl_803D61E8.count; i++, a++) {
        a->id = 0;
        a->flags = 0;
    }
    return 1;
}

// Frees all attachers and clears the ids of the free ones.
void AttacherMgr__Reset()
{
    Attacher__FreeAll();
    for (Attacher* a = lbl_803D61E8.free.head; a; a = a->next) a->id = 0;
}

// Frees all attachers and the memory of the manager.
void AttacherMgr__Shutdown()
{
    Attacher__FreeAll();
    AttacherMgr* mgr = &lbl_803D61E8;
    if (mgr->records) MemFree(mgr->records);
    memset(mgr, 0, sizeof(AttacherMgr));
}

// Takes an attacher from the free list and gives it a new id; 0 if there is none left.
Attacher* Attacher__Alloc()
{
    AttacherMgr* mgr = &lbl_803D61E8;
    if (!mgr->free.head) return 0;
    Attacher* self = (Attacher*)SList__PopFront(&mgr->free);
    IdParts(self)->index = self - mgr->records;
    IdParts(self)->serial = mgr->serial++;
    if (self->id == 0) IdParts(self)->serial = mgr->serial++;    // 0 means no attacher
    SList__PushFront(&mgr->used, self);
    self->flags = 0;
    return self;
}

void Attacher__FreeAllForOwner(CActor* owner)
{
    Attacher* next = lbl_803D61E8.used.head;
    while (next) {
        Attacher* a = next;
        next = next->next;
        if (a->owner == owner) Attacher__Free(a);
    }
}

// Enables or disables everything that is attached to the actor.
void Attacher__SetEnabledForOwner(CActor* owner, int enable)
{
    for (Attacher* a = lbl_803D61E8.used.head; a; a = a->next)
        if (a->owner == owner) Attacher__SetEnabled(a->id, enable);
}

// Frees all attachers.
void Attacher__FreeAll()
{
    while (lbl_803D61E8.used.head) Attacher__Free(lbl_803D61E8.used.head);
}

// Moves everything that is attached along with its bone, once per frame, and frees the attachers whose time is over.
void Attacher__UpdateAll()
{
    if (!lbl_803D61E8.used.head) return;
    float dt = gTime.dt;
    Attacher* next = lbl_803D61E8.used.head;
    while (next) {
        Attacher* a = next;
        next = next->next;
        if (a->life != 0.0f) {
            a->life -= dt;
            if (a->life <= 0.0f) {
                Attacher__Free(a);
                continue;
            }
        }
        if (a->flags & kAttacherDisabled) continue;
        Mtx44 local;
        Mtx44 world;
        world.Mul(a->bone->world, a->owner->ts->mtx);
        a->pos = world.Transform(a->local);
        if (a->flags & kAttacherDirection) {
            a->dir = world.Fwd();
            a->dir.Normalize();
            a->dir *= a->dirLength;
        }
        Mat33 rot;
        Vec3f angles;
        switch (a->flags & kAttacherKindMask) {
        case kAttacherInstance:
            SetEulerZXY(local, a->angles);
            local.PostTranslate(a->local);
            a->instance->inst.mtx = local * world;
            a->instance->inst.UpdateBounds();
            break;
        case kAttacherActor:
            rot.Set(world);
            if (a->flags & kAttacherEuler) {
                Matrix3__ToEulerAngles(&rot, &angles);
                angles.Set(WrapPi(angles.x), WrapPi(angles.y), WrapPi(angles.z));
                a->actor->rot.SetRotX(angles.x);
                a->actor->rot.RotateY(angles.y);
                a->actor->rot.RotateZ(angles.z);
            } else {
                a->actor->rot.Assign(rot);
            }
            a->actor->pos = GetBoneStart(a->owner, a->bone->b.id);
            if (a->flags & kAttacherNotify) {
                a->actor->Actor_v20();
                a->actor->Actor_v17();
            }
            break;
        }
    }
}

// Attaches a model where the segment start, start + dir hits the actor. Returns the id of the attacher, 0 if it misses.
// life is in seconds here and below, 0 for ever.
U32 Attacher__AttachModelAtHit(Model* model, CProtagonist* actor, const Vec3f* start, const Vec3f* dir, float life)
{
    Attacher* self = Attacher__Alloc();
    if (!self) return 0;
    if (!Attacher__PlaceAtHit(actor, start, dir, self) || !(self->instance = (PooledInstance*)InstancePool__Alloc(self))) {
        Attacher__Free(self);
        return 0;
    }
    self->instance->inst.model = model;
    self->instance->inst.radius = model->radius;
    self->instance->inst.mtx.SetIdentity();
    self->instance->inst.mtx.SetTranslate(self->pos);
    self->instance->inst.UpdateBounds();
    SceneMgr__AttachInstance(&self->instance->inst, 0, 0);
    self->owner = actor;
    self->flags = kAttacherInstance;
    self->life = life;
    return self->id;
}

// Attaches a model to a bone, at the fraction t of its length and turned by angles. A lit model takes the light mask of the actor.
U32 Attacher__AttachModelToBone(Model* model, CActor* actor, Bone* bone, float t, const Vec3f* angles, float life)
{
    Attacher* self = Attacher__Alloc();
    if (!self) return 0;
    if (!Attacher__PlaceOnBone(actor, bone, t, self) || !(self->instance = (PooledInstance*)InstancePool__Alloc(self))) {
        Attacher__Free(self);
        return 0;
    }
    self->instance->inst.model = model;
    self->instance->inst.radius = model->radius;
    self->instance->inst.mtx.SetTranslate(self->pos);
    if (self->instance->inst.model->flags & 0x100) self->instance->inst.lightMask = actor->ts->lightMask;
    else self->instance->inst.lightMask = 0x11;
    self->instance->inst.lights = new NewLightSet;
    self->instance->inst.UpdateBounds();
    SceneMgr__AttachInstance(&self->instance->inst, 0, 0);
    self->owner = actor;
    self->flags = kAttacherInstance;
    self->life = life;
    self->angles = *angles;
    return self->id;
}

// Attaches a particle effect where the segment start, start + dir hits the actor.
U32 Attacher__AttachEmitterAtHit(const char* effect, CProtagonist* actor, const Vec3f* start, const Vec3f* dir, float life)
{
    Attacher* self = Attacher__Alloc();
    if (!self) return 0;
    if (Attacher__PlaceAtHit(actor, start, dir, self)) {
        self->emitter = CreateEmitter(effect, &self->pos, &actor->vel, 0, 0, 0, 0, 0, -1);
        if (self->emitter) {
            self->owner = actor;
            self->flags = kAttacherEmitter;
            self->life = life;
            return self->id;
        }
    }
    Attacher__Free(self);
    return 0;
}

// Attaches a particle effect to a bone, at the fraction t of the way from its start to its end.
U32 Attacher__AttachEmitterToBone(const char* effect, CActor* actor, Bone* bone, float life, float t)
{
    Attacher* self = Attacher__Alloc();
    if (self) {
        Vec3f start = GetBoneStart(actor, bone->b.id);
        Vec3f end = GetBoneEnd(actor, bone->b.id);
        self->pos = start + (end - start) * t;
        self->bone = bone;
        Mtx44 inverse;
        inverse.Mul(bone->world, actor->ts->mtx);
        inverse.Invert();
        self->local = inverse.Transform(self->pos);
        self->emitter = CreateEmitter(effect, &self->pos, &actor->vel, 0, 0, 0, 0, 0, -1);
        if (self->emitter) {
            self->owner = actor;
            self->flags = kAttacherEmitter;
            self->life = life;
            return self->id;
        }
        Attacher__Free(self);
    }
    return 0;
}

// Attaches another actor to a bone, at the fraction t of the way from its start to its end.
// notify: update the attached actor each time it is moved.
U32 Attacher__AttachActorToBone(CActor* attached, CActor* actor, Bone* bone, int notify, float life, float t)
{
    Attacher* self;
    if (!attached || !(self = Attacher__Alloc())) return 0;
    Vec3f start = GetBoneStart(actor, bone->b.id);
    Vec3f end = GetBoneEnd(actor, bone->b.id);
    self->pos = start + (end - start) * t;
    self->bone = bone;
    Mtx44 inverse;
    inverse.Mul(bone->world, actor->ts->mtx);
    inverse.Invert();
    self->local = inverse.Transform(self->pos);
    self->actor = attached;
    attached->pos = self->pos;
    UpdateBounds(self->actor->ts, 0.0f);
    self->flags = kAttacherActor;
    if (notify) self->flags = kAttacherActor | kAttacherNotify;
    self->owner = actor;
    self->life = life;
    return self->id;
}

// Places an attacher where the segment start, start + dir hits the volumes of the actor, on the bone of the volume.
// Returns 0 if it hits none.
int Attacher__PlaceAtHit(CProtagonist* actor, const Vec3f* start, const Vec3f* dir, Attacher* self)
{
    CollisionVolumeSet* volumes = actor->volumes;
    if (!volumes) return 0;
    if (!actor->useVolumes) CProtagonist__UpdateVolumes(actor);
    LocalRayObbPair hit;
    lbl_803D61E8.rayStart = *start;
    lbl_803D61E8.rayDir = *dir;
    LocalRay ray;
    ray.SetFlags(kRayHitBoth, raySideMask);
    ray.SetFlags(kRaySegment, kRayRangeMask);
    ray.t0 = 0.0f;
    ray.Set(*start, *dir);
    ray.SetFlags(kRayAll, rayModeMask);
    ray.SetFlags(kRayFromT0, kRayRangeMask);
    ray.SetFlags(kRayNearest, rayModeMask);
    ray.t1 = 1.0f;
    int i = CollisionVolumeSet__CastRay(volumes, &ray, &hit);
    if (i < 0) return 0;
    self->pos = hit.Get()->pos;
    self->bone = (Bone*)CProtagonist__GetVolumeBone(actor, i);
    Mtx44 inverse;
    inverse.Mul(self->bone->world, actor->ts->mtx);
    if (!inverse.Invert()) {}       // the original tests the result without using it
    self->local = inverse.Transform(self->pos);
    return 1;
}

// Places an attacher on a bone, at the fraction t of its length.
int Attacher__PlaceOnBone(CActor* actor, Bone* bone, float t, Attacher* self)
{
    self->bone = bone;
    BoneDef* def = bone->def;
    Vec3f along = def->end - def->start;
    self->local = def->start + along * t;
    Mtx44 world;
    world.Mul(bone->world, actor->ts->mtx);
    self->pos = world.Transform(self->local);
    return 1;
}

// Frees the attacher with an id and what it holds.
void Attacher__FreeById(U32 id)
{
    Attacher* self = &lbl_803D61E8.records[id >> 16];
    if (self->id == id) Attacher__Free(self);
}

// Frees an attacher and what it holds; an attached actor stays.
void Attacher__Free(Attacher* self)
{
    switch (self->flags & kAttacherKindMask) {
    case kAttacherInstance:
        SceneMgr__DetachInstance(&self->instance->inst, 0);
        if (self->instance->inst.lights) LightSet__Destroy(self->instance->inst.lights, 3);
        InstancePool__Free(self->instance);
        self->instance = 0;
        break;
    case kAttacherEmitter:
        ParticleEmitter__Kill((void*)self->emitter);
        self->emitter = 0;
        break;
    case kAttacherWind:
        WindMgr__FreeByHandle(self->wind);
        self->wind = 0;
        break;
    }
    self->id = 0;
    self->flags = 0;
    SList__Remove(&lbl_803D61E8.used, self);
    SList__PushFront(&lbl_803D61E8.free, self);
}

// Enables or disables an attacher: shows or hides the model, starts or stops the emitter or the wind.
void Attacher__SetEnabled(U32 id, int enable)
{
    Attacher* self = &lbl_803D61E8.records[id >> 16];
    if (self->id != id) return;
    if (enable == !(self->flags & kAttacherDisabled)) return;
    if (enable) self->flags &= ~kAttacherDisabled;
    else self->flags |= kAttacherDisabled;
    switch (self->flags & kAttacherKindMask) {
    case kAttacherInstance:
        if (enable) Instance__Show_80275DD0(&self->instance->inst);
        else Instance__Hide_80275DE0(&self->instance->inst);
        break;
    case kAttacherEmitter:
        if (enable) {
            Mtx44 world;
            world.Mul(self->bone->world, self->owner->ts->mtx);
            self->pos = world.Transform(self->local);
            Emitter__Activate((void*)self->emitter);
        } else {
            Emitter__Deactivate((void*)self->emitter);
        }
        break;
    case kAttacherWind:
        WindMgr__SetEnabledByHandle(self->wind, enable);
        break;
    }
}

// The id of the emitter (or the object) that an attacher holds, 0 if the attacher is gone.
U32 Attacher__GetEmitter(U32 id)
{
    Attacher* self = &lbl_803D61E8.records[id >> 16];
    if (self->id != id) return 0;
    return self->emitter;
}

// Lets an attached actor take its rotation from the angles of the bone.
void Attacher__UseEulerRotation(U32 id)
{
    Attacher* self = &lbl_803D61E8.records[id >> 16];
    if (self->id != id) return;
    U16 flags = self->flags;
    if ((flags & kAttacherKindMask) != kAttacherActor) return;
    self->flags = flags | kAttacherEuler;
}

}
