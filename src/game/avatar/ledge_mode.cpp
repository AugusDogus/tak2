// The ledge mode of the avatar: finding a ledge in front of it, taking hold, letting go and climbing up.
#include "game/functions.h"
#include "game/actor_types.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/camera.h"
#include "game/events.h"
#include "game/query.h"
#include "game/script.h"
#include "game/simple.h"
#include "math/geom.h"

enum { LEDGE_ATTACHED = 0x1 };                          // AvatarLedgeState::flags

// Animations of the ledge mode, labels of the animation script.
enum LedgeAnimation {
    ANIM_HANG = 0x901,
    ANIM_LET_GO = 0xA01,
    ANIM_CLIMB = 0xB01
};

extern "C" {
void GetStick(AvatarInput* input, F32* x, F32* y) asm("AvatarInput__GetStick");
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
    if (AnimationLabel(self->avatar) != ANIM_HANG) return;
    CCameraMgr* camera = self->avatar->camera;
    int type = camera->stack.CurrentId();
    float yaw;
    if (type == kBanjoCam || type == kSpectatorCam || type == kLinkCam || type == kFollowCam || type == kFixedCam || type == kUserCam)
        yaw = WrapPi(Atan2(-camera->rot.m[6], -camera->rot.m[8]));
    else
        yaw = 0.0f;
    GetStick(self->avatar->input, &x, &y);
    float magnitude = Avatar__GetInputLength(x, y);
    float forward = magnitude * cosf(Avatar__GetInputAngleRadians(x, y) + yaw - self->avatar->yaw);
    if (forward < -0.5f) AvatarLedgeState__LetGo(self);
}

// A pressed: a hanging avatar climbs up.
void AvatarLedgeState__ClimbUp(AvatarLedgeState* self)
{
    if (AnimationLabel(self->avatar) != ANIM_HANG) return;
    int none = 0;
    CSimple* base = (CSimple*)(CActor*)self->base;
    self->hanging = none;
    self->flags &= ~LEDGE_ATTACHED;
    if (base) {
        base->ProtagonistOff(self->avatar);
        self->base = 0;
    }
    CAvatar__StartAnimation(self->avatar, ANIM_CLIMB, 0, 0, 0, 1);
}

void AvatarLedgeState__UnusedHandlerA(AvatarLedgeState* self) {}
void AvatarLedgeState__UnusedHandlerB(AvatarLedgeState* self) {}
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
    if (a->mode == AVATAR_MODE_ROAM && AvatarModeRoam__GetStateId((AvatarModeRoam*)a->modes[AVATAR_MODE_ROAM]) == AVATAR_ROAM_SHEEP) return 0;
    switch (label) {
    case ANIM_HANG:
        AvatarLedgeState__TryGrab(&hang);
    case ANIM_LET_GO:
    case ANIM_CLIMB:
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

static inline int Cast(CQueryLine& query, RayHit& hit) { return hit.Fill(query.GetRay(), gCollision->Find(&query)); }

extern "C" {
// Finds the top of a ledge in front of pos. The first ray falls from the height lift + height at the full distance to the
// height lift at 0.9 of it; if it misses, a second one falls from the near side to the far side.
int Ledge__FindInFront(RayHit* out, Vec3f* pos, float yaw, float height, float lift, float distance, CActor* ignore)
{
    float degrees = yaw * kRadToDeg;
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
    CQueryLine query;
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
    if (found) *out = hit;
    return found;
}

// Takes hold of a ledge in front of the avatar, 1 if there is one. It needs a flat top, a drop of more than 1.5 below it,
// a wall under its edge and no wall above it (actors do not count). The avatar is moved to the wall and turned toward it.
int AvatarLedgeState__TryGrab(AvatarLedgeState* self)
{
    RayHit ledge;
    float hangDepth = 0.82f;
    CActor* ignore = 0;
    ActorInterface* other = self->GetIgnoredInterface();
    if (other) ignore = other->GetActor();
    int found = Ledge__FindInFront(&ledge, &self->avatar->CActor::pos, self->avatar->yaw, 0.55f, 0.5f, 0.5f, ignore);
    if (found && (ledge.surface == self->noLedgeHangSurface || self->avatar->noLedgeHang == 1)) found = 0;
    if (found && !(ledge.normal.y <= 0.8f)) {
        gCollision->pool.Rewind();
        RayHit ground;
        CQueryLine query;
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
                CAvatar__StartAnimation(self->avatar, ANIM_HANG, 0, 1, 0, 1);
                ZeroVec(self->avatar->vel);
                self->avatar->CActor::pos.y = ledge.pos.y - hangDepth - 0.25f;
                Vec3f hold;
                Vec3f facing;
                facing.x = 0.0f;
                facing.y = 0.0f;
                facing.z = 0.0f;
                self->avatar->yaw = WrapPi(kPI + Atan2(wall.normal.x, wall.normal.z));
                facing.y = self->avatar->yaw;
                MathUtil__OffsetPointXZByAngle((self->avatar->yaw + kPI) * kRadToDeg, 0.165f, &wall.pos, &hold);
                float x = hold.x;
                self->avatar->CActor::pos.x = x;
                float z = hold.z;
                self->avatar->CActor::pos.z = z;
                self->justGrabbed = 1;
                self->avatar->rot.SetEuler(facing);
                self->hanging = 1;
                return 1;
            }
        }
    }
    return 0;
}

int AvatarLedgeState__SaveSize() { return 0; }
}

int AvatarModeLedge::GetSaveSize() { return AvatarLedgeState__SaveSize(); }

int AvatarModeLedge::Save(void* data, int save)
{
    if (!save) Begin();
    return AvatarModeLedge::GetSaveSize();
}

extern "C" {
// Lets go of the ledge and moves back from it at 1.25 units per second.
void AvatarLedgeState__LetGo(AvatarLedgeState* self)
{
    self->hanging = 0;
    self->flags &= ~LEDGE_ATTACHED;
    CAvatar__StartAnimation(self->avatar, ANIM_LET_GO, 0, 0, 0, 1);
    Vec3f origin(0.0f, 0.0f, 0.0f);
    CAvatar* avatar = self->avatar;
    MathUtil__OffsetPointXZByAngle(avatar->yaw * kRadToDeg + 180.0f, 1.25f, &origin, &avatar->vel);
    if (self->base) {
        ((CSimple*)(CActor*)self->base)->ProtagonistOff(self->avatar);
        self->base = 0;
    }
}
}
