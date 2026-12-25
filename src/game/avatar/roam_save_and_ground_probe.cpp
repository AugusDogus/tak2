// The roam mode of the avatar: debug lines, the saved game and the choice of the state by number, then the ground probe.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/collision.h"
#include "game/offset.h"
#include "math/geom.h"

// Corners of a box, joined by an edge.
struct BoxEdge {
    S32 a, b;
};

// The roam mode in the saved game.
struct RoamSave {
    S32 state;                          // AvatarRoamStateId
    Vec3f groundNormal;
    Vec3f groundPos;                    // 0x10
    Vec3f oldGroundPos;
    Vec3f localFacing;
    Vec3f localNormal;
    Vec3f localPos;                     // 0x40
    Vec3f localMove;
    Vec3f push;
    F32 heightAboveGround;              // 0x64
    F32 groundHeight;
    F32 oldHeightAboveGround;
    F32 localTurnRate;                  // 0x70
    F32 footLift;
    F32 footLiftChange;
    F32 stepTime;
    F32 smoothVerticalSpeed;            // 0x80
    F32 harmfulSurfaceTime;
    S32 surface;
    S32 oldSurface;
    S32 lastFootprintFoot;              // 0x90
    S32 harmfulSurface;
    U8 toesLeftBone;
    U8 toesRightBone;
    U32 rotationLocked : 1;             // 0x9A
    U32 translationLocked : 1;
    U32 onGround : 1;
    U32 wasOnGround : 1;
    U32 onGroundLastFrame : 1;
    U32 landed : 1;
    U32 leftGround : 1;
    U32 jumpStarted : 1;
    U32 trackFeet : 1;
    U32 footFire : 1;                   // the feet burn
    U32 thrown : 1;
    U32 thrownForward : 1;
    S32 unk_9C;                         // never written
};
SIZE_CHECK(RoamSave, 0xA0);

extern "C" {
extern BoxEdge boxEdges[12] asm("lbl_803A8104");
extern char groundProbeVtable[] asm("_vt.17AvatarGroundProbe");
extern char groundVolumeVtable[] asm("_vt.18AvatarGroundVolume");
}

// Cosine and sine of the steepest slope that counts as ground, 35 degrees.
#define COS_35 0.819152f
#define SIN_35 0.573576f

// Point i of the circle around the feet, x to the side. Nth counts from 1.
static inline float SampleX(const AvatarModeRoam* mode, unsigned i) { return mode->sampleDirections[i].y; }
static inline float SampleZ(const AvatarModeRoam* mode, unsigned i) { return mode->sampleDirections[i].x; }
static inline const Vec2f& NthSample(const AvatarModeRoam* mode, unsigned n)
{
    const Vec2f* p = mode->sampleDirections - 1;
    return p[n];
}
static inline unsigned NumSamples(const AvatarRoamTuning& tuning) { return tuning.NumSurfaceSamples; }

