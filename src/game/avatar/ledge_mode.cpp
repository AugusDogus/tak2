// The ledge mode of the avatar: finding a ledge in front of it, taking hold, letting go and climbing up.
#define OWNS_801258C4
#include "game/functions.h"
#include "game/actor_types.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/camera.h"
#include "game/events.h"
#include "game/offset.h"
#include "game/query.h"
#include "game/script.h"
#include "game/simple.h"
#include "math/geom.h"

// Animations of the ledge mode, labels of the animation script.
enum LedgeAnimation {
    kAnimHang = 0x901,
    kAnimLetGo = 0xA01,
    kAnimClimb = 0xB01
};

extern "C" {
extern F32 lbl_80406F8C;                                // 180 / pi

int Ledge__FindInFront(RayHit* out, Vec3f* pos, float yaw, float height, float lift, float distance, CActor* ignore);
int AvatarLedgeState__TryGrab(AvatarLedgeState* self);
void AvatarLedgeState__LetGo(AvatarLedgeState* self);

void ApplyDeadZone(AvatarInput* input, F32* x, F32* y) asm("AvatarInput__GetStick");
float StickMagnitude(float x, float y) asm("Avatar__GetInputLength");
int RoamStateId(AvatarMode* roam) asm("AvatarModeRoam__GetStateId");   // AvatarRoamStateId
CActor* NoCollideActor(CAvatar* avatar) asm("CAvatar__GetNoCollideActor");
}

static inline int AnimationLabel(CAvatar* avatar) { return avatar->ts->threads[TS_THREAD_ANIM]->label; }

extern "C" {
// Called by the animation script: from here on the avatar counts as standing on the ground.
void SetLedgeCriteriaGround(AvatarLedgeState* self)
{
    S32 onGround = 1;
    self->avatar->isOnGround->Set(&onGround);
}

// Stick handler: pushed more than half way against the facing of a hanging avatar it lets go. With the cameras below the
// stick is relative to the view.
void AvatarLedgeState__HandleStick(AvatarLedgeState* self, float stickX, float stickY)
{
    F32 x;
    F32 y;
    x = stickX;
    y = stickY;
    if (AnimationLabel(self->avatar) != kAnimHang) return;
    CCameraMgr* camera = self->avatar->camera;
    int type = camera->stack.CurrentId();
    float yaw;
    if (type == kBanjoCam || type == kSpectatorCam || type == kLinkCam || type == kFollowCam || type == kFixedCam || type == kUserCam)
        yaw = WrapPi(Atan2(-camera->rot.m[6], -camera->rot.m[8]));
    else
        yaw = 0.0f;
    ApplyDeadZone(self->avatar->input, &x, &y);
    float magnitude = StickMagnitude(x, y);
    float forward = magnitude * cosf(Avatar__GetInputAngleRadians(x, y) + yaw - self->avatar->yaw);
    if (forward < -0.5f) AvatarLedgeState__LetGo(self);
}

// Button handler: a hanging avatar climbs up.
void AvatarLedgeState__ClimbUp(AvatarLedgeState* self)
{
    if (AnimationLabel(self->avatar) != kAnimHang) return;
    int none = 0;
    CSimple* base = (CSimple*)(CActor*)self->base;
    self->unk_C = none;
    self->flags &= ~1;
    if (base) {
        base->ProtagonistOff(self->avatar);
        self->base = 0;
    }
    CAvatar__StartAnimation(self->avatar, kAnimClimb, 0, 0, 0, 1);
}

void fn_80125BB4(AvatarLedgeState* self) {}
void fn_80125BB8(AvatarLedgeState* self) {}
}

// Not in a guise, while dying or with a sheep in the arms.
int AvatarModeLedge::WantsControl()
{
    if (avatar->inventory->guise) return 0;
    if (avatar->deathDelay != 0.0f) return 0;
    bool dying = false;
    if (avatar->dying && avatar->holdCount <= 0) dying = true;
    if (dying) return 0;
    CAvatar* a = avatar;
    int label = AnimationLabel(a);
    if (a->mode == AVATAR_MODE_ROAM && RoamStateId(a->modes[AVATAR_MODE_ROAM]) == AVATAR_ROAM_SHEEP) return 0;
    switch (label) {
    case kAnimHang:
        AvatarLedgeState__TryGrab(&hang);
    case kAnimLetGo:
    case kAnimClimb:
        return 1;
    default:
        return AvatarLedgeState__TryGrab(&hang);
    }
}

AvatarState* AvatarModeLedge::Begin()
{
    unk_188 = 0;
    AvatarLedgeState* s = &hang;
    state = s;
    next = s;
    s->Begin();
    CActor* other = NoCollideActor(avatar);
    avatar->ignoreActor = other;
    if (other) other->deathEvents |= EVENT_TO_AVATARS;
    return state;
}

