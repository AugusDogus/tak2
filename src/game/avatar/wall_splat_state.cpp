// The roam state of an avatar that ran into a wall and drops to the ground: it sticks to the wall, is pushed off and gets up.
#define OWNS_801258C4
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/collision.h"
#include "game/entity.h"
#include "game/events.h"
#include "math/geom.h"

extern "C" {
void SetInputMap(CAvatar* avatar, AvatarInputMap* inputs) asm("CAvatar__SetInputMap");
void SetScriptVar(CAvatar* avatar, const char* name, int value, int) asm("CActor__SetAnimScriptVarInt");
void SetRoamForm(AvatarRoamTuning* tuning, AvatarRoamForm* form) asm("AvatarRoamTuning__SetForm");
void SetAirTuning(AvatarRoamTuning* tuning, AvatarAirTuning* air) asm("AvatarRoamTuning__SetAir");
void BeginRoamStep(AvatarModeRoam* mode) asm("AvatarModeRoam__BeginStep");
void AfterRoamSteps(AvatarModeRoam* mode) asm("AvatarModeRoam__AfterSteps");
void TouchRoam(AvatarModeRoam* mode, CActor* other, Contact* contact) asm("AvatarModeRoam__Touch");
}

extern template struct EventFunctor<AvatarRoamWallSplat>;

AvatarRoamWallSplat::AvatarRoamWallSplat(CAvatar* avatar, AvatarModeRoam* mode) : AvatarRoamState(avatar, mode)
{
    AvatarRegisterScriptMethod(this->avatar, onWallSplatFreeze.Set(this, &AvatarRoamWallSplat::WallSplatFreeze),
        "WallSplatFreeze", 0);
    AvatarRegisterScriptMethod(this->avatar, onWallSplatRepel.Set(this, &AvatarRoamWallSplat::WallSplatRepel),
        "WallSplatRepel", 0);
    AvatarRegisterScriptMethod(this->avatar, onBeginProneGetup.Set(this, &AvatarRoamWallSplat::BeginProneGetup),
        "BeginProneGetup", 0);
    AvatarRegisterScriptMethod(this->avatar, onEndProneGetup.Set(this, &AvatarRoamWallSplat::EndProneGetup),
        "EndProneGetup", 0);
}

// gettingUp is 1 while the avatar sticks to the wall, from WallSplatFreeze to WallSplatRepel.
void AvatarRoamWallSplat::Init() { gettingUp = 0; }

void AvatarRoamWallSplat::Begin()
{
    SetScriptVar(avatar, "translationAllowed", 1, 0);
    SetScriptVar(avatar, "rotationAllowed", 1, 0);
    SetInputMap(avatar, &inputs);
    CAvatar__StartAnimation(avatar, 0x200, 0, 0, 0, 1);
    SetRoamForm(&mode->tuning, &mode->tuning.Splayed);
    SetAirTuning(&mode->tuning, &mode->tuning.StandardAir);
}

void AvatarRoamWallSplat::End() { gettingUp = 0; }

void AvatarRoamWallSplat::BeginStep(F32 dt)
{
    float zero = 0.0f;
    AvatarModeRoam* m = mode;
    m->yawMode = 3;
    m->unk_27F0 = zero;
    int speedMode = gettingUp;
    if (speedMode) {
        m = mode;
        speedMode = 6;
    } else {
        m = mode;
        m->goalSpeed = zero;
    }
    m->speedMode = speedMode;
    BeginRoamStep(mode);
}

void AvatarRoamWallSplat::AfterSteps() { AfterRoamSteps(mode); }

// Another wall, met in the air at more than 1 unit per second: turns the avatar to face it, with the touched point of the
// body kept in place, 0.01 off the wall, and starts the wall animation. Pickups and ropes do not count.
void AvatarRoamWallSplat::Touch(CActor* other, Contact* contact)
{
    Vec3f point;
    Vec3f normal;
    if (!IsType(other, kClass_Pickup) && !IsType(other, kClass_Rope) && mode->onGround == 0 &&
        Contact__GetPlane(contact, &point, &normal) && normal.y > -0.9f && normal.y < 0.9f && Dot(normal, avatar->vel) < -1.0f) {
        Vec3f local = avatar->rot * (point - avatar->CActor::pos);
        avatar->yaw = Atan2(-normal.x, -normal.z);
        avatar->rot.SetRotY(avatar->yaw);
        avatar->CActor::pos = point - local * avatar->rot;
        avatar->CActor::pos += normal * 0.01f;
        AvatarSetScriptVarFloat(avatar, "sinWallAngle", Abs(normal.y), 0);
        CAvatar__StartAnimation(avatar, 0x1C00, 1, 0, 0, 1);
    }
    TouchRoam(mode, other, contact);
}

extern "C" {
void WallSplatFreeze(AvatarRoamWallSplat* self)
{
    Vec3f& vel = self->avatar->vel;
    vel.Zero();
    self->gettingUp = 1;
}

// Pushes the avatar back from the wall by the setting WallRepelDeltaSpeed.
void WallSplatRepel(AvatarRoamWallSplat* self)
{
    Vec3f forward;
    forward = self->avatar->rot.Fwd();
    self->avatar->vel -= forward * self->mode->tuning.WallRepelDeltaSpeed;
    self->gettingUp = 0;
}

void BeginProneGetup(AvatarRoamWallSplat* self) {}
}
