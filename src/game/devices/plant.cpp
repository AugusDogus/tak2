// CPlant, a plant whose leaves are bone chains that swing in the wind and when something passes, and PlantParams, the settings
// that all plants with the same model share.
#define OWNS_8009C584
#include "game/functions.h"
#include "game/camera.h"
#include "game/chain.h"
#include "game/devices.h"
#include "game/engine.h"
#include "game/files.h"
#include "game/lodbounds.h"
#include "game/offset.h"
#include "game/query.h"
#include "game/script.h"
#include "game/sound.h"
#include "game/variables.h"
#include "game/world.h"

extern "C" {
extern char gAttrReader[];              // the settings of the level file
extern S32 lbl_80404F74;                // 0 hides all plants
extern S32 lbl_80405074;                // frame of the last Plant__RefreshParameters
extern F32 lbl_8040506C;                // seconds until a plant may drop feathers again
extern S32 lbl_80405F88;                // random seed
extern S32 lbl_803D6A94[];              // number of the frame
extern const S32 lbl_8040706C;          // CProtagonist::pushHint: 1
extern const S32 lbl_8040705C;          // kChainGravity
extern const S32 lbl_80407060;          // kChainWind
extern const S32 lbl_80407064;          // kChainBox

int BindBool(CConsole* console, const char* section, const char* name, S32* value, int, int, int) asm("VarBool__Create");
int BindString(CConsole* console, const char* section, const char* name, char* value, int size, int, int, int) asm("VarString__Create");
int BindVector(CConsole* console, const char* section, const char* name, Vec3f* value, int, int, int, int) asm("VarVector__Create");
int SetVoicePosition(SfxPlayer* player, VoiceHandle* voice, const Vec3f* pos) asm("Sfx3DPlayer__SetVoicePosition");
int AdvanceMixer(AnimMixer* mixer, S16 ticks, int) asm("AnimMixer__Update");

void CPlant__ApplyParams(CPlant* self);
void AABB__IncludeTransformedPoint(const Mtx33* m, Vec3f* lo, Vec3f* hi, float x, float y, float z);
void CPlant__DropFeathers(CPlant* self, int count);
PlantUser* PlantUser__ctor(PlantUser* user);
PlantParams* Plant__ConstructEntry(PlantParams* params);
void PlantParams__dtor(PlantParams* params, int flags);
PlantParams* Plant__AcquireReference(CPlant* plant, const char* modelName, const char* directory);
void Plant__ReleaseReference(CPlant* plant);
void Plant__GetParameterName(const char* modelName, char* out);
void Plant__LoadParameters(PlantParams* params, char* name, const char* directory);
void Plant__ApplyParameters(PlantParams* params);
int PlantParams__HasUser(PlantParams* params, CPlant* plant);
void PlantParams__AddUser(PlantParams* params, CPlant* plant);
void PlantParams__RemoveUser(PlantParams* params, CPlant* plant);
}

#define RANDOM(lo, hi) RandRange(&lbl_80405F88, (lo), (hi))

// The number of plants that use the settings.
static inline S32& UserCount(PlantParams* params) { return OFF(S32, params, 0x18); }

// The chain after c in the set of a plant.
static inline ModelBoneChain* NextChain(ModelBoneChain* c)
{
    if (c->child) return (ModelBoneChain*)(BoneChain*)c->child;
    return c->next;
}

// Velocity of a node, from its last step if there was one.
static inline Vec3f NodeVel(const DynamicBoneChain* chain, int i)
{
    if (IsZero(chain->dt, 1.0f)) return chain->nodes[i].vel;
    float inv = 1.0f / chain->dt;
    return (chain->links[i].pos - chain->nodes[i].pos).Ref() * inv;
}

static inline void SetSpring(DynamicBoneChain* chain, int i, float naturalFrequency, float dampingFactor)
{
    if (i >= 0 && i < chain->count) {
        chain->nodes[i].naturalFrequency = naturalFrequency;
        chain->nodes[i].dampingFactor = dampingFactor;
    }
}

