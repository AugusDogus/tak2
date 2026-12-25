// AvatarRoamGoTo, the roam state in which the avatar is thrown to a goal (CAvatar::goal) and steers toward it in the air.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/camera.h"
#include "game/engine.h"
#include "math/geom.h"

#ifndef WHOLE_UNIT
extern template struct FunctorB<AvatarRoamGoTo>;
extern template struct LazyValue<AvatarRoamGoTo, AvatarGoal>;
#endif

AvatarRoamGoTo::AvatarRoamGoTo(CAvatar* avatar, AvatarModeRoam* mode)
    : AvatarRoamState(avatar, mode),
      animalForm(avatar, &inputs),
      onStick(this, &AvatarRoamGoTo::OnStick)
{
}

// Makes the value of this state the goal of the avatar, without a goal to begin with.
void AvatarRoamGoTo::Init()
{
    sentTo.Init(this, &AvatarRoamGoTo::ComputeGoal);
    avatar->goal = &sentTo;
    AvatarGoal none;
    none.kind = AVATAR_GOAL_NONE;
    avatar->goal->Set(&none);
    target = 0;
    inputs.stick = &onStick;
}

static inline void GetGoal(CAvatar* avatar, AvatarGoal* out) { avatar->goal->Get(out); }
static inline void SetGoal(CAvatar* avatar, const AvatarGoal* in) { avatar->goal->Set(in); }

// Starts the animation and uses up the goal.
void AvatarRoamGoTo::Begin()
{
    AvatarGoal to;
    GetGoal(avatar, &to);
    CActor__SetAnimScriptVarInt(avatar, "translationAllowed", 1, 0);
    CActor__SetAnimScriptVarInt(avatar, "rotationAllowed", 1, 0);
    CAvatar__SetInputMap(avatar, &inputs);
    if (to.kind == AVATAR_GOAL_ABOVE_BOTH_2) CAvatar__StartAnimation(avatar, AVATAR_ANIM_IN_AIR_2, 1, 0, 0, 1);
    else CAvatar__StartAnimation(avatar, AVATAR_ANIM_IN_AIR, 1, 0, 0, 1);
    to.kind = AVATAR_GOAL_NONE;
    SetGoal(avatar, &to);
}

void AvatarRoamGoTo::End() { target = 0; }

static inline float TenthX(const Vec3f& v) { return v.x * 0.1f; }
static inline float TenthZ(const Vec3f& v) { return v.z * 0.1f; }

// The stick: moves the goal by up to 0.1 per call along the axes of the avatar, and changes to the FollowCamera with a
// height of 0.5. Does nothing on the ground or when the goal is fixed.
extern "C" void AvatarRoamGoTo__OnStick(AvatarRoamGoTo* self, float x, float y)
{
    if (self->mode->onGround) return;
    if (!self->steerable) return;
    CCameraMgr* view = self->avatar->camera;
    view->SetMode(kFollowCam);
    FollowCamera* camera = (FollowCamera*)CameraStack__Find(&view->stack, kFollowCam);
    FollowCamera__ClearFlags(camera, kFollowUseTargetHeading);
    FollowCamera__SetHeight(camera, 0, 0.5f);

    AddX(self->goal, -x * TenthX(self->avatar->rot.Right()));
    AddZ(self->goal, -x * TenthZ(self->avatar->rot.Right()));
    AddX(self->goal, y * TenthX(self->avatar->rot.Fwd()));
    AddZ(self->goal, y * TenthZ(self->avatar->rot.Fwd()));
}

static inline void SetYawRate(AvatarModeRoam* mode, int yawMode, float rate) { mode->yawMode = yawMode; mode->goalYawRate = rate; }
static inline void NoSpeed(AvatarModeRoam* mode) { mode->speedMode = AVATAR_SPEED_FORWARD; mode->goalSpeed = 0.0f; }

// Hands the heading and the speed for this step to the mode.
void AvatarRoamGoTo::BeginStep(F32 dt)
{
    F32 yaw, speed;
    if (AvatarRoamGoTo__ComputeSteering(this, &yaw, &speed)) {
        mode->SetYaw(AVATAR_YAW_SET, heading, 0.0f, 1.0f);
        mode->SetSpeed(AVATAR_SPEED_WORLD, speed, yaw);
    } else {
        SetYawRate(mode, AVATAR_YAW_RATE_ON_GROUND, 0.0f);
        NoSpeed(mode);
    }
    AvatarModeRoam__BeginStep(mode);
}

void AvatarRoamGoTo::EndStep(F32 dt) { AvatarModeRoam__EndStep(mode, dt); }

// Called when the avatar lands without control, does nothing.
extern "C" void AvatarRoamGoTo__OnLandWithoutControl(AvatarRoamGoTo* self) {}

