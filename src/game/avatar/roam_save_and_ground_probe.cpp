// The roam mode of the avatar: debug lines, the saved game and the choice of the state by number, then the ground probe.
#define OWNS_8013C9B0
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
    Vec3f slideDirection;
    Vec3f slideNormal;
    Vec3f unk_2890;                     // 0x40
    Vec3f unk_289C;
    Vec3f push;
    F32 unk_2830;                       // 0x64
    F32 groundHeight;
    F32 unk_2864;
    F32 unk_28A8;                       // 0x70
    F32 unk_28D8;
    F32 unk_28DC;
    F32 unk_28E4;
    F32 unk_28E8;                       // 0x80
    F32 unk_2970;
    S32 surface;
    S32 oldSurface;
    S32 unk_2958;                       // 0x90
    S32 unk_296C;
    U8 toesLeftBone;
    U8 toesRightBone;
    U32 unk_281C : 1;                   // 0x9A
    U32 unk_2820 : 1;
    U32 onGround : 1;
    U32 wasOnGround : 1;
    U32 unk_28BC : 1;
    U32 unk_28C0 : 1;
    U32 unk_28C4 : 1;
    U32 unk_28C8 : 1;
    U32 unk_28D4 : 1;
    U32 draining : 1;                   // the drain effects run
    U32 unk_2960 : 1;
    U32 unk_2964 : 1;
    S32 unk_9C;                         // never written
};
SIZE_CHECK(RoamSave, 0xA0);

extern "C" {
extern BoxEdge boxEdges[12] asm("lbl_803A8104");
extern char groundProbeVtable[] asm("_vt.17AvatarGroundProbe");
extern char groundVolumeVtable[] asm("_vt.18AvatarGroundVolume");

void DrawDebugLine(const Vec3f* from, const Vec3f* to, int color) asm("DebugDraw__Line_801BDA74");
void GetObbContact(CollisionPair* pair, Vec3f* pos, Vec3f* normal) asm("ObbObbPair__GetContact");

int AvatarModeRoam__GetOwnSaveSize(AvatarModeRoam* self);
int AvatarModeRoam__GetStateId(AvatarModeRoam* self);
void AvatarModeRoam__RestoreState(AvatarModeRoam* self, int id);
int AvatarModeRoam__GetStateSaveSize(AvatarModeRoam* self);
void AvatarModeRoam__SaveState(AvatarModeRoam* self, void* data, int save);
void AvatarGroundVolume__Init(AvatarGroundVolume* self, ObbShape* body);
void AvatarGroundVolume__Place(AvatarGroundVolume* self, const Vec3f* contact);
}

// The state that runs, and the one that the mode wants to run.
#define ROAM_STATE(mode) OFF(GP(AvatarRoamState), mode, 0x638)
#define ROAM_NEXT_STATE(mode) OFF(GP(AvatarRoamState), mode, 0x63C)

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
    for (unsigned e = 0; e < 12; e++) DrawDebugLine(&c[boxEdges[e].a], &c[boxEdges[e].b], 5);

    Vec3f low[2];                       // the last point and this one
    Vec3f high[2];
    low[1].y = low[0].y = Y(self->groundPos);
    high[1].y = high[0].y = Y(self->groundPos) - self->unk_28D8 + self->groundHeight;
    high[0].x = low[0].x = X(self->avatar->CActor::pos) +
        self->tuning.form->SurfaceSampleRadius * NthSample(self, NumSamples(self->tuning)).y;
    high[0].z = low[0].z = Z(self->avatar->CActor::pos) +
        self->tuning.form->SurfaceSampleRadius * NthSample(self, NumSamples(self->tuning)).x;
    for (unsigned k = 0; k < NumSamples(self->tuning); k++) {
        high[1].x = low[1].x = X(self->avatar->CActor::pos) + self->tuning.form->SurfaceSampleRadius * SampleX(self, k);
        high[1].z = low[1].z = Z(self->avatar->CActor::pos) + self->tuning.form->SurfaceSampleRadius * SampleZ(self, k);
        DrawDebugLine(&low[0], &low[1], 2);
        DrawDebugLine(&high[0], &high[1], 2);
        DrawDebugLine(&low[1], &high[1], 2);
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
        s->slideDirection = slideDirection;
        s->slideNormal = slideNormal;
        s->unk_2890 = unk_2890;
        s->unk_289C = unk_289C;
        s->push = push;
        s->unk_2830 = unk_2830;
        s->groundHeight = groundHeight;
        s->unk_2864 = unk_2864;
        s->unk_28A8 = unk_28A8;
        s->unk_28D8 = unk_28D8;
        s->unk_28DC = unk_28DC;
        s->unk_28E4 = unk_28E4;
        s->unk_28E8 = unk_28E8;
        s->unk_2970 = unk_2970;
        s->surface = surface;
        s->oldSurface = oldSurface;
        s->unk_2958 = unk_2958;
        s->unk_296C = unk_296C;
        s->toesLeftBone = toesLeftBone;
        s->toesRightBone = toesRightBone;
        s->unk_281C = unk_281C;
        s->unk_2820 = unk_2820;
        s->onGround = onGround;
        s->wasOnGround = wasOnGround;
        s->unk_28BC = unk_28BC;
        s->unk_28C0 = unk_28C0;
        s->unk_28C4 = unk_28C4;
        s->unk_28C8 = unk_28C8;
        s->unk_28D4 = unk_28D4;
        s->draining = drainEffects[0] ? 1 : 0;
        s->unk_2960 = unk_2960;
        s->unk_2964 = unk_2964;
    } else {
        groundNormal = s->groundNormal;
        groundPos = s->groundPos;
        oldGroundPos = s->oldGroundPos;
        slideDirection = s->slideDirection;
        slideNormal = s->slideNormal;
        unk_2890 = s->unk_2890;
        unk_289C = s->unk_289C;
        push = s->push;
        unk_2830 = s->unk_2830;
        groundHeight = s->groundHeight;
        unk_2864 = s->unk_2864;
        unk_28A8 = s->unk_28A8;
        unk_28D8 = s->unk_28D8;
        unk_28DC = s->unk_28DC;
        unk_28E4 = s->unk_28E4;
        unk_28E8 = s->unk_28E8;
        unk_2970 = s->unk_2970;
        surface = s->surface;
        oldSurface = s->oldSurface;
        unk_2958 = s->unk_2958;
        unk_296C = s->unk_296C;
        toesLeftBone = s->toesLeftBone;
        toesRightBone = s->toesRightBone;
        unk_281C = s->unk_281C;
        unk_2820 = s->unk_2820;
        onGround = s->onGround;
        wasOnGround = s->wasOnGround;
        unk_28BC = s->unk_28BC;
        unk_28C0 = s->unk_28C0;
        unk_28C4 = s->unk_28C4;
        unk_28C8 = s->unk_28C8;
        unk_28D4 = s->unk_28D4;
        unk_2960 = s->unk_2960;
        unk_2964 = s->unk_2964;
        if (s->draining) AvatarModeRoam__StartFootFire(this);
        AvatarModeRoam__RestoreState(this, s->state);
    }
    AvatarModeRoam__SaveState(this, (char*)data + AvatarModeRoam__GetOwnSaveSize(this), save);
    return AvatarModeRoam::GetSaveSize();
}