// a * b for affine matrices, without the copy of Mtx44::Mul.
static inline Mtx44 MulAffine(const Mtx44& a, const Mtx44& b)
{
    Mtx44 r;
    r.m[0][0] = a.m[0][0] * b.m[0][0] + a.m[0][1] * b.m[1][0] + a.m[0][2] * b.m[2][0];
    r.m[0][1] = a.m[0][0] * b.m[0][1] + a.m[0][1] * b.m[1][1] + a.m[0][2] * b.m[2][1];
    r.m[0][2] = a.m[0][0] * b.m[0][2] + a.m[0][1] * b.m[1][2] + a.m[0][2] * b.m[2][2];
    r.m[0][3] = 0.0f;
    r.m[1][0] = a.m[1][0] * b.m[0][0] + a.m[1][1] * b.m[1][0] + a.m[1][2] * b.m[2][0];
    r.m[1][1] = a.m[1][0] * b.m[0][1] + a.m[1][1] * b.m[1][1] + a.m[1][2] * b.m[2][1];
    r.m[1][2] = a.m[1][0] * b.m[0][2] + a.m[1][1] * b.m[1][2] + a.m[1][2] * b.m[2][2];
    r.m[1][3] = 0.0f;
    r.m[2][0] = a.m[2][0] * b.m[0][0] + a.m[2][1] * b.m[1][0] + a.m[2][2] * b.m[2][0];
    r.m[2][1] = a.m[2][0] * b.m[0][1] + a.m[2][1] * b.m[1][1] + a.m[2][2] * b.m[2][1];
    r.m[2][2] = a.m[2][0] * b.m[0][2] + a.m[2][1] * b.m[1][2] + a.m[2][2] * b.m[2][2];
    r.m[2][3] = 0.0f;
    r.m[3][0] = a.m[3][0] * b.m[0][0] + a.m[3][1] * b.m[1][0] + a.m[3][2] * b.m[2][0] + b.m[3][0];
    r.m[3][1] = a.m[3][0] * b.m[0][1] + a.m[3][1] * b.m[1][1] + a.m[3][2] * b.m[2][1] + b.m[3][1];
    r.m[3][2] = a.m[3][0] * b.m[0][2] + a.m[3][1] * b.m[1][2] + a.m[3][2] * b.m[2][2] + b.m[3][2];
    r.m[3][3] = 1.0f;
    return r;
}

// Rotation about z, then x, then y. Mtx44::SetEulerZXY calls Mul where the game has it inline.
static inline void SetEuler(Mtx44& m, const Vec3f& angles)
{
    Mtx44 rotX;
    Mtx44& x = rotX;
    Mtx44 y, z, xy;
    x.SetRotX(angles.x);
    y.SetRotY(angles.y);
    z.SetRotZ(angles.z);
    xy.Mul(x, y);
    m.Mul(z, xy);
}

static inline void SetCollisionLayers(CPlant* plant, Flags layers)
{
    plant->collisionLayers = layers.Only(kLayer1FBFFFFF.Plus(kLayer00400000));
}

static inline void SetRadius(ObbShape& shape) { shape.radius = shape.box.hi.Length(); }
static inline void SetFrame(ObbShape& shape, Mtx33* rot, Vec3f* pos)
{
    shape.rot = rot;
    shape.pos = pos;
}

CPlant::CPlant() : CSimple(kClass_Plant[0])
{
    params = 0;
    pushHint = lbl_8040706C;
}

CPlant::~CPlant()
{
    if (params) Plant__ReleaseReference(this);
}

