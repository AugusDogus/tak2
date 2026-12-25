// AvatarRoamState, the base of the states of the roam mode: passes the steps of a frame on to the mode, and turns the
// stick into a heading and a speed.
#define OWNS_8013C9B0
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/camera.h"
#include "game/level.h"
#include "game/script.h"
#include "game/world.h"
#include "math/geom.h"

extern "C" {
CActor* GetGroundActor(CAvatar* avatar) asm("CAvatar__GetNoCollideActor");
CollisionInterface* GetShapeTree(AvatarModeRoam* mode, CStageEntity* other) asm("AvatarModeRoam__GetCollision");
int FilterContact(AvatarModeRoam* mode, CActor* other, Contact* contact, int arg) asm("AvatarModeRoam__ResolveContact");
void TouchActor(AvatarModeRoam* mode, CActor* other) asm("AvatarModeRoam__Touch");
void StepMode(AvatarModeRoam* mode, float dt) asm("AvatarModeRoam__Step");

void AvatarModeRoam__DrawDebug(AvatarModeRoam* mode);
void AvatarRoamState__SteerFromStick(AvatarRoamState* self, float x, float y, float maxSpeed);
void AvatarRoamTuning__SetForm(AvatarRoamTuning* self, AvatarRoamForm* form);
void AvatarRoamTuning__SetAir(AvatarRoamTuning* self, AvatarAirTuning* air);
float AvatarRoamTuning__GetMaxTurnRate(AvatarRoamTuning* self, int surface);
float AvatarRoamTuning__GetMaxSpeed(AvatarRoamTuning* self, int surface, int onGround);
}

extern template struct FunctorB<AvatarRoamState>;

AvatarRoamState::AvatarRoamState(CAvatar* avatar, AvatarModeRoam* m)
    : AvatarState(avatar), mode(m), on_F4(this, &AvatarRoamState::On_8013DE5C)
{
    unk_10C = 0.0f;
}

void AvatarRoamState::Begin()
{
    CAvatar__SetInputMap(avatar, &inputs);
    AvatarRoamTuning__SetForm(&mode->tuning, &mode->tuning.Upright);
    AvatarRoamTuning__SetAir(&mode->tuning, &mode->tuning.StandardAir);
    unk_10C = 0.0f;
}

void AvatarRoamState::Think() { AvatarModeRoam__UpdateScriptLimits(mode); }
void AvatarRoamState::BeginStep(F32 dt) { AvatarModeRoam__BeginStep((char*)(AvatarModeRoam*)mode); }
void AvatarRoamState::Step(F32 dt) { StepMode(mode, dt); }
void AvatarRoamState::EndStep(F32 dt) { AvatarModeRoam__EndStep(mode, dt); }
void AvatarRoamState::AfterSteps() { AvatarModeRoam__AfterSteps(mode); }
CollisionInterface* AvatarRoamState::AvatarState_v14(CStageEntity* other) { return GetShapeTree(mode, other); }
int AvatarRoamState::AvatarState_v16(CActor* other, Contact* contact, int arg) { return FilterContact(mode, other, contact, arg); }
void AvatarRoamState::Touch(CActor* other, Contact* contact) { TouchActor(mode, other); }

// The shape of the actor that the avatar stands on, or 0.
ActorInterface* AvatarRoamState::AvatarState_v19()
{
    CActor* ground = GetGroundActor(avatar);
    if (ground) return (ActorInterface*)(CollisionInterface*)ground->collision;
    return 0;
}

void AvatarRoamState::AvatarState_v20(int arg) { AvatarModeRoam__ForceOnGround((char*)(AvatarModeRoam*)mode); }
void AvatarRoamState::AvatarState_v27() { AvatarModeRoam__DrawDebug(mode); }

static inline void SetYaw(AvatarModeRoam* mode, int yawMode, float turnRate)
{
    mode->yawMode = yawMode;
    mode->unk_27F0 = turnRate;
}
static inline void SetYaw(AvatarModeRoam* mode, int yawMode, float turnRate, float share, float goal)
{
    mode->yawMode = yawMode;
    mode->unk_27F0 = turnRate;
    mode->goalYaw = goal;
    mode->unk_27E8 = share;
}
static inline void SetSpeed(AvatarModeRoam* mode, int speedMode, float speed)
{
    mode->speedMode = speedMode;
    mode->goalSpeed = speed;
}
// The view direction of the camera as a heading.
static inline float ViewYaw(const CCameraMgr* camera) { return Atan2(-camera->rot.m[6], -camera->rot.m[8]); }

