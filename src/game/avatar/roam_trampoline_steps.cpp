// AvatarRoamTrampoline, thrown by a trampoline or a catapult: the movement in each step, and the events of the pad.
#define OWNS_8015810C
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/camera.h"
#include "game/chain.h"
#include "game/events.h"
#include "game/query.h"
#include "game/script.h"
#include "game/simple.h"
#include "math/geom.h"

// AvatarRoamTrampoline::step
enum {
    STEP_NONE = 0,
    STEP_BOUNCE = 1,                    // stands on the pad while it goes down and up again
    STEP_LAUNCH = 2,                    // gets ready to be thrown to the target of the pad
    STEP_LEAVE_A = 3,                   // gets off backwards, turned by -45 degrees
    STEP_LEAVE_B = 4,                   // the same, by 45 degrees
    STEP_SLIDE = 5                      // slides to a stop next to the pad
};

// Events of the pad.
enum {
    EVENT_PAD_BOUNCE = 0xA7,
    EVENT_PAD_LAUNCH = 0xA8,
    EVENT_PAD_LEAVE_A = 0xA9,
    EVENT_PAD_LEAVE_B = 0xAA,
    EVENT_PAD_RELEASE = 0xAB            // data: S32, not 0 for a higher jump
};

// Script ids of the avatar.
enum {
    SCRIPT_THROWN = 0x4800,
    SCRIPT_SLIDE = 0x4801
};

// CSimple::targetPeakHeight that was not set
const float kNoPeakHeight = 3.39e38f;

extern "C" {
void JumpWithHeight(CAvatar* avatar, const Vec3f& to, float height) asm("CAvatar__JumpToAboveBoth");
void JumpWithSpeed(CAvatar* avatar, const Vec3f& to, float speed) asm("CAvatar__JumpToWithSpeed");
int HasJumpTarget(CSimple* actor) asm("CSimple__HasTarget");
void SetFollowHeight(FollowCamera* camera, int mode, float height) asm("FollowCamera__SetHeight");
float LaunchSpeed(float from, float to, float gravity) asm("MathUtil__YVelocityToReachHeight");
void ReturnToStandard(AvatarModeRoam* mode) asm("AvatarModeRoam__StartStandard");
}

static inline CSimple* Simple(CActor* actor) { return (CSimple*)actor; }
static inline bool HasProp(CActor* actor, const char* name) { return ts_GetVarInt(actor->ts, TS_THREAD_AI, name) ? 1 : 0; }

static inline void GetGoal(CAvatar* avatar, AvatarGoal* goal) { avatar->goal->Get(goal); }
static inline void SetGoal(CAvatar* avatar, AvatarGoal* goal) { avatar->goal->Set(goal); }
static inline void SetFacing(AvatarModeRoam* mode, float yaw, float rate, float scale)
{
    mode->yawMode = 0;
    mode->goalYaw = yaw;
    mode->unk_27F0 = rate;
    mode->unk_27E8 = scale;
}
static inline void Coast(AvatarModeRoam* mode, float speed)
{
    mode->speedMode = 0;
    mode->goalSpeed = speed;
}

// Height of the jump above the pad, by how hard the avatar landed on it.
static inline float JumpHeight(AvatarRoamTrampoline* self)
{
    if (self->unk_120 == 0) {
        switch (self->unk_12C) {
        case 2: return 12.0f;
        case 1: return 8.0f;
        case 0:
        default: return 4.0f;
        }
    } else {
        switch (self->unk_12C) {
        case 2: return 14.0f;
        case 1: return 10.0f;
        case 0:
        default: return 6.0f;
        }
    }
}