// Setup from the level file. The collision box is the one of the bone "Trunk", or a small default one without collision.
int CPlant::Simple_v45()
{
    inflateTimeLeft = 0.0f;
    plantScale = 1.0f;
    sourceInstance = (Instance*)LoadContext__FindInstanceByName((char*)&gDataPath, PropertyStream__ReadInstanceName(gAttrReader), 0, 0);
    if (!CSimple::Simple_v45()) return 0;
    category |= kLayer00000004;
    CSimple__SetSurfaceTypeByName(this, "wood", 0);
    GP(Bone) bone;
    if (Skeleton__FindBoneByName(ts->skeleton, &bone, "Trunk")) {
        F32 scaleX, scaleY, scaleZ;
        F32 shearXY, shearXZ, shearYZ;
        Mtx44 world(MulAffine(bone->def->bind, ts->mtx));
        Matrix__Decompose(&world, &trunkRotation, &obbCenter, &scaleX, &scaleY, &scaleZ, &shearXY, &shearXZ, &shearYZ);
        Mtx33 stretch;
        stretch.Set(scaleX, 0.0f, 0.0f, scaleY * shearXY, scaleY, 0.0f, scaleZ * shearXZ, scaleZ * shearYZ, scaleZ);
        Vec3f lo = bone->def->box.lo;
        Vec3f hi = bone->def->box.hi;
        Vec3f min(lo * stretch);
        Vec3f max(min);
        AABB__IncludeTransformedPoint(&stretch, &min, &max, hi.x, lo.y, lo.z);
        AABB__IncludeTransformedPoint(&stretch, &min, &max, lo.x, hi.y, lo.z);
        AABB__IncludeTransformedPoint(&stretch, &min, &max, hi.x, hi.y, lo.z);
        AABB__IncludeTransformedPoint(&stretch, &min, &max, lo.x, lo.y, hi.z);
        AABB__IncludeTransformedPoint(&stretch, &min, &max, hi.x, lo.y, hi.z);
        AABB__IncludeTransformedPoint(&stretch, &min, &max, lo.x, hi.y, hi.z);
        AABB__IncludeTransformedPoint(&stretch, &min, &max, hi.x, hi.y, hi.z);
        Vec3f center = (min + max) * 0.5f;
        Aabb& bounds = box.box;
        bounds.hi = max - center;
        bounds.lo = -bounds.hi;
        bounds.Grow(0.0f);
        obbCenter += center * trunkRotation;
        SetCollisionLayers(this, kLayer10000000);
        CSimple__UpdateCollisionMask(this);
        trunk = bone;
        showTrunkBox = 1;
    } else {
        trunk = 0;
        SetCollisionLayers(this, kLayer00400000);
        CSimple__UpdateCollisionMask(this);
        obbCenter = pos;
        trunkRotation.SetIdentity();
        box.box.hi.Set(0.2f, 1.0f, 0.2f);
        box.box.lo = -box.box.hi;
        showTrunkBox = 0;
        CProtagonist__DisableCollision(this);
    }
    SetRadius(box);
    SetFrame(box, &trunkRotation, &obbCenter);
    if (chains) {
        ModelBoneChain* chain = chains->first;
        if (!trunk) trunk = chain->links[0].bone;
        for (; chain; chain = NextChain(chain)) {
            Mtx44 frame;
            SetEuler(frame, params->boxRotation.last);
            frame.SetPos(params->boxLocation.last);
            DynamicBoneChain__SetRootTransform(chain, (int)PORT_ADDR(trunk), &frame);
            chain->gravity.Set(0.0f, -9.81f, 0.0f);
            chain->SetMass(0, 1.0f);
            chain->SetControlMask(0, lbl_80407054);
        }
    }
    hidden = 0;
    outOfSight = 0;
    toucher = 0;
    soundDelay = 0.0f;
    feathersDone = 0;
    settling = 1;
    return 1;
}

extern "C" {
// Gives the settings to every chain of the plant. The values of a link go linearly from the base to the tip.
void CPlant__ApplyParams(CPlant* self)
{
    if (!self->chains) return;
    for (ModelBoneChain* chain = self->chains->first; chain; chain = NextChain(chain)) {
        chain->iterationRate = self->params->iterationRate.last;
        chain->globalDamping = self->params->globalDamping.last;
        chain->unk_74 = self->params->boxDisplay.last;
        Mtx44 frame;
        SetEuler(frame, self->params->boxRotation.last);
        frame.SetPos(self->params->boxLocation.last);
        DynamicBoneChain__SetRootTransform(chain, (int)PORT_ADDR(self->trunk), &frame);
        chain->boxSize = self->params->boxExtent.last;
        float step = 1.0f / (float)(chain->count - 1);
        float massStep = step * (self->params->tipMass.last - self->params->baseMass.last);
        float frequencyStep = step * (self->params->tipNatFreq.last - self->params->baseNatFreq.last);
        float dampingStep = step * (self->params->tipDampFact.last - self->params->baseDampFact.last);
        float dragStep = step * (self->params->tipDragCoeff.last - self->params->baseDragCoeff.last);
        for (int i = 1; i < chain->Count(); i++) {
            chain->SetMass(i, massStep * (float)(i - 1) + self->params->baseMass.last);
            SetSpring(chain, i, frequencyStep * (float)(i - 1) + self->params->baseNatFreq.last,
                      dampingStep * (float)(i - 1) + self->params->baseDampFact.last);
            chain->SetDragCoefficient(i, dragStep * (float)(i - 1) + self->params->baseDragCoeff.last);
            // Two variables, because the code needs the copy.
            U32 motion = self->params->freeSwinging.last ? lbl_80407060 | lbl_8040705C : lbl_80407060 | lbl_80407058;
            U32 mask = motion;
            if (self->params->boxActive.last) mask |= lbl_80407064;
            chain->SetControlMask(i, mask);
        }
    }
    float scale = self->params->constraintScale.last;
    if (self->inflateTimeLeft > 0.0f) scale *= 1.0f - self->inflateTimeLeft / self->params->obbInflateTime.last;
    BoneChainSet__SetExternalForceScale(self->chains, scale);
}

// Grows the box from lo to hi by the point (x, y, z) * m.
void AABB__IncludeTransformedPoint(const Mtx33* m, Vec3f* lo, Vec3f* hi, float x, float y, float z)
{
    Vec3f point(x, y, z);
    Vec3f& p = point;
    point = point * *m;
    if (p.x < lo->x) lo->x = p.x;
    if (p.x > hi->x) hi->x = p.x;
    if (p.y < lo->y) lo->y = p.y;
    if (p.y > hi->y) hi->y = p.y;
    if (p.z < lo->z) lo->z = p.z;
    if (p.z > hi->z) hi->z = p.z;
}
}