void AvatarModeLedge::End()
{
    CSimple* base = (CSimple*)(CActor*)hang.base;
    if (base) {
        base->ProtagonistOff(avatar);
        hang.base = 0;
    }
    avatar->ts->scriptFlags &= ~0x200;
    avatar->ignoreActor = 0;
}

AvatarState* AvatarModeLedge::Continue()
{
    CActor* other = NoCollideActor(avatar);
    avatar->ignoreActor = other;
    if (other) other->deathEvents |= EVENT_TO_AVATARS;
    return state;
}

void AvatarModeLedge::Place(Vec3f* pos, float heading)
{
    AvatarLedgeState* s = &hang;
    next = s;
    s->Place(pos, heading);
}

int AvatarModeLedge::AcceptsStart(Vec3f* pos, float heading) { return 0; }

// AvatarModeLedge::Init
extern "C" void AvatarModeLedge__Init(AvatarModeLedge* self) { self->hang.Init(); }

// Takes over what was hit, but not the entity and the contact.
static inline void CopyHit(RayHit& to, const RayHit& from)
{
    to.actor = from.actor;
    to.pos = from.pos;
    to.normal = from.normal;
    to.material = from.material;
    to.surface = from.surface;
    to.t = from.t;
    to.pair = from.pair;
    to.hasColor = from.hasColor;
    to.shade = from.shade;
    to.color = from.color;
}

// RayShape and CQueryLine again, with a constructor that sets the flags of the ray before its limits. Ledge__FindInFront
// comes out right only with this order. Both functions below use it, a CQueryLine would give its vtable a second name.
struct FlagsFirstRay : CollisionShape {
    Vec3f start;
    Vec3f dir;
    U32 flags;
    F32 t0, t1;
    F32 t;
    GP(CollisionPair) hit;
    S32 active;

    FlagsFirstRay()
    {
        type = kShapeRay;
        ZeroVec(start);
        dir.Set(1.0f, 0.0f, 0.0f);
        active = 0;
        U32 f = 0;
        f = RayShape::Mix(f, kRayHitBoth, kRaySideMask);
        f = RayShape::Mix(f, kRaySegment, kRayRangeMask);
        t0 = 0.0f;
        t1 = 1.0f;
        f = RayShape::Mix(f, kRayAll, kRayModeMask);
        flags = f;
    }
};
SIZE_CHECK(FlagsFirstRay, 0x34);

class LedgeQuery : public CQuery {
public:
    FlagsFirstRay ray;

    LedgeQuery() : CQuery(kClass_64000000[0])
    {
        selectShape = 0;
        SetShape(&ray);
    }
    ~LedgeQuery();
    RayShape& GetRay() { return *(RayShape*)&ray; }
    virtual int StageEntity_v00(StageVolume* out);
};

static inline int Cast(LedgeQuery& query, RayHit& hit) { return hit.Fill(query.GetRay(), gCollision->Find(&query)); }

