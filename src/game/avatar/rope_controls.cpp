// The controls of an avatar on a rope: climbing, turning around the rope, and swinging.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/devices.h"
#include "game/level.h"
#include "game/sound.h"
#include "game/world.h"
#include "math/geom.h"
#include "game/inline/avatar_helpers.h"

extern "C" {
// Constants here: as the variables of math/geom.h they are loaded again after each call.
extern Mat33 kQuarterTurnY;     // rotation by 90 degrees about y
}

// What the B button starts.
enum { ANIM_ROPE_B = 0xC08 };

static inline float DotXZ(const Vec3f& a, const Vec3f& b) { return a.x * b.x + a.z * b.z; }
static inline const Vec3f& Force(RopeChain& chain, int i) { return chain.nodes[i].force; }

void AvatarRopeState::Touch(CActor* other, Contact* contact) {}

// The avatar does not collide with its rope.
ActorInterface* AvatarRopeState::GetIgnoredInterface()
{
    CRope* rope = mode->rope;
    if (!rope) return 0;
    return rope->collision;
}

// The A button: jumps off. AvatarRopeState::BeginStep starts the animation for it; there is no climbing from now on.
void AvatarRopeState::JumpOff() { jumpingOff = 1; }

// The X button: stops climbing and starts to swing, on a rope that allows it.
void AvatarRopeState::StartSwing()
{
    CRope* rope = mode->rope;
    if (rope && rope->pump) swinging = 1;
}

// The B button.
void AvatarRopeState::OnButtonB() { CAvatar__StartAnimation(avatar, ANIM_ROPE_B, 1, 0, 0, 1); }

// Handlers that AvatarRopeState::Init does not install.
void AvatarRopeState::UnusedHandlerA() {}
void AvatarRopeState::UnusedHandlerB() {}

// Swings the rope: a force on the node that the avatar holds, along its heading and in the direction in which the node
// already moves. It gets weaker as the rope swings out and ends at 25 degrees from the vertical. The part of the swing to
// the side is damped. A rope with a target is swung towards the target if the avatar about faces it.
void AvatarRopeState__Swing(AvatarRopeState* self)
{
    if (!self->swinging) return;
    Vec3f hang = self->mode->rope->chain.Pos(0) - self->mode->rope->chain.Pos(self->mode->segment);
    float angle = Atan2N(LenXZ(hang), Y(hang));
    float limit = kDegToRad * 25.0f;
    if (!(angle >= limit)) {
        float power = (1.0f - angle / limit) * 160.0f;
        Vec3f vel = self->mode->rope->chain.Vel(self->mode->segment);
        float heading;
        if (self->mode->rope->hasSwingTarget) {
            heading = __builtin_fabsf(self->avatar->yaw - self->mode->rope->targetHeading);
            if (heading > kHalfPi * 3.0f) heading = kTwoPi - heading;
            else if (heading > kPi) heading = heading - kPi;
            else if (heading > kHalfPi) heading = kPi - heading;
            if (!(heading < self->mode->RopeTargetSnapAngle)) heading = self->avatar->yaw;
            else heading = self->mode->rope->targetHeading;
        } else {
            float stickX, stickY;
            CAvatar__GetStick(self->avatar, &stickX, &stickY);
            if (gWorld->setup->level == LEVEL_D_VINE) heading = stickX * kHalfPi;
            else heading = self->avatar->yaw;
        }
        float s = sinf(heading);
        float c = cosf(heading);
        Vec3f dir;
        dir.x = s;
        SetY(dir, 0.0f);
        dir.z = c;
        Vec3f push = dir * power;
        if (!(Dot(push, vel) >= 0.0f)) push *= -1.0f;
        Vec3f side = dir * kQuarterTurnY;
        side *= DotXZ(side, vel) * 0.8f;
        push -= side;
        push += Force(self->mode->rope->chain, self->mode->segment);
        self->mode->rope->chain.SetForce(self->mode->segment, push);
    }
}

static inline void StopClimbing(AvatarRopeState* self)
{
    if (self->gear != ROPE_GEAR_IDLE && self->sound) Sound__StopHandle(&self->sound);
    self->gear = ROPE_GEAR_IDLE;
    if (self->mode->rope->slippery) self->mode->speed = -self->mode->RopeSlipperySlipRate;
    else self->mode->speed = 0.0f;
}

// Stick handler: x turns the avatar around the rope, y climbs, each beyond a dead zone of 0.2. Climbing up is three
// times as fast in the vine level. A slippery rope has its own rates, and the avatar always slips down on it.
void AvatarRopeState::Climb(float x, float y)
{
    if (x < -0.2f || !(x <= 0.2f)) mode->headingRate = -x * mode->RopeMaxHeadingRate;
    else mode->headingRate = 0.0f;
    if (!jumpingOff && !swinging) {
        if (!(y <= 0.2f)) {
            if (gear != ROPE_GEAR_UP && sound) Sound__StopHandle(&sound);
            gear = ROPE_GEAR_UP;
            if (mode->rope->slippery)
                mode->speed = ((y - 0.2f) * mode->RopeSlipperyMaxAscentRate -
                                     (1.0f - y) * mode->RopeSlipperySlipRate) * 1.25f;
            else if (gWorld->setup->level == LEVEL_D_VINE) {
                float fast = (y - 0.2f) * 3.0f;
                mode->speed = mode->RopeMaxAscentRate * fast * 1.25f;
            } else
                mode->speed = mode->RopeMaxAscentRate * (y - 0.2f) * 1.25f;
        } else if (!(y >= -0.2f)) {
            if (gear != ROPE_GEAR_DOWN && !sound)
                Sfx__Play3D("slippery_rope", avatar, 1.0f, 0.0f, &sound);
            gear = ROPE_GEAR_DOWN;
            if (mode->rope->slippery)
                mode->speed = ((y + 0.2f) * mode->RopeSlipperyMaxDescentRate -
                                     (y + 1.0f) * mode->RopeSlipperySlipRate) * 1.25f;
            else
                mode->speed = mode->RopeMaxDescentRate * (y + 0.2f) * 1.25f;
        } else {
            StopClimbing(this);
        }
    } else {
        StopClimbing(this);
    }
}

// Stops the sound of climbing down.
void AvatarRopeState__StopSound(AvatarRopeState* self) { if (self->sound) Sound__StopHandle(&self->sound); }