// Gives the plant its settings, which go by the name of its model.
void CPlant::Actor_v18()
{
    if (!params) {
        if (ts->flags & kInstanceLods) {
            if (ts->lods->models[0]->name && ts->lods->models[0]->name[0])
                params = Plant__AcquireReference(this, ts->lods->models[0]->name, 0);
        } else {
            if (ts->model->name && ts->model->name[0]) params = Plant__AcquireReference(this, ts->model->name, 0);
        }
        if (!params) return;
    }
    CPlant__ApplyParams(this);
}

int CPlant::Simple_v55()
{
    int bits = collisionParticipating;
    if (bits == -1) {
        if (envActive == 0) return 0;
        return 1;
    }
    return bits;
}

// Material of the ground that the ray hit, 0xFFFF if it is none.
static inline U16 GroundMaterial(const RayShape* ray, PooledListChunk* result)
{
    if (ray->KeepsHit()) {
        const CollisionPair* pair = ray->hit;
        switch (pair->kind) {
        case kPairRayMesh:
            return ((const RayMeshPair*)pair)->Best()->triangle->material;
        case kPairRayObb:
            if (IsType(RayHit::FindContact(result, *ray)->b, kClass_40000000))
                return ((StaticBox*)(ObbShape*)((const RayObbPair*)pair)->box)->material;
            break;
        }
    }
    return 0xffff;
}

// The shapes near a plant, which its chains collide with.
struct NearbyShapes : Colliders {
    GP(CollisionShape) shapes[50];

    NearbyShapes()
    {
        count = 0;
        capacity = 50;
        items = shapes;
    }
    void Collect(PooledListChunk* result)
    {
        if (!result) return;
        for (Contact* c = result->items; c; c = c->next)
            for (Touch* t = c->touches; t; t = t->next) {
                if (count >= capacity) return;
                items[count++] = t->b;
            }
    }
};