extern "C" {
// Debug drawing: the smallest box of the avatar as 12 lines, and the points where the ground is sampled as a prism.
void AvatarModeRoam__DrawDebug(AvatarModeRoam* self)
{
    Vec3f c[8];
    AvatarTuning* t = &self->avatar->tuning;
    { float x = -t->minExtents->halfWidth, y = t->minExtents->bottom, z = t->minExtents->back; c[0].Set(x, y, z); }
    { float x = t->minExtents->halfWidth, y = t->minExtents->bottom, z = t->minExtents->back; c[1].Set(x, y, z); }
    { float x = -t->minExtents->halfWidth, y = t->minExtents->bottom, z = t->minExtents->front; c[2].Set(x, y, z); }
    { float x = t->minExtents->halfWidth, y = t->minExtents->bottom, z = t->minExtents->front; c[3].Set(x, y, z); }
    { float x = -t->minExtents->halfWidth, y = t->minExtents->top, z = t->minExtents->back; c[4].Set(x, y, z); }
    { float x = t->minExtents->halfWidth, y = t->minExtents->top, z = t->minExtents->back; c[5].Set(x, y, z); }
    { float x = -t->minExtents->halfWidth, y = t->minExtents->top, z = t->minExtents->front; c[6].Set(x, y, z); }
    { float x = t->minExtents->halfWidth, y = t->minExtents->top, z = t->minExtents->front; c[7].Set(x, y, z); }
    int i;
    for (i = 0; i < 8; i++) c[i] = c[i] * self->avatar->rot + self->avatar->CActor::pos;
    for (unsigned e = 0; e < 12; e++) DebugDraw__Line_801BDA74(c[boxEdges[e].a], c[boxEdges[e].b], 5);

    Vec3f low[2];                       // the last point and this one
    Vec3f high[2];
    low[1].y = low[0].y = Y(self->groundPos);
    high[1].y = high[0].y = Y(self->groundPos) - self->footLift + self->groundHeight;
    high[0].x = low[0].x = X(self->avatar->CActor::pos) +
        self->tuning.form->SurfaceSampleRadius * NthSample(self, NumSamples(self->tuning)).y;
    high[0].z = low[0].z = Z(self->avatar->CActor::pos) +
        self->tuning.form->SurfaceSampleRadius * NthSample(self, NumSamples(self->tuning)).x;
    for (unsigned k = 0; k < NumSamples(self->tuning); k++) {
        high[1].x = low[1].x = X(self->avatar->CActor::pos) + self->tuning.form->SurfaceSampleRadius * SampleX(self, k);
        high[1].z = low[1].z = Z(self->avatar->CActor::pos) + self->tuning.form->SurfaceSampleRadius * SampleZ(self, k);
        DebugDraw__Line_801BDA74(low[0], low[1], 2);
        DebugDraw__Line_801BDA74(high[0], high[1], 2);
        DebugDraw__Line_801BDA74(low[1], high[1], 2);
        low[0] = low[1];
        high[0] = high[1];
    }
}

// Size of the part of the saved game that belongs to the mode itself.
int AvatarModeRoam__GetOwnSaveSize(AvatarModeRoam* self) { return sizeof(RoamSave); }
}

int AvatarModeRoam::GetSaveSize() { return AvatarModeRoam__GetOwnSaveSize(this) + AvatarModeRoam__GetStateSaveSize(this); }

// Writes the mode and its state to data, or reads them. Returns the size.
int AvatarModeRoam::Save(void* data, int save)
{
    RoamSave* s = (RoamSave*)data;
    if (save) {
        s->state = AvatarModeRoam__GetStateId(this);
        s->groundNormal = groundNormal;
        s->groundPos = groundPos;
        s->oldGroundPos = oldGroundPos;
        s->localFacing = localFacing;
        s->localNormal = localNormal;
        s->localPos = localPos;
        s->localMove = localMove;
        s->push = push;
        s->heightAboveGround = heightAboveGround;
        s->groundHeight = groundHeight;
        s->oldHeightAboveGround = oldHeightAboveGround;
        s->localTurnRate = localTurnRate;
        s->footLift = footLift;
        s->footLiftChange = footLiftChange;
        s->stepTime = stepTime;
        s->smoothVerticalSpeed = smoothVerticalSpeed;
        s->harmfulSurfaceTime = harmfulSurfaceTime;
        s->surface = surface;
        s->oldSurface = oldSurface;
        s->lastFootprintFoot = lastFootprintFoot;
        s->harmfulSurface = harmfulSurface;
        s->toesLeftBone = toesLeftBone;
        s->toesRightBone = toesRightBone;
        s->rotationLocked = rotationLocked;
        s->translationLocked = translationLocked;
        s->onGround = onGround;
        s->wasOnGround = wasOnGround;
        s->onGroundLastFrame = onGroundLastFrame;
        s->landed = landed;
        s->leftGround = leftGround;
        s->jumpStarted = jumpStarted;
        s->trackFeet = trackFeet;
        s->footFire = footFireEffects[0] ? 1 : 0;
        s->thrown = thrown;
        s->thrownForward = thrownForward;
    } else {
        groundNormal = s->groundNormal;
        groundPos = s->groundPos;
        oldGroundPos = s->oldGroundPos;
        localFacing = s->localFacing;
        localNormal = s->localNormal;
        localPos = s->localPos;
        localMove = s->localMove;
        push = s->push;
        heightAboveGround = s->heightAboveGround;
        groundHeight = s->groundHeight;
        oldHeightAboveGround = s->oldHeightAboveGround;
        localTurnRate = s->localTurnRate;
        footLift = s->footLift;
        footLiftChange = s->footLiftChange;
        stepTime = s->stepTime;
        smoothVerticalSpeed = s->smoothVerticalSpeed;
        harmfulSurfaceTime = s->harmfulSurfaceTime;
        surface = s->surface;
        oldSurface = s->oldSurface;
        lastFootprintFoot = s->lastFootprintFoot;
        harmfulSurface = s->harmfulSurface;
        toesLeftBone = s->toesLeftBone;
        toesRightBone = s->toesRightBone;
        rotationLocked = s->rotationLocked;
        translationLocked = s->translationLocked;
        onGround = s->onGround;
        wasOnGround = s->wasOnGround;
        onGroundLastFrame = s->onGroundLastFrame;
        landed = s->landed;
        leftGround = s->leftGround;
        jumpStarted = s->jumpStarted;
        trackFeet = s->trackFeet;
        thrown = s->thrown;
        thrownForward = s->thrownForward;
        if (s->footFire) AvatarModeRoam__StartFootFire(this);
        AvatarModeRoam__RestoreState(this, s->state);
    }
    AvatarModeRoam__SaveState(this, (char*)data + AvatarModeRoam__GetOwnSaveSize(this), save);
    return AvatarModeRoam::GetSaveSize();
}

