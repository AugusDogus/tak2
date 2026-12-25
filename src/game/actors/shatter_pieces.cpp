// CShatterPieces, a flying piece of something broken: its box and mass, how it falls, takes the light of the ground and fades.
#define OWNS_800A0A1C
#include "game/functions.h"
#include "game/collision.h"
#include "game/engine.h"
#include "game/model.h"
#include "game/pickups.h"
#include "game/query.h"
#include "game/rigid_body.h"
#include "game/script.h"

// Instance::flags, meaning unknown: such a piece does not take the light of the ground.
enum { kInstanceUnk80 = 0x80 };

extern "C" {
void CShatterPieces__InitBody(CShatterPieces* self);
void CShatterPieces__UpdateGroundLight(CShatterPieces* self);
}

inline CRigidBody::~CRigidBody() {}

CShatterPieces::~CShatterPieces()
{
    if (emitter) ParticleEmitter__Kill((void*)emitter);
}

int CShatterPieces::Actor_v07(ModelRef* model)
{
    int created = CProtagonist::Actor_v07(model);
    maxStep = 1.0f;
    light.baseAmbient = SceneLights__GetAmbientColor();
    CActor__SetLightSource(this, 1);       // light from the floor
    CShatterPieces__InitBody(this);
    CRigidBody__ActorFromState(this);          // pos and rot from the state of the body
    Actor_v17();
    Actor_v20();
    deleteWhenUnlisted = 1;
    age = 0.0f;
    unk_35C = 0;
    return created;
}

// Nobody passes a margin, but the code has room for one.
static inline void SetBox(ObbShape& shape, const Vec3f& lo, const Vec3f& hi, const Vec3f* margin = 0)
{
    shape.box.Set(lo, hi);
    shape.radius = shape.box.hi.Length();
    if (margin) {
        Vec3f m = *margin;
        shape.box.Set(lo - m, hi + m);
    }
}

static inline void SetMassFrame(CShatterPieces* self, const Vec3f& offset, const Mat33& axes)
{
    self->centerOffset = offset;
    self->axes = axes;
    self->Actor_v17();
}

static inline void SetBoxFrame(CShatterPieces* self, const Vec3f& offset, const Mat33& axes)
{
    self->boxOffset = offset;
    self->boxAxes = axes;
    self->Actor_v17();
}

static inline void SetMass(CShatterPieces* self, float mass)
{
    self->mass = mass;
    self->invMass = 1.0f / mass;
}

static inline void SetInertia(CShatterPieces* self, float k)
{
    self->inertia.SetDiag(k, k, k);
    float inv = 1.0f / k;
    self->invInertia.SetDiag(inv, inv, inv);
}

// Sets up the rigid body: the box is that of the model, with the centre of mass in its middle. Mass and inertia are the
// same for all pieces, and so is the surface, "throne". Also raises the gravity of all rigid bodies from 9.81 to 14.
void CShatterPieces__InitBody(CShatterPieces* self)
{
    Vec3f lo = self->ts->GetModel(0.0f)->box.lo;
    Vec3f hi = self->ts->GetModel(0.0f)->box.hi;
    Aabb box;
    Vec3f half = (hi - lo) * 0.5f;
    box.hi = half;
    box.lo = -half;
    SetBox(self->box, box.lo, box.hi);
    Mat33 identity;
    Vec3f center = (lo + hi) * 0.5f;
    identity.SetIdentity();
    SetMassFrame(self, center, identity);
    SetBoxFrame(self, center, identity);
    lbl_804055D0 = 14.0f;
    char surface[0x40] = "throne";
    self->surfaceType = SurfaceType__ResolveKineticName((char*)(CSurfaceTable*)gSurfaces, surface, -1, sizeof(surface));
    SetMass(self, 10.0f);
    SetInertia(self, 10000.0f);
    self->fading = 0;
    self->timeLeft = self->lifeTime;
}

void CShatterPieces::Actor_v21()
{
    const Vec3f& s = scale;
    if (s.x != 1.0f || s.y != 1.0f || s.z != 1.0f) ts->mtx.PostScale(scale);
}

// Material of what the ray hit, 0xFFFF for none. Only terrain and static boxes have one.
static inline U16 HitMaterial(const RayShape* ray, PooledListChunk* hits)
{
    if (ray->KeepsHit()) {
        const CollisionPair* pair = ray->hit;
        switch (pair->kind) {
        case kPairRayMesh:
            return ((const RayMeshPair*)pair)->Best()->triangle->material;
        case kPairRayObb:
            if (IsType(RayHit::FindContact(hits, *ray)->b, kClass_40000000))
                return ((StaticBox*)(ObbShape*)((const RayObbPair*)pair)->box)->material;
            break;
        }
    }
    return 0xffff;
}

// Gives the piece the light of the ground below it. The material of the ground is its colour, RGB 565.
void CShatterPieces__UpdateGroundLight(CShatterPieces* self)
{
    if (self->applyLighting == 1 && !(self->ts->flags & kInstanceUnk80) && self->light.source == 1) {
        gCollision->pool.Rewind();
        CQueryXZ query;
        query.includeMask = kLayerC0000000;
        const RayShape* ray = &query.ray;
        query.Above(self->pos, 0.1f);
        PooledListChunk* hits = gCollision->Find(&query);
        if (hits) CActor__SetFloorLightColor(self, HitMaterial(ray, hits));
        else CActor__SetFloorLightColor(self, 0xffff);
    }
}

void CShatterPieces::Actor_v15(F32 dt)
{
    age += gTime.dt;
    unk_35C = 0;
    Protagonist_v25(dt);
    Protagonist_v26(dt);
    CCollisionMgr* world = gCollision;
    world->pool.Rewind();
    if (collides) {
        PooledListChunk* hits = world->Find(this);
        if (hits) {
            for (Contact* c = Contact::First(hits); c; c = c->next) Protagonist_v31((CActor*)(CStageEntity*)c->b, c, 0);
        }
    }
    Protagonist_v27(dt);
}

static inline void AddLocalForce(CShatterPieces* self, const Vec3f& f) { self->force += ObbShape::Rows(f, self->axes); }

// Adds the weight to the forces of the step, in the frame of the principal axes.
void CShatterPieces::Protagonist_v25(F32 dt)
{
    CRigidBody::Protagonist_v25(dt);
    AddLocalForce(this, ObbShape::Rows(lbl_803D3C40 * (mass * lbl_804055D0), rot));
}

// Counts down the life, then fades the piece out and removes it.
void CShatterPieces::Actor_v16()
{
    CShatterPieces__UpdateGroundLight(this);
    if (!unk_35C && !(timeLeft < 0.0f)) timeLeft -= gTime.dt;
    if (fading) {
        if (!(timeLeft >= 0.0f)) {
            timeLeft = 0.0f;
            Actor_v11(1);
            CActor__MarkForDeath(this, 0.0f);
        } else {
            ts->alpha = timeLeft / fadeTime;
        }
    } else if (!(timeLeft >= 0.0f)) {
        fading = 1;
        timeLeft = fadeTime;
        if (emitter) {
            ParticleEmitter__Kill((void*)emitter);
            emitter = 0;
        }
    }
    CRigidBody::Actor_v16();
}

const char* CShatterPieces::GetTypeName() { return "ShatterPieces"; }