// The first update sets the light from the ground below. Later ones move the leaves of a visible plant: they collide with
// what is near, and an avatar or another protagonist that passes makes a sound and may shake out some feathers.
void CPlant::Actor_v12()
{
    toucher = 0;
    if (settling) {
        int lit = 0;
        if ((ts->GetModel(0.0f)->flags & 0x100) && !(ts->flags & 0x80)) lit = 1;
        if (lit) {
            light.baseAmbient = SceneLights__GetAmbientColor();
            CActor__SetLightSource(this, 1);
            CQueryXZ query;
            query.includeMask = kLayerC0000000;
            const RayShape* ray = &query.ray;
            query.Above(pos, 1.0f);
            PooledListChunk* result = CastQuery(&query);
            if (result) CActor__SetFloorLightColor(this, GroundMaterial(ray, result));
            else CActor__SetFloorLightColor(this, 0xffff);
            CActor__SetLightSource(this, 2);
        }
        ts->fadeDistance = gWorldObj3818->FARCAMERA - 5.0f;
        if (!(ts->flags & 0x7008)) ts->flags |= 0x1400;
        if (chains) {
            BoneChainSet__SetTimeScale(chains, gTime.dt);
            if (WindMgr__CollectActive(0, 0x10)) WindMgr__TransformForces(0, 0);
        }
        if (ts->mixer) AdvanceMixer(ts->mixer, (S16)(gTime.dt * 300.0f), 1);
        ts->UpdateBounds();
        settling = 0;
        return;
    }
    if (!lbl_80404F74 || hidden || gWorldObj3818->ComputeLevel(pos) > 3) {
        Actor_v11(1);
        outOfSight = 1;
        return;
    }
    if (Abs(plantScale - 1.0f) >= 0.0000001f) {
        outOfSight = 1;
    } else {
        if (outOfSight) {
            outOfSight = 0;
            inflateTimeLeft = params->obbInflateTime.last;
        }
        if (inflateTimeLeft > 0.0f) {
            inflateTimeLeft -= gTime.dt;
            if (chains) {
                float constraintScale = params->constraintScale.last;
                if (inflateTimeLeft > 0.0f) constraintScale *= 1.0f - inflateTimeLeft / params->obbInflateTime.last;
                BoneChainSet__SetExternalForceScale(chains, constraintScale);
            }
        }
    }
    if (ts->mixer && chains && ts->info->drawnFrame == lbl_803D6A94[0] && gWorldObj3818->ComputeLevel(pos) <= 0 && !outOfSight) {
        Vec3f lo, hi;
        BoneChainSet__GetBounds(chains, &lo, &hi, 0);
        CQueryAabb query;
        query.box.Set(lo, hi);
        gCollision->pool.Rewind();
        query.excludeMask = kLayer80000000.Plus(kLayer00000020).Plus(kLayer00000004).Plus(kLayer00800000);
        query.Ignore(this);
        PooledListChunk* result = gCollision->Find(&query);
        NearbyShapes nearby;
        nearby.Collect(result);
        BoneChainSet__SetUpdateMode(chains, &nearby);
        if (result) {
            for (Contact* c = result->items; c; c = c->next) {
                if (!toucher) {
                    if (IsType(c->b, kClass_Protagonist)) toucher = (CActor*)(CStageEntity*)c->b;
                } else if (IsType(c->b, kClass_Avatar)) {
                    toucher = (CActor*)(CStageEntity*)c->b;
                    break;
                }
            }
        }
        Clock& clock = gTime;
        BoneChainSet__SetTimeScale(chains, clock.dt);
        if (WindMgr__CollectActive(0, 0x10)) WindMgr__TransformForces(0, 0);
        Approach(soundDelay, 0.0f, clock.dt);
        if (feathersDone && !toucher) feathersDone = 0;
        if (toucher) {
            ModelBoneChain* chain = chains->first;
            Vec3f tipVel = NodeVel(chain, chain->count - 1);
            if (soundDelay == 0.0f && LenSq(tipVel) > 0.2f * 0.2f) {
                float volume = tipVel.Length() * 0.25f;
                if (volume > 1.0f) volume = 1.0f;
                SfxPlayer* player = gWorld->environmentSounds;
                if (player) {
                    VoiceHandle* voice = player->CreateVoiceForSound(params->touchedSound);
                    if (voice) {
                        SetVoicePosition(player, voice, &pos);
                        SfxPlayer__SetVoiceVolume(player, voice, volume);
                        SfxPlayer__StartVoice(player, voice);
                        VoiceHandle__Destroy(voice, 3);
                    }
                }
                soundDelay = 0.4f;
            }
            if (IsType(toucher, kClass_Avatar) && lbl_8040506C == 0.0f && LenSq(tipVel) > 1.5f * 1.5f && !feathersDone) {
                feathersDone = 1;
                if (Rand__FloatMax(&lbl_80405F88, 100.0f) < 15.0f) {
                    CPlant__DropFeathers(this, Rand__RangeInt(&lbl_80405F88, 3, 6));
                    lbl_8040506C = RANDOM(0.75f, 1.0f) * 30.0f;
                }
            }
        }
        AdvanceMixer(ts->mixer, (S16)(gTime.dt * 300.0f), 1);
    }
    Actor_v11(0);
}

// Scales the model by plantScale.
void CPlant::Actor_v21()
{
    Mtx44& m = ts->mtx;
    m.m[0][0] *= plantScale;
    m.m[0][1] *= plantScale;
    m.m[0][2] *= plantScale;
    m.m[1][0] *= plantScale;
    m.m[1][1] *= plantScale;
    m.m[1][2] *= plantScale;
    m.m[2][0] *= plantScale;
    m.m[2][1] *= plantScale;
    m.m[2][2] *= plantScale;
}

// A coordinate moved by 0.5 to 1.5 to the side given by sign.
static inline float Scatter(float v, float sign) { return v + RANDOM(0.5f, 1.5f) * sign; }

// NormFast with one more inline call, which the code needs here.
static inline float Sum(const Vec3f& v) { return v.Sum(); }
static inline float Length(const Vec3f& v) { return sqrtf(Sum((v * v).Ref())); }
static inline void ScaleToUnit(Vec3f& v)
{
    float length = Length(v);
    v *= 1.0f / length;
}