extern "C" {
// Number of the state that runs, AvatarRoamStateId.
int AvatarModeRoam__GetStateId(AvatarModeRoam* self)
{
    if (self->state == &self->standard) return AVATAR_ROAM_STANDARD;
    if (self->state == &self->sheep) return AVATAR_ROAM_SHEEP;
    if (self->state == &self->carry) return AVATAR_ROAM_CARRY;
    if (self->state == &self->web) return AVATAR_ROAM_WEB;
    if (self->state == &self->trampoline) return AVATAR_ROAM_TRAMPOLINE;
    if (self->state == &self->goTo) return AVATAR_ROAM_GO_TO;
    if (self->state == &self->wallSplat) return AVATAR_ROAM_WALL_SPLAT;
    if (self->state == &self->squirrel) return AVATAR_ROAM_SQUIRREL;
    if (self->state == &self->chicken) return AVATAR_ROAM_CHICKEN;
    if (self->state == &self->bear) return AVATAR_ROAM_BEAR;
    if (self->state == &self->boar) return AVATAR_ROAM_BOAR;
    if (self->state == &self->frog) return AVATAR_ROAM_FROG;
    if (self->state == &self->transform) return AVATAR_ROAM_TRANSFORM;
    if (self->state == &self->flea) return AVATAR_ROAM_FLEA;
    if (self->state == &self->look) return AVATAR_ROAM_LOOK;
    if (self->state == &self->guardian) return AVATAR_ROAM_GUARDIAN;
    return AVATAR_ROAM_STANDARD;
}

static inline void EndState(AvatarModeRoam* self) { self->state->End(); }
// A macro, because the address of the new state is computed after End.
#define SWITCH_TO(self, member) \
    do { \
        EndState(self); \
        AvatarRoamState* newState = &(self)->member; \
        (self)->next = newState; \
        (self)->state = newState; \
    } while (0)

// Ends the state that runs and makes the state with that number the current one, without beginning it. The standard state
// and the wall splat are only requested. The telescope is not handled.
void AvatarModeRoam__RestoreState(AvatarModeRoam* self, int id)
{
    switch (id) {
    case AVATAR_ROAM_STANDARD:
        AvatarModeRoam__StartStandard(self);
        break;
    case AVATAR_ROAM_SHEEP:
        EndState(self);
        AvatarModeRoam__StartSheep(self);
        self->state = self->next;
        break;
    case AVATAR_ROAM_CARRY:
        EndState(self);
        AvatarModeRoam__StartCarry(self);
        self->state = self->next;
        break;
    case AVATAR_ROAM_WEB:
        SWITCH_TO(self, web);
        break;
    case AVATAR_ROAM_TRAMPOLINE:
        SWITCH_TO(self, trampoline);
        break;
    case AVATAR_ROAM_GO_TO:
        SWITCH_TO(self, goTo);
        break;
    case AVATAR_ROAM_WALL_SPLAT:
        AvatarModeRoam__StartWallSplat(self);
        break;
    case AVATAR_ROAM_SQUIRREL:
        SWITCH_TO(self, squirrel);
        break;
    case AVATAR_ROAM_CHICKEN:
        SWITCH_TO(self, chicken);
        break;
    case AVATAR_ROAM_BEAR:
        SWITCH_TO(self, bear);
        break;
    case AVATAR_ROAM_BOAR:
        SWITCH_TO(self, boar);
        break;
    case AVATAR_ROAM_FROG:
        SWITCH_TO(self, frog);
        break;
    case AVATAR_ROAM_TRANSFORM:
        SWITCH_TO(self, transform);
        break;
    case AVATAR_ROAM_FLEA:
        SWITCH_TO(self, flea);
        break;
    case AVATAR_ROAM_GUARDIAN:
        SWITCH_TO(self, guardian);
        break;
    default:
        break;
    }
}

int AvatarModeRoam__GetStateSaveSize(AvatarModeRoam* self) { return self->state->GetSaveSize(); }
void AvatarModeRoam__SaveState(AvatarModeRoam* self, void* data, int save) { self->state->Save(data, save); }
}