// On the ground the state ends: in the standard state, or lying down if the player has no control.
void AvatarRoamGoTo::AfterSteps()
{
    AvatarItemUse__AfterSteps((AvatarItemUse*)(char*)&animalForm, 1.0f);
    if (mode->onGround) {
        S32 control;
        avatar->control->Get(&control);
        if (control) {
            AvatarModeRoam__StartStandard(mode);
        } else {
            AvatarRoamGoTo__OnLandWithoutControl(this);
            AvatarModeRoam__StartWallSplat(mode);
        }
    }
    AvatarModeRoam__AfterSteps(mode);
}

// Pickups and ropes do not stop the flight. A floor (normal.y of 0.9 or more) or a wall in the way of the goal does: with
// control the standard state follows. Without it the avatar bounces off the target, and splats on anything else; in the air
// it is turned to face the wall and put 0.01 in front of it.
void AvatarRoamGoTo::Touch(CActor* other, Contact* contact)
{
    if (!IsType(other, kClass_Pickup) && !IsType(other, kClass_Rope)) {
        Vec3f point;
        Vec3f normal;
        int stops = 0;
        if (Contact__GetPlane(contact, &point, &normal)) stops = normal.y > -0.9f;
        if (stops) {
            if (normal.y < 0.9f) {
                Vec3f toGoal = goal - avatar->stepPos;
                SetY(toGoal, 0.0f);
                if (Normalize(toGoal)) {
                    Vec3f wall = normal;
                    SetY(wall, 0.0f);
                    NormFast(wall);
                    stops = Dot(toGoal, wall) < -0.5f;
                }
            }
            if (stops) {
                S32 control;
                avatar->control->Get(&control);
                if (control) {
                    AvatarModeRoam__StartStandard(mode);
                } else if (target == other) {
                    AvatarInteractState__Start(&avatar->interactMode.state, AVATAR_INTERACT_BOUNCE_OFF);
                    NormFast(avatar->vel);
                    avatar->vel *= -1.0f;
                    avatar->vel.y = 2.0f;
                } else {
                    AvatarModeRoam__StartWallSplat(mode);
                    if (!mode->onGround && normal.y < 0.9f) {
                        Vec3f local = MulRows(point - avatar->pos, avatar->rot);
                        avatar->yaw = Atan2(-normal.x, -normal.z);
                        avatar->rot.SetRotY(avatar->yaw);
                        avatar->pos = point - local * avatar->rot;
                        avatar->pos += normal * 0.01f;
                        AvatarSetScriptVarFloat(avatar, "sinWallAngle", __builtin_fabsf(normal.y), 0);
                        CAvatar__StartAnimation(avatar, AVATAR_ANIM_WALL_SPLAT, 1, 0, 0, 1);
                    }
                }
            }
        }
    }
    AvatarModeRoam__Touch(mode, other, contact);
}

// Finds the direction and the speed that bring the avatar over the goal in the time that it still falls. The speed follows
// its goal with SpeedTimeConstant and is limited to speedLimit times TargetSpeedBuffer. Returns 0 if there is no time or no
// direction. Shortly before the end the goal becomes fixed.
extern "C" int AvatarRoamGoTo__ComputeSteering(AvatarRoamGoTo* self, float* yaw, float* speed)
{
    float up = self->avatar->stepVel.y;
    float square = up * up + 2.0f * self->avatar->tuning.Gravity * (self->avatar->stepPos.y - Y(self->goal));
    if (square < 0.0f) return 0;
    float t = (up + sqrtf(square)) / self->avatar->tuning.Gravity;
    if (t <= 2.0f * gTime.dt) return 0;
    if (t <= 20.0f * gTime.dt) self->steerable = 0;
    Vec3f d = self->goal - self->avatar->stepPos;
    SetY(d, 0.0f);
    float dist = d.Length();
    float along;
    if (!IsZero(dist, 1.0f)) {
        d *= 1.0f / dist;
        along = Dot(d, self->avatar->stepVel);
    } else {
        d = self->avatar->vel;
        SetY(d, 0.0f);
        float len = d.Length();
        along = len;
        if (IsZero(len, 1.0f)) return 0;
        d *= 1.0f / len;
    }
    // The way is along * lag + speed * (t - lag).
    float lag = (1.0f - expf(-t / self->mode->tuning.air->SpeedTimeConstant)) * self->mode->tuning.air->SpeedTimeConstant;
    float den = t - lag;
    float num = dist - along * lag;
    if (IsZero(den, num)) return 0;
    *speed = num / den;
    float limit = self->speedLimit * self->mode->tuning.air->TargetSpeedBuffer;
    if (*speed > limit) *speed = limit;
    else if (*speed < -limit) *speed = -limit;
    *yaw = Yaw(d);
    return 1;
}