extern "C" {
// Drops feathers. With a bone chain they start at its end and fly away from the plant, turned by 2 to 4 radians; without one
// they start beside the plant. The sign is not set back between x and z, so a feather that is moved to -x is also moved to -z.
void CPlant__DropFeathers(CPlant* self, int count)
{
    Sfx__Play2DDefault("plant_feathers", 0);
    for (int i = 0; i < count; i++) {
        Vec3f vel;
        Vec3f at;
        float sign = 1.0f;
        Mtx33 turn;
        turn.SetIdentity();
        if (self->chains) {
            ModelBoneChain* chain = self->chains->first;
            vel = NodeVel(chain, chain->count - 1);
            at = chain->Pos(chain->count - 1);
            vel = at - self->pos;
            ScaleToUnit(vel);
            // Yaw(vel), written out: the inline function gives other code here.
            const Vec3f& dir = vel;
            float x = dir.x, z = dir.z;
            float yaw;
            if (z == 0.0f) {
                if (x == 0.0f) yaw = 0.0f;
                else if (x > 0.0f) yaw = lbl_80406F68 * 0.5f;
                else yaw = -lbl_80406F68 * 0.5f;
            } else {
                yaw = atan2f(x, z);
            }
            yaw += RANDOM(2.0f, 4.0f);
            turn.SetRotY(yaw);
            vel = vel * turn;
            vel *= RANDOM(2.0f, 3.0f);
        } else {
            vel.Set(RANDOM(-4.0f, 4.0f), RANDOM(1.0f, 5.0f), RANDOM(-4.0f, 4.0f));
            if (RANDOM(0.0f, 1.0f) < 0.5f) sign = -1.0f;
            at.x = Scatter(X(self->pos), sign);
            if (RANDOM(0.0f, 1.0f) < 0.5f) sign = -1.0f;
            at.z = Scatter(Z(self->pos), sign);
            at.y = Y(self->pos) - 1.0f;
        }
        Pickup__SpawnFeather(&at, &vel, self->visibilitySet, -1, 10.0f);
    }
}
}

// Debug display: the box of the trunk, the box of the chains, and the chains. It changes every 1.5 seconds: the bones of all
// chains, the nodes of all chains, nothing, then the bones and the nodes of one chain after the other.
void CPlant::StageEntity_v03(Contact* contact)
{
    if (showTrunkBox) OrientedBox__DebugDraw(&box, 0);
    if (!chains) return;
    Vec3f lo, hi;
    BoneChainSet__GetBounds(chains, &lo, &hi, 0);
    DebugDraw__Box(&lo, &hi, 0, 0, 6);
    int count = 0;
    for (ModelBoneChain* chain = chains->first; chain; chain = NextChain(chain)) count++;
    if (count == 0) return;
    U32 phase = (gTime.prevMs / 1500) % (count * 2 + 3);
    if (phase == 0) {
        int i = 0;
        for (ModelBoneChain* chain = chains->first; chain; chain = NextChain(chain)) BoneChain__DebugDraw(chain, i++, 0);
    } else if (phase == 1) {
        int i = 0;
        for (ModelBoneChain* chain = chains->first; chain; chain = NextChain(chain)) DynamicBoneChain__DebugDraw(chain, i++, 0);
    } else if (phase != 2) {
        phase -= 3;
        if ((phase & 1) == 0) {
            phase >>= 1;
            int i = 0;
            for (ModelBoneChain* chain = chains->first; chain; chain = NextChain(chain)) {
                if (phase == i) {
                    BoneChain__DebugDraw(chain, i, 1);
                    return;
                }
                i++;
            }
        } else {
            phase >>= 1;
            int i = 0;
            for (ModelBoneChain* chain = chains->first; chain; chain = NextChain(chain)) {
                if (phase == i) {
                    DynamicBoneChain__DebugDraw(chain, i, 1);
                    return;
                }
                i++;
            }
        }
    }
}

const char* CPlant::GetTypeName() { return "Plant"; }

void CPlant::StageEntity_v05(char* text) {}

// The two copies of a vector are an array, whose empty constructor leaves this loop.
static inline void ConstructVectorPair(PlantVec&)
{
    int n = 1;
    do {
    } while (n-- != 0);
}