// Constructor of AvatarGroundProbe. Written out, because the box gets its type before its frame.
extern "C" AvatarGroundProbe* fn_8013D680(AvatarGroundProbe* self, ObbShape* body)
{
    OFF(char*, self, 0) = groundProbeVtable;
    OFF(char*, &self->volume, 0) = groundVolumeVtable;
    AvatarGroundVolume* volume = &self->volume;
    OwnedObbShape* box = &volume->box;
    volume->box.type = kShapeObb;
    box->rot = &self->volume.box.ownRot;
    box->pos = &self->volume.box.ownPos;
    self->hit = 0;
    AvatarGroundVolume__Init(volume, body);
    return self;
}

void* AvatarGroundProbe::CollisionInterface_v00()
{
    hit = 0;
    return volume.body;
}

// The box of the avatar touches something. If that is another box and its surface is flat enough to stand on, the pair is
// rejected and the volume, turned to the contact, is tested instead.
int AvatarGroundProbe::CollisionInterface_v01(CollisionPair* pair)
{
    if (pair->kind == kPairObbObb) {
        Vec3f contact;
        Vec3f normal;
        ObbObbPair__GetContact(pair, &contact, &normal);
        AvatarGroundVolume* v = &volume;
        if (((ObbObbPair*)pair)->b == v->body) Negate(normal);
        if (normal.y > COS_35) {
            AvatarGroundVolume__Place(v, &contact);
            hit = 1;
            return 1;
        }
    }
    hit = 0;
    return 0;
}

CollisionInterface* AvatarGroundProbe::CollisionInterface_v03()
{
    if (hit) {
        hit = 0;
        return &volume;
    }
    return 0;
}

// The last element is a reference: the original loads it after the other stores.
static inline void SetMatrix(Mtx33& r, float a, float b, float c, float d, float e, float f, float g, float h, const F32& i)
{
    r.m[0] = a; r.m[1] = b; r.m[2] = c;
    r.m[3] = d; r.m[4] = e; r.m[5] = f;
    r.m[6] = g; r.m[7] = h; r.m[8] = i;
}

extern "C" {
// Sets up the volume for the box of an avatar: a cube with edges of 10 units.
void AvatarGroundVolume__Init(AvatarGroundVolume* self, ObbShape* body)
{
    self->body = body;
    ObbShape& box = self->box;
    box.box.hi.Set(5.0f, 5.0f, 5.0f);
    box.box.lo = -box.box.hi;
    box.radius = box.box.hi.Length();
}

// Places the cube with the middle of its bottom at the feet of the avatar. It is turned to the contact and tilted up by 35
// degrees, so that everything in it is above a slope of that angle.
void AvatarGroundVolume__Place(AvatarGroundVolume* self, const Vec3f* contact)
{
    Vec3f feet = *self->body->pos;
    AddY(feet, self->body->box.lo.y);
    Vec3f forward = *contact - feet;
    SetY(forward, 0.0f);
    if (!Normalize(forward)) forward.Set(0.0f, 0.0f, 1.0f);
    forward *= COS_35;
    SetY(forward, SIN_35);
    Vec3f side(forward.z, 0.0f, -forward.x);
    Vec3f up = Cross(forward, side);
    self->box.ownPos = feet + up * 5.0f;
    SetMatrix(self->box.ownRot, side.x, side.y, side.z, up.x, up.y, up.z, forward.x, forward.y, forward.z);
}
}

void* AvatarGroundVolume::CollisionInterface_v00() { return &box; }