extern "C" {
// Stick handler: moves with the top speed on the surface or in the air.
void AvatarRoamState__OnStick(AvatarRoamState* self, float x, float y)
{
    AvatarModeRoam* mode = self->mode;
    AvatarRoamState__SteerFromStick(self, x, y, AvatarRoamTuning__GetMaxSpeed(&mode->tuning, mode->surface, mode->onGround));
}

// Sets the goal of the mode from the stick. With most cameras the avatar turns to the direction of the stick as seen on the
// screen; with the others x turns it and y moves it forward. Up to NoSpeedThreshold the stick only turns the avatar.
// While moving is set, the avatar turns no more and keeps stickSpeed.
void AvatarRoamState__SteerFromStick(AvatarRoamState* self, float x, float y, float maxSpeed)
{
    CCameraMgr* camera = self->avatar->camera;
    int view = 0;
    if (gWorld->setup->level == LEVEL_D_VINE) y = 0.0f;
    if (!Avatar__AreInputAxesNearZero(x, y) && camera) view = camera->stack.CurrentId();
    if (view == kSpectatorCam && gWorld->setup->level == LEVEL_DRMTWR) y = fabsf(x) * -0.09f;
    if (self->moving) {
        SetYaw(self->mode, 3, 0.0f);
        SetSpeed(self->mode, 0, self->stickSpeed);
    } else if (view == kBanjoCam || view == kSpectatorCam || view == kLinkCam || view == kFollowCam || view == kFixedCam ||
               view == kUserCam || view == kSidePathCam || view == kStickCam) {
        if (!(self->avatar->ts->scriptFlags & 0x1000)) {
            float threshold = self->mode->tuning.form->NoSpeedThreshold;
            float amount = Avatar__GetInputLength(x, y);
            float yaw;
            if (view == kStickCam) {
                StickCamera* stick = (StickCamera*)(Camera*)camera->stack.cur;
                float angle = Avatar__GetInputAngleRadians(x, y);
                yaw = WrapPi(stick->heading + angle);
            } else if (view != kFollowCam && view != kUserCam && view != kSidePathCam) {
                yaw = WrapPi(ViewYaw(camera) + Avatar__GetInputAngleRadians(x, y));
            } else if (view == kSidePathCam || view == kUserCam) {
                // The mode is read before the test for the side path camera, which has another member there.
                if (((UserCamera*)(Camera*)camera->stack.cur)->mode == kUserCamMove ||
                    ((UserCamera*)(Camera*)camera->stack.cur)->mode == kUserCamBehind || view == kSidePathCam)
                    yaw = WrapPi(ViewYaw(camera) + Avatar__GetInputAngleRadians(x, y));
                else if (((UserCamera*)(Camera*)camera->stack.cur)->mode == kUserCamFront)
                    yaw = WrapPi(UserCamera__GetHeading(camera->stack.cur) + Avatar__GetInputAngleRadians(x, y));
                else yaw = 0.0f;
            } else yaw = WrapPi(FollowCamera__GetHeadingRadians(camera->stack.cur) + Avatar__GetInputAngleRadians(x, y));
            if (amount < threshold) {
                SetYaw(self->mode, 0, 0.0f, amount / threshold, yaw);
                SetSpeed(self->mode, 0, 0.0f);
            } else {
                SetYaw(self->mode, 0, 0.0f, 1.0f, yaw);
                if (self->avatar->ts->scriptFlags & 0x8000) SetSpeed(self->mode, 0, 0.0f);
                else SetSpeed(self->mode, 0, maxSpeed * (amount - threshold) / (1.0f - threshold));
            }
        } else {
            self->mode->yawMode = 5;
            SetSpeed(self->mode, 0, 0.0f);
        }
    } else {
        float turnRate = AvatarRoamTuning__GetMaxTurnRate(&self->mode->tuning, self->mode->surface);
        if (fabsf(x) < 0.0001f) x = 0.0f;
        SetYaw(self->mode, 3, -x * turnRate);
        SetSpeed(self->mode, 0, y * maxSpeed);
    }
}
}