// Can the avatar reach the goal from here? No if its highest point is less than minDrop above the goal. Yes if the speed
// needed is at most maxSpeed, or if maxSpeed misses the goal by at most tolerance.
extern "C" int AvatarRoamGoTo__CanReach(AvatarRoamGoTo* self, Vec3f* goal, float minDrop, float maxSpeed, float tolerance)
{
    if (minDrop <= 0.0f || maxSpeed <= 0.0f || tolerance < 0.0f) return 0;
    float up = self->avatar->vel.y;
    float drop = self->avatar->pos.y - goal->y + 0.5f * up * up / self->avatar->tuning.Gravity;
    if (drop < minDrop) return 0;
    float t = (up + sqrtf(2.0f * self->avatar->tuning.Gravity * drop)) / self->avatar->tuning.Gravity;
    if (t < 0.0f) return 0;
    Vec3f d(goal->x - self->avatar->pos.x, 0.0f, goal->z - self->avatar->pos.z);
    float dist = d.Length();
    float along;
    if (!IsZero(dist, 1.0f)) {
        d *= 1.0f / dist;
        along = Dot(d, self->avatar->vel);
    } else {
        d.Set(self->avatar->vel.x, 0.0f, self->avatar->vel.z);
        float len = d.Length();
        along = len;
        if (IsZero(len, 1.0f)) return 1;
        d *= 1.0f / len;
    }
    float lag = (1.0f - expf(-t / self->mode->tuning.air->SpeedTimeConstant)) * self->mode->tuning.air->SpeedTimeConstant;
    float den = t - lag;
    float num = dist - along * lag;
    if (!IsZero(den, num) && __builtin_fabsf(num / den) <= maxSpeed) return 1;
    return __builtin_fabsf(maxSpeed * den - num) <= tolerance;
}

// Throws the avatar to the goal, see AvatarGoalKind. Returns 0 if the goal cannot be reached.
extern "C" int AvatarRoamGoTo__Launch(AvatarRoamGoTo* self, AvatarGoal* to)
{
    float up;
    if (to->kind == AVATAR_GOAL_SPEED) {
        up = to->height;
    } else {
        float height = to->height;
        if (to->kind == AVATAR_GOAL_ABOVE_GOAL ||
            ((to->kind == AVATAR_GOAL_ABOVE_BOTH || to->kind == AVATAR_GOAL_ABOVE_BOTH_2) && to->pos.y > self->avatar->pos.y))
            height += to->pos.y - self->avatar->pos.y;
        if (height < 0.0f) return 0;
        up = sqrtf(2.0f * self->avatar->tuning.Gravity * height);
    }
    float square = up * up + 2.0f * self->avatar->tuning.Gravity * (self->avatar->pos.y - to->pos.y);
    if (square < 0.0f) return 0;
    // The time of the flight first, then its inverse.
    float perSecond = (up + sqrtf(square)) / self->avatar->tuning.Gravity;
    if (!IsZero(perSecond, 1.0f)) perSecond = 1.0f / perSecond;
    else perSecond = 0.0f;
    self->avatar->vel.Set(perSecond * (to->pos.x - self->avatar->pos.x), up, perSecond * (to->pos.z - self->avatar->pos.z));
    AvatarRoamGoTo__SetGoal(self, to->pos, 1000.0f);
    self->steerable = to->steerable;
    return 1;
}

// Sets the goal and the speed limit, a multiple of TargetSpeedBuffer (AvatarAirTuning). The avatar turns to the goal if it is
// more than a unit away.
extern "C" void AvatarRoamGoTo__SetGoal(AvatarRoamGoTo* self, const Vec3f& goal, float speedLimit)
{
    self->goal = goal;
    self->speedLimit = speedLimit;
    float dx = goal.x - self->avatar->pos.x;
    float dz = goal.z - self->avatar->pos.z;
    if (dx * dx + dz * dz > 1.0f) self->heading = Atan2(dx, dz);
    else self->heading = self->avatar->yaw;
}

// Computes nothing: the goal is whatever was set last.
extern "C" void AvatarRoamGoTo__ComputeGoal(AvatarRoamGoTo* self) { self->sentTo.valid = 1; }

// What the state saves.
struct GoToRecord {
    Vec3f goal;
    F32 speedLimit;
};

int AvatarRoamGoTo::GetSaveSize() { return sizeof(GoToRecord); }

int AvatarRoamGoTo::Save(void* data, int save)
{
    GoToRecord* record = (GoToRecord*)data;
    if (save) {
        record->goal = goal;
        record->speedLimit = speedLimit;
    } else {
        Begin();
        goal = record->goal;
        speedLimit = record->speedLimit;
    }
    return AvatarRoamGoTo::GetSaveSize();
}