extern "C" {
PlantUser* PlantUser__ctor(PlantUser* user)
{
    user->plant = 0;
    user->unk_04 = 0;
    user->next = 0;
    return user;
}

PlantParams* Plant__ConstructEntry(PlantParams* params)
{
    ConstructVectorPair(params->boxLocation);
    ConstructVectorPair(params->boxRotation);
    ConstructVectorPair(params->boxExtent);
    params->unk_00 = 0;
    params->next = 0;
    params->users = 0;
    params->name[0] = 0;
    UserCount(params) = 0;
    return params;
}

// Destructor: takes the settings out of the list and deletes the user records.
void PlantParams__dtor(PlantParams* params, int flags)
{
    PlantParams* prev = OFF(GP(PlantParams), params, 0);
    if (prev) prev->next = params->next;
    PlantParams* next = params->next;
    if (next) OFF(GP(PlantParams), next, 0) = OFF(GP(PlantParams), params, 0);
    PlantUser* user = params->users;
    while (user) {
        PlantUser* old = user;
        PlantUser* after = user->next;
        delete old;
        user = after;
    }
    if (flags & 1) delete params;
}

// The settings for a plant with this model; loads them when it is the first one.
PlantParams* Plant__AcquireReference(CPlant* plant, const char* modelName, const char* directory)
{
    PlantParams* params;
    char name[16];

    for (params = lbl_80405070; params; params = params->next) {
        if (PlantParams__HasUser(params, plant)) return params;
    }
    Plant__GetParameterName(modelName, name);
    for (params = lbl_80405070; params; params = params->next) {
        if (strcmp(params->name, name) == 0) {
            PlantParams__AddUser(params, plant);
            return params;
        }
    }
    params = Plant__ConstructEntry((PlantParams*)operator new(sizeof(PlantParams)));
    params->unk_00 = 0;
    params->next = lbl_80405070;
    lbl_80405070 = params;
    Plant__LoadParameters(params, name, directory);
    PlantParams__AddUser(params, plant);
    return params;
}

// The plant no longer uses its settings; they are deleted with the last user.
void Plant__ReleaseReference(CPlant* plant)
{
    for (PlantParams* params = lbl_80405070; params; params = params->next) {
        if (PlantParams__HasUser(params, plant)) {
            PlantParams__RemoveUser(params, plant);
            if (UserCount(params) > 0) return;
            if (params == lbl_80405070) lbl_80405070 = params->next;
            if (params) PlantParams__dtor(params, 3);
            return;
        }
    }
}

// Applies changed settings, once per frame.
void Plant__RefreshParameters()
{
    int frame = gTime.frame;
    if (frame != lbl_80405074) {
        PlantParams* params = lbl_80405070;
        lbl_80405074 = frame;
        while (params) {
            Plant__ApplyParameters(params);
            params = params->next;
        }
    }
}

// Name of the settings for a model: up to 8 characters after the prefixes "env" and "abt", up to a space or a bracket.
void Plant__GetParameterName(const char* modelName, char* out)
{
    const char* s = modelName;
    for (;;) {
        if (*s == ' ' || *s == '_') {
            s++;
            continue;
        }
        if (!strncasecmp("env", s, 3) || !strncasecmp("abt", s, 3)) {
            s += 3;
            continue;
        }
        break;
    }
    int i;
    for (i = 0; i < 8; i++) {
        if (*s == 0 || *s == ' ' || *s == '(') break;
        out[i] = *s++;
    }
    out[i] = 0;
}

// Sets the defaults, then loads the values from the .var file with this name, in `directory` if one is given. The values are
// bound to a console section only while the file is read.
void Plant__LoadParameters(PlantParams* params, char* name, const char* directory)
{
    char path[128];
    strcpy(params->name, name);
    params->iterationRate.value = 300.0f;
    params->globalDamping.value = 1.0f;
    params->freeSwinging.value = 0;
    params->baseMass.value = 1.0f;
    params->tipMass.value = 1.0f;
    params->baseNatFreq.value = 10.0f;
    params->tipNatFreq.value = 10.0f;
    params->baseDampFact.value = 1.0f;
    params->tipDampFact.value = 1.0f;
    params->baseDragCoeff.value = 0.1f;
    params->tipDragCoeff.value = 0.1f;
    params->boxActive.value = 0;
    params->boxDisplay.value = 0;
    ZeroVec(params->boxLocation.value);
    ZeroVec(params->boxRotation.value);
    params->boxExtent.value.Set(0.5f, 0.5f, 0.5f);
    params->obbInflateTime.value = 0.5f;
    params->constraintScale.value = 1.0f;
    strncpy(params->touchedSound, "plants", 15);
    if (directory && directory[0]) {
        strcpy(path, directory);
        strcat(path, params->name);
    } else {
        strcpy(path, params->name);
    }
    char* section = params->name;
    CmdCon__RemoveContext(gConsole, section);
    CmdCon__SetContextScriptPath(gConsole, section, path);
    CConsole__BindFloat(1.0f, gConsole, section, "IterationRate", &params->iterationRate.value, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, section, "GlobalDamping", &params->globalDamping.value, 0, 0, -1, 0);
    BindBool(gConsole, section, "FreeSwinging", &params->freeSwinging.value, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, section, "BaseMass", &params->baseMass.value, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, section, "TipMass", &params->tipMass.value, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, section, "BaseNatFreq", &params->baseNatFreq.value, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, section, "TipNatFreq", &params->tipNatFreq.value, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, section, "BaseDampFact", &params->baseDampFact.value, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, section, "TipDampFact", &params->tipDampFact.value, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, section, "BaseDragCoeff", &params->baseDragCoeff.value, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, section, "TipDragCoeff", &params->tipDragCoeff.value, 0, 0, -1, 0);
    BindBool(gConsole, section, "BoxActive", &params->boxActive.value, 0, -1, 0);
    BindBool(gConsole, section, "BoxDisplay", &params->boxDisplay.value, 0, -1, 0);
    BindVector(gConsole, section, "BoxLocation", &params->boxLocation.value, 0, 0, -1, 0);
    BindVector(gConsole, section, "BoxRotation", &params->boxRotation.value, 0, 0, -1, 0);
    BindVector(gConsole, section, "BoxExtent", &params->boxExtent.value, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, section, "OBBInflateTime", &params->obbInflateTime.value, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, section, "ConstraintScale", &params->constraintScale.value, 0, 0, -1, 0);
    BindString(gConsole, section, "TouchedSound", params->touchedSound, 15, 0, -1, 0);
    CConsole__ExecVarFile(gConsole, section);
    CmdCon__RemoveContext(gConsole, section);
    params->iterationRate.last = params->iterationRate.value;
    params->globalDamping.last = params->globalDamping.value;
    params->freeSwinging.last = params->freeSwinging.value;
    params->baseMass.last = params->baseMass.value;
    params->tipMass.last = params->tipMass.value;
    params->baseNatFreq.last = params->baseNatFreq.value;
    params->tipNatFreq.last = params->tipNatFreq.value;
    params->baseDampFact.last = params->baseDampFact.value;
    params->tipDampFact.last = params->tipDampFact.value;
    params->baseDragCoeff.last = params->baseDragCoeff.value;
    params->tipDragCoeff.last = params->tipDragCoeff.value;
    params->boxActive.last = params->boxActive.value;
    params->boxDisplay.last = params->boxDisplay.value;
    params->boxLocation.last = params->boxLocation.value;
    params->boxRotation.last = params->boxRotation.value;
    params->boxExtent.last = params->boxExtent.value;
    params->obbInflateTime.last = params->obbInflateTime.value;
    params->constraintScale.last = params->constraintScale.value;
}
}