extern "C" {
// Number of the state that runs, AvatarRoamStateId.
int AvatarModeRoam__GetStateId(AvatarModeRoam* self)
{
    if (ROAM_STATE(self) == &self->standard) return AVATAR_ROAM_STANDARD;
    if (ROAM_STATE(self) == &self->sheep) return AVATAR_ROAM_SHEEP;
    if (ROAM_STATE(self) == &self->carry) return AVATAR_ROAM_CARRY;
    if (ROAM_STATE(self) == &self->web) return AVATAR_ROAM_WEB;
    if (ROAM_STATE(self) == &self->trampoline) return AVATAR_ROAM_TRAMPOLINE;
    if (ROAM_STATE(self) == &self->goTo) return AVATAR_ROAM_GO_TO;
    if (ROAM_STATE(self) == &self->wallSplat) return AVATAR_ROAM_WALL_SPLAT;
    if (ROAM_STATE(self) == &self->squirrel) return AVATAR_ROAM_SQUIRREL;
    if (ROAM_STATE(self) == &self->chicken) return AVATAR_ROAM_CHICKEN;
    if (ROAM_STATE(self) == &self->bear) return AVATAR_ROAM_BEAR;
    if (ROAM_STATE(self) == &self->boar) return AVATAR_ROAM_BOAR;
    if (ROAM_STATE(self) == &self->frog) return AVATAR_ROAM_FROG;
    if (ROAM_STATE(self) == &self->transform) return AVATAR_ROAM_TRANSFORM;
    if (ROAM_STATE(self) == &self->flea) return AVATAR_ROAM_FLEA;
    if (ROAM_STATE(self) == &self->look) return AVATAR_ROAM_LOOK;
    if (ROAM_STATE(self) == &self->guardian) return AVATAR_ROAM_GUARDIAN;
    return AVATAR_ROAM_STANDARD;
}

static inline void EndState(AvatarModeRoam* self) { ROAM_STATE(self)->End(); }
// A macro, because the address of the new state is computed after End.
#define SWITCH_TO(self, member) \
    do { \
        EndState(self); \
        AvatarRoamState* state = &(self)->member; \
        ROAM_NEXT_STATE(self) = state; \
        ROAM_STATE(self) = state; \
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
        AvatarModeRoam__StartSheep((char*)self);
        ROAM_STATE(self) = ROAM_NEXT_STATE(self);
        break;
    case AVATAR_ROAM_CARRY:
        EndState(self);
        AvatarModeRoam__StartCarry((char*)self);
        ROAM_STATE(self) = ROAM_NEXT_STATE(self);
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
        AvatarModeRoam__StartWallSplat((char*)self);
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

int AvatarModeRoam__GetStateSaveSize(AvatarModeRoam* self) { return ROAM_STATE(self)->GetSaveSize(); }
void AvatarModeRoam__SaveState(AvatarModeRoam* self, void* data, int save) { ROAM_STATE(self)->Save(data, save); }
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
        GetObbContact(pair, &contact, &normal);
        AvatarGroundVolume* v = &volume;
        if (OFF(GP(ObbShape), pair, 0x1C) == v->body) Negate(normal);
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