extern "C" {
// Finds the top of a ledge in front of pos. The first ray falls from the height lift + height at the full distance to the
// height lift at 0.9 of it; if it misses, a second one falls from the near side to the far side.
int Ledge__FindInFront(RayHit* out, Vec3f* pos, float yaw, float height, float lift, float distance, CActor* ignore)
{
    float degrees = yaw * lbl_80406F8C;
    Vec3f farLow, nearLow, farHigh, nearHigh;
    MathUtil__OffsetPointXZByAngle(degrees, distance, pos, &farLow);
    Self(farLow).y = pos->y + lift;
    farHigh = farLow;
    farHigh.y += height;
    MathUtil__OffsetPointXZByAngle(degrees, distance * 0.9f, pos, &nearLow);
    nearLow.y = pos->y + lift;
    nearHigh = nearLow;
    nearHigh.y += height;
    gCollision->pool.Rewind();
    RayHit hit;
    LedgeQuery query;
    query.Ignore(ignore);
    query.excludeMask = kLayer02000000.Plus(kLayer01000000);
    query.GetRay().SetSegment(farHigh, nearLow);
    query.GetRay().SetSides(kRayHitFront);
    query.GetRay().SetMode(kRayNearest);
    int found = Cast(query, hit);
    if (!found) {
        query.GetRay().SetSegment(nearHigh, farLow);
        found = Cast(query, hit);
    }
    if (found) CopyHit(*out, hit);
    return found;
}

// Takes hold of a ledge in front of the avatar, 1 if there is one. It needs a flat top, a drop of more than 1.5 below it,
// a wall under its edge and no wall above it (actors do not count). The avatar is moved to the wall and turned toward it.
int AvatarLedgeState__TryGrab(AvatarLedgeState* self)
{
    RayHit ledge;
    float hangDepth = 0.82f;
    CActor* ignore = 0;
    ActorInterface* other = self->AvatarState_v19();
    if (other) ignore = other->ActorInterface_v05();
    int found = Ledge__FindInFront(&ledge, &self->avatar->CActor::pos, self->avatar->yaw, 0.55f, 0.5f, 0.5f, ignore);
    // unk_14 is the number of the surface type NoLedgeHang.
    if (found && (ledge.surface == self->unk_14 || self->avatar->noLedgeHang == 1)) found = 0;
    if (found && !(ledge.normal.y <= 0.8f)) {
        gCollision->pool.Rewind();
        RayHit ground;
        LedgeQuery query;
        query.Ignore(ignore);
        query.excludeMask = kLayer02000000.Plus(kLayer01000000);
        query.GetRay().Start() = self->avatar->CActor::pos;
        query.GetRay().Start().y += 0.5f;
        query.GetRay().Dir().Set(0.0f, -3.5f, 0.0f);
        query.GetRay().SetSides(kRayHitFront);
        query.GetRay().SetMode(kRayNearest);
        if (!(Cast(query, ground) && ledge.pos.y - ground.pos.y <= 1.5f)) {
            Vec3f from, to, angles;
            CSimple* simple = (CSimple*)(CActor*)ledge.actor;
            self->base = 0;
            if (simple && IsType(simple, kClass_Simple)) {
                if (simple->ts->flags & 1) return 0;
                int type = simple->actorType;
                angles = simple->angles;                // not used
                switch (type) {
                case ACTOR_SUSPENSION_BRIDGE:
                case ACTOR_TEETER:
                case ACTOR_TRAMPOLINE:
                case ACTOR_DEVICE:
                case ACTOR_PITBASE:
                case ACTOR_SHRINE:
                case ACTOR_EXPLODINGBARREL:
                case ACTOR_POWERBRIDGE:
                case ACTOR_ORBIT_FLOATER:
                    return 0;
                }
                self->base = simple;
            }
            from = self->avatar->CActor::pos;
            to = ledge.pos;
            to.y = from.y = ledge.pos.y - 0.1f;
            RayHit wall;
            query.GetRay().SetSegment(from, to);
            if (Cast(query, wall)) {
                from.y = ledge.pos.y + 0.6f;
                to.y = from.y;
                query.GetRay().SetSegment(from, to);
                if (Cast(query, wall) && !wall.actor) return 0;
                CAvatar__StartAnimation(self->avatar, kAnimHang, 0, 1, 0, 1);
                ZeroVec(self->avatar->vel);
                self->avatar->CActor::pos.y = ledge.pos.y - hangDepth - 0.25f;
                Vec3f hold;
                Vec3f facing;
                facing.x = 0.0f;
                facing.y = 0.0f;
                facing.z = 0.0f;
                self->avatar->yaw = WrapPi(lbl_80406F68 + Atan2(wall.normal.x, wall.normal.z));
                facing.y = self->avatar->yaw;
                MathUtil__OffsetPointXZByAngle((self->avatar->yaw + lbl_80406F68) * lbl_80406F8C, 0.165f, &wall.pos, &hold);
                float x = hold.x;
                self->avatar->CActor::pos.x = x;
                float z = hold.z;
                self->avatar->CActor::pos.z = z;
                OFF(S32, self, 0x8) = 1;
                self->avatar->rot.SetEuler(facing);
                self->unk_C = 1;
                return 1;
            }
        }
    }
    return 0;
}

int fn_80128E70() { return 0; }
}

int AvatarModeLedge::GetSaveSize() { return fn_80128E70(); }

int AvatarModeLedge::Save(void* data, int save)
{
    if (!save) Begin();
    return AvatarModeLedge::GetSaveSize();
}

extern "C" {
// Lets go of the ledge and moves back from it at 1.25 units per second.
void AvatarLedgeState__LetGo(AvatarLedgeState* self)
{
    self->unk_C = 0;
    self->flags &= ~1;
    CAvatar__StartAnimation(self->avatar, kAnimLetGo, 0, 0, 0, 1);
    Vec3f origin(0.0f, 0.0f, 0.0f);
    CAvatar* avatar = self->avatar;
    MathUtil__OffsetPointXZByAngle(avatar->yaw * lbl_80406F8C + 180.0f, 1.25f, &origin, &avatar->vel);
    if (self->base) {
        ((CSimple*)(CActor*)self->base)->ProtagonistOff(self->avatar);
        self->base = 0;
    }
}
}