// Macros, because an inline function would keep `changed` in memory.
#define UPDATE(setting) \
    if (setting.last != setting.value) { \
        setting.last = setting.value; \
        changed = 1; \
    }
#define UPDATE_VECTOR(setting) \
    { \
        int same = 0; \
        Vec3f* last = &setting.last; \
        Vec3f* value = &setting.value; \
        same = (setting.last.x == setting.value.x) && (last->y == value->y) && (last->z == value->z); \
        if (same == 0) { \
            setting.last = setting.value; \
            changed = 1; \
        } \
    }

extern "C" {
// Finds out which settings changed since the last call and gives them to all plants that use them.
void Plant__ApplyParameters(PlantParams* params)
{
    int changed = 0;
    UPDATE(params->iterationRate)
    UPDATE(params->globalDamping)
    UPDATE(params->freeSwinging)
    UPDATE(params->baseMass)
    UPDATE(params->tipMass)
    UPDATE(params->baseNatFreq)
    UPDATE(params->tipNatFreq)
    UPDATE(params->baseDampFact)
    UPDATE(params->tipDampFact)
    UPDATE(params->baseDragCoeff)
    UPDATE(params->tipDragCoeff)
    UPDATE(params->boxActive)
    UPDATE(params->boxDisplay)
    UPDATE_VECTOR(params->boxLocation)
    UPDATE_VECTOR(params->boxRotation)
    UPDATE_VECTOR(params->boxExtent)
    UPDATE(params->obbInflateTime)
    UPDATE(params->constraintScale)
    if (changed) {
        for (PlantUser* user = params->users; user; user = user->next) CPlant__ApplyParams(user->plant);
    }
}

int PlantParams__HasUser(PlantParams* params, CPlant* plant)
{
    for (PlantUser* user = params->users; user; user = user->next)
        if (user->plant == plant) return 1;
    return 0;
}

void PlantParams__AddUser(PlantParams* params, CPlant* plant)
{
    PlantUser* user = PlantUser__ctor((PlantUser*)operator new(sizeof(PlantUser)));
    user->unk_04 = 0;
    user->next = params->users;
    params->users = user;
    user->plant = plant;
    UserCount(params) = UserCount(params) + 1;
}

void PlantParams__RemoveUser(PlantParams* params, CPlant* plant)
{
    for (PlantUser* user = params->users; user; user = user->next) {
        if (user->plant == plant) {
            if (user == params->users) params->users = user->next;
            PlantUser* prev = OFF(GP(PlantUser), user, 4);
            if (prev) prev->next = user->next;
            PlantUser* next = user->next;
            if (next) OFF(GP(PlantUser), next, 4) = OFF(GP(PlantUser), user, 4);
            delete user;
            UserCount(params) = UserCount(params) - 1;
            return;
        }
    }
}
}