// Moves the avatar in the current step. When the pad has sent EVENT_PAD_RELEASE, the next step begins.
void AvatarRoamTrampoline::EndStep(F32 dt)
{
    switch (step) {
    case STEP_LAUNCH:
    case STEP_LEAVE_A:
    case STEP_LEAVE_B:
        if (LenSq(avatar->CActor::pos - pad->Pos()) > 0.25f) BoneChainSet__ResetAll(avatar->chains);
        avatar->ts->players[0].frame = pad->ts->players[0].frame;
        break;
    case STEP_BOUNCE: {
        // Down with 6.857 units per second and up again: back at the start after 0.233 seconds.
        timer += dt;
        float h = timer * timer * 29.38775062561035f - timer * 6.857142925262451f;
        avatar->CActor::pos.y = pad->pos.y + 0.6f + h;
        break;
    }
    case STEP_SLIDE: {
        if (avatar->ts->threads[TS_THREAD_ANIM]->label != SCRIPT_SLIDE) {
            step = STEP_NONE;
            ReturnToStandard(mode);
            break;
        }
        CQueryXZ query;
        query.includeMask = kLayerC0000000;
        query.Above(avatar->CActor::pos, 1.0f);
        if (CastQuery(&query)) {
            float y = query.end.y;
            avatar->CActor::pos.y = y;
        }
        timer += dt;
        float speed = 3.0f - timer * 3.0f;
        if (speed < 0.0f) speed = 0.0f;
        Coast(mode, speed);
        break;
    }
    }
    if (unk_118 == (EVENT_TO_AVATARS | EVENT_PAD_RELEASE)) {
        switch (step) {
        case STEP_LAUNCH: {
            avatar->CActor::pos.Set(-0.5f, 2.2f, 0.5f);
            avatar->CActor::pos = avatar->CActor::pos * pad->rot + pad->pos;
            mode->groundPos = avatar->CActor::pos;
            avatar->yaw = Simple(pad)->angles.y;
            SetFacing(mode, avatar->yaw, 0.0f, 1.0f);
            BoneChainSet__ResetAll(avatar->chains);
            CAvatar__StartAnimation(avatar, SCRIPT_THROWN, 1, 0, 0, 1);
            CSimple* target;
            if (HasProp(pad, "bPermanentTrampoline")) {
                target = Simple(pad);
            } else {
                CSimple* hive = (CSimple*)ts_GetVarInt(pad->ts, TS_THREAD_AI, "pBeehive");
                target = (CSimple*)ts_GetVarInt(hive->ts, TS_THREAD_AI, "pDeadTree");
            }
            if (target && target->hasTarget) {
                bool hasPeak = false;
                if (HasJumpTarget(target)) hasPeak = target->targetPeakHeight != kNoPeakHeight;
                if (hasPeak)
                    JumpWithHeight(avatar, target->targetPos, target->targetPeakHeight);
                else
                    JumpWithSpeed(avatar, target->targetPos, target->targetYVel);
            } else {
                // No target: 10 units forward.
                Vec3f to(0.0f, 0.0f, 10.0f);
                to = to * pad->rot + pad->pos;
                JumpWithHeight(avatar, to, 2.0f);
            }
            AvatarGoal goal;
            GetGoal(avatar, &goal);
            goal.unk_14 = 1;
            SetGoal(avatar, &goal);
            step = STEP_NONE;
            break;
        }
        case STEP_BOUNCE: {
            FollowCamera* camera = (FollowCamera*)CameraList__Find(&avatar->camera->stack, kFollowCam);
            savedCameraDistance = camera->defaultHeight;    // a height, in spite of the name
            SetFollowHeight(camera, 0, 5.0f);
            float height = JumpHeight(this);
            Vec3f& vel = avatar->vel;
            vel.Set(0.0f, LaunchSpeed(0.0f, height - (avatar->CActor::pos.y - pad->pos.y), -avatar->tuning.Gravity), 0.0f);
            ReturnToStandard(mode);
            avatar->tripFlags |= 2;
            step = STEP_NONE;
            break;
        }
        case STEP_LEAVE_A:
        case STEP_LEAVE_B:
            avatar->CActor::pos.Set(0.0f, 0.0f, -1.0f);
            if (step == STEP_LEAVE_B) avatar->CActor::pos.x = -avatar->CActor::pos.x;
            avatar->CActor::pos = avatar->CActor::pos * pad->rot + pad->pos;
            mode->groundPos = avatar->CActor::pos;
            avatar->yaw = Simple(pad)->angles.y + lbl_80406F68;
            if (step == STEP_LEAVE_B)
                avatar->yaw += Rad(45.0f);
            else
                avatar->yaw += Rad(-45.0f);
            avatar->yaw = WrapPi(avatar->yaw);
            BoneChainSet__ResetAll(avatar->chains);
            ShadowMgr__SetInstanceShadowEnabled(avatar->ts, 1);
            CAvatar__StartAnimation(avatar, SCRIPT_SLIDE, 1, 0, 0, 1);
            step = STEP_SLIDE;
            timer = 0.0f;
            Coast(mode, 3.0f);
            break;
        case STEP_SLIDE:
            break;
        }
    }
    unk_118 = 0;
    AvatarModeRoam__EndStep(mode, dt);
}

static inline U32 Number(int id) { return (U16)id; }

// The first event of a pad starts a step. The later ones of the same pad are kept in unk_118 for EndStep. unk_12C becomes
// 1 or 2 when the avatar fell on the pad with more than 9 or 14 units per second, unless the pad allows no high bounce.
void AvatarRoamTrampoline::HandleEvent(int id, void* data, CActor* sender)
{
    switch (Number(id)) {
    case EVENT_PAD_BOUNCE ... EVENT_PAD_LEAVE_B:
        pad = sender;
        switch (Number(id)) {
        case EVENT_PAD_BOUNCE:
            fallSpeed = avatar->vel.y;
            step = STEP_BOUNCE;
            break;
        case EVENT_PAD_LAUNCH: step = STEP_LAUNCH; break;
        case EVENT_PAD_LEAVE_A: step = STEP_LEAVE_A; break;
        case EVENT_PAD_LEAVE_B: step = STEP_LEAVE_B; break;
        }
        break;
    default:
        bool active = true;
        if (step == STEP_NONE) active = false;
        if (active && sender == pad) {
            unk_118 = id;
            if (Number(id) == EVENT_PAD_RELEASE) {
                S32 higher = *(S32*)data;
                unk_120 = higher;
                if (higher == 0) {
                    float speed = fallSpeed;
                    if (speed > -9.0) unk_12C = higher;
                    else if (speed > -14.0) unk_12C = 1;
                    else unk_12C = 2;
                    if (ts_GetVarInt(pad->ts, TS_THREAD_AI, "bNoHighBounce")) unk_12C = 0;
                }
            }
        }
        break;
    }
}
