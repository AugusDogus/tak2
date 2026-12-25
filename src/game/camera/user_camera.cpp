// UserCamera, the camera of scripts: start and end, and the placement of eye and look point in each of its modes.
#define OWNS_80102180
#include "game/functions.h"
#include "game/avatar.h"
#include "game/camera.h"
#include "game/engine.h"
#include "game/level.h"
#include "game/query.h"
#include "game/world.h"

// UserCamera::angle and the arguments of its setter: no value.
#define kUserCamUnset -1000.0f

// Bits of UserCamera::swingFlags.
enum {
    kSwingActive = 1,
    kSwingSlowed = 0x100                    // the last 50 degrees go at half the speed
};

// Flag in ts_Actor::scriptFlags of the player during the swing.
enum { kScriptFlagCameraSwing = 0x20000 };

extern "C" {
extern const F32 kPi asm("lbl_80406F68");   // const, unlike the declaration in math/geom.h: the order of the code depends on it
void UserCamera__UpdatePlayer(UserCamera* self);
void UserCamera__UpdateMove(UserCamera* self);
void UserCamera__UpdateChaseFar(UserCamera* self, Mtx44* out);
void UserCamera__UpdateChase(UserCamera* self);
void UserCamera__UpdateBehind(UserCamera* self);
void UserCamera__UpdateSmooth(UserCamera* self);
void UserCamera__StartSmooth(UserCamera* self);
void UserCamera__StartSwing(UserCamera* self);
void UserCamera__UpdateSwing(UserCamera* self);
void UserCamera__StartFront(UserCamera* self);
void UserCamera__UpdateFront(UserCamera* self);
void UserCamera__UpdateReverse(UserCamera* self);
}

// Smoothstep (3t^2 - 2t^3) from a to b.
static inline float Smooth(float a, float b, float t) { return (b - a) * (3.0f - 2.0f * t) * t * t + a; }
static inline Vec3f Smooth(float t, const Vec3f& a, const Vec3f& b)
{
    Vec3f v;
    Self(v).Set(Smooth(a.x, b.x, t), Smooth(a.y, b.y, t), Smooth(a.z, b.z, t));
    return v;
}

// Real length of the frame in seconds.
static inline float FrameSeconds() { return (float)gTime.delta * 0.001f; }

UserCamera::UserCamera()
{
    savedCamera = -1;
    unk_058 = 0.5f;
    distance = 3.0f;
    player = 0;
    mode = kUserCamPlayer;
    behindActor = 0;
    targetActor = 0;
    frontActor = 0;
}

void UserCamera::ComputeMatrix(Mtx44* out)
{
    up.Set(0.0f, 1.0f, 0.0f);
    switch (mode) {
    case kUserCamChaseFar: UserCamera__UpdateChaseFar(this, out); break;
    case kUserCamMove: UserCamera__UpdateMove(this); break;
    case kUserCamChase: UserCamera__UpdateChase(this); break;
    case kUserCamSmooth: UserCamera__UpdateSmooth(this); break;
    case kUserCamBehind: UserCamera__UpdateBehind(this); break;
    case kUserCamSwing: UserCamera__UpdateSwing(this); break;
    case kUserCamFront: UserCamera__UpdateFront(this); break;
    case kUserCamReverse: UserCamera__UpdateReverse(this); break;
    case kUserCamPlayer:
    default: UserCamera__UpdatePlayer(this); break;
    }
    Vec3f* from = &eye;
    CCameraMgr__UpdateShake((char*)gCameraMgr, from);   // advances the shake, but the shaken position is dropped
    Mtx44__LookAt(from, &look, &up, out);
}

extern "C" {

// Heading of the view in radians.
float UserCamera__GetHeading(UserCamera* self)
{
    if (self->mode == kUserCamReverse) {
        Vec3f d;
        d = self->look - self->eye;
        return YawN(d);
    }
    return self->heading * lbl_80406F88;
}

// kUserCamPlayer: looks at a point half a metre above the player from two metres behind it.
void UserCamera__UpdatePlayer(UserCamera* self)
{
    Vec3f* look = &self->look;
    *look = self->player->pos;
    look->y += 0.5f;
    self->eye.Set(0.0f, 0.0f, -2.0f);
    self->eye = self->eye * self->player->rot;
    self->eye += self->look;
}

// kUserCamMove: look point and eye move at their velocities and snap to the goal when it is less than half a metre away.
void UserCamera__UpdateMove(UserCamera* self)
{
    if (self->arrived) return;
    int lookThere = 0, eyeThere = 0;
    if ((self->look - self->wantLook).Length() < 0.5f) {
        self->look = self->wantLook;
        lookThere = 1;
    } else {
        self->look += self->lookVel * gTime.dt;
    }
    if ((self->eye - self->wantEye).Length() < 0.5f) {
        self->eye = self->wantEye;
        eyeThere = 1;
    } else {
        self->eye += self->eyeVel * gTime.dt;
    }
    if (lookThere && eyeThere) self->arrived = 1;
}

// kUserCamChaseFar: looks one metre above the player from 4.5 metres behind and two above. The eye goes half of the way
// per call.
void UserCamera__UpdateChaseFar(UserCamera* self, Mtx44*)
{
    Vec3f old = self->eye;
    Vec3f right, fwd, up;
    self->look = self->player->pos;
    fwd = self->player->rot.Fwd();
    up = self->player->rot.Up();
    right = self->player->rot.Right();
    up *= 2.0f;
    fwd *= -4.5f;
    self->eye = self->look + fwd;
    self->eye = self->eye + up;
    up *= 0.5f;
    AddY(self->look, 1.0f);
    Vec3f d = self->eye - old;
    d *= 0.5f;
    self->eye = old + d;
}

// kUserCamChase: the same from three metres behind; in Chuckin' Chickens from six, looking two metres above the player.
void UserCamera__UpdateChase(UserCamera* self)
{
    Vec3f old = self->eye;
    self->look = self->player->pos;
    Vec3f right, fwd, up;
    fwd = self->player->rot.Fwd();
    up = self->player->rot.Up();
    right = self->player->rot.Right();
    up *= 2.0f;
    fwd *= -3.0f;
    self->eye = self->look + fwd;
    self->eye = self->eye + up;
    up *= 4.0f;
    if (gWorld->setup->level == LEVEL_D_SKEE) {
        self->eye = self->eye + fwd;
        AddY(self->look, 1.0f);
        AddY(self->look, 1.0f);
    } else {
        AddY(self->look, 1.0f);
    }
    Vec3f d = self->eye - old;
    d *= 0.5f;
    self->eye = old + d;
}

// kUserCamBehind: the eye three metres behind the actor and two above, the look point one metre in front and one above.
void UserCamera__UpdateBehind(UserCamera* self)
{
    self->eye = self->behindActor->pos;
    self->look = self->eye;
    Vec3f fwd;
    fwd = self->behindActor->rot.Fwd();
    AddY(self->eye, 2.0f);
    AddY(self->look, 1.0f);
    self->eye += fwd * -3.0f;
    self->look += fwd;
}

// Makes this the camera of its player, in the given UserCameraMode, and remembers the camera to return to. Coming from
// the FollowCamera it goes on from that view. If it is already on it keeps its mode, although the new one is set up.
void UserCamera__Start(UserCamera* self, int mode)
{
    CCameraMgr* camera = self->player->camera;
    if (camera->stack.CurrentId() != kUserCam) {
        int current = camera->stack.CurrentId();
        self->savedCamera = current;
        self->mode = mode;
        self->arrived = 0;
        if (current == kFollowCam) {
            FollowCamera* follow = (FollowCamera*)CameraList__Find(&camera->stack, kFollowCam);
            self->look = follow->focus;
            self->eye = follow->eye;
            Segment unused;                 // takes stack space in the original, never used
            Vec3f d = self->eye - self->look;
            self->angle = Atan2N(d.x, d.z) + kPi;
            self->distance = LenXZ(d);
        }
    } else {
        self->arrived = 0;
    }
    if (mode == kUserCamSmooth) UserCamera__StartSmooth(self);
    else if (mode == kUserCamSwing) UserCamera__StartSwing(self);
    else if (mode == kUserCamFront) UserCamera__StartFront(self);
    camera->SetMode(kUserCam);
}

// Returns to the camera from before, with a blend of one second except after kUserCamFront. After most modes a
// FollowCamera goes on from the view of this one.
void UserCamera__End(UserCamera* self)
{
    CCameraMgr* camera = self->player->camera;
    CCameraMgr__SetBlendTime(camera, 1.0f);
    if (self->mode != kUserCamFront) camera->blending = 1;
    else camera->blending = 0;
    camera->SetMode(self->savedCamera);
    if (self->savedCamera == kFollowCam && self->mode != kUserCamSmooth && self->mode != kUserCamFront) {
        FollowCamera* follow = (FollowCamera*)CameraList__Find(&camera->stack, kFollowCam);
        follow->eye = self->eye;
        follow->focus = self->look;
        follow->targetGrip = self->look;
        follow->targetCentre = self->look;
    }
}

void fn_80103440() {}

// Goal of the eye for kUserCamMove, reached in the blend time of the player's view.
void UserCamera__MoveEyeTo(UserCamera* self, const Vec3f* eye)
{
    CCameraMgr* camera = self->player->camera;
    self->wantEye = *eye;
    if (camera->blendTime < 0.1f) self->eye = self->wantEye;
    else self->eyeVel = (self->wantEye - self->eye) * (1.0f / camera->blendTime);
}

// The same for the look point.
void UserCamera__MoveLookTo(UserCamera* self, const Vec3f* look)
{
    CCameraMgr* camera = self->player->camera;
    self->wantLook = *look;
    if (camera->blendTime < 0.1f) self->look = self->wantLook;
    else self->lookVel = (self->wantLook - self->look) * (1.0f / camera->blendTime);
}

// kUserCamSmooth: eye and look point ease from their start to their goal, each in its own time.
void UserCamera__UpdateSmooth(UserCamera* self)
{
    float t = 1.0f;
    if (Abs(self->eyeDuration) >= 1e-07f) {
        t = (gTime.time - self->eyeStart) / self->eyeDuration;
        float lo = 0.0f, hi = 1.0f;
        if (t < lo) t = lo;
        else if (t > hi) t = hi;
    }
    Vec3f eye;
    eye = Smooth(t, self->eyeFrom, self->eyeTo);
    float u = 1.0f;
    if (Abs(self->lookDuration) >= 1e-07f) {
        u = (gTime.time - self->lookStart) / self->lookDuration;
        float lo = 0.0f, hi = 1.0f;
        if (u < lo) u = lo;
        else if (u > hi) u = hi;
    }
    Vec3f look;
    look = Smooth(u, self->lookFrom, self->lookTo);
    self->eye = eye;
    self->look = look;
}

// Starts an eased move of the eye, in seconds.
void UserCamera__SmoothEyeTo(UserCamera* self, Vec3f eye, float duration)
{
    self->eyeFrom = self->eye;
    self->eyeTo = eye;
    self->eyeDuration = duration;
    self->eyeStart = gTime.time;
}

// Starts an eased move of the look point, in seconds.
void UserCamera__SmoothLookTo(UserCamera* self, Vec3f look, float duration)
{
    self->lookFrom = self->look;
    self->lookTo = look;
    self->lookDuration = duration;
    self->lookStart = gTime.time;
}

Vec3f UserCamera__GetEye(UserCamera* self) { return self->eye; }

Vec3f UserCamera__GetLook(UserCamera* self) { return self->look; }

// Start of kUserCamSmooth: stands still.
void UserCamera__StartSmooth(UserCamera* self)
{
    self->eyeFrom = self->eye;
    self->eyeTo = self->eye;
    self->eyeDuration = -1.0f;
    self->eyeStart = 0.0f;
    self->lookFrom = self->look;
    self->lookTo = self->look;
    self->lookDuration = -1.0f;
    self->lookStart = 0.0f;
}

// Start of kUserCamSwing: the angle from the direction of the view to the heading of the player. If that is less than
// 90 degrees the camera goes the long way round in four seconds, otherwise the short way in two.
void UserCamera__StartSwing(UserCamera* self)
{
    gCameraMgr->blending = 0;
    self->swingFlags = kSwingActive;
    self->swingTime = 4.0f;
    Vec3f focus = self->player->pos;
    AddY(focus, 0.5f);
    Vec3f dir;
    dir = focus - self->eye;
    NormFast(dir);
    float viewYaw = WrapPi(YawN(dir));
    float playerYaw = WrapPi(self->player->yaw);
    self->swingLeft = playerYaw - viewYaw;
    self->swingLeft = WrapPi(self->swingLeft);
    if (Abs(self->swingLeft) < Rad(90.0f)) {
        if (self->swingLeft < 0.0f) self->swingLeft -= Rad(360.0f);
        else self->swingLeft += Rad(360.0f);
    } else {
        self->swingTime *= 0.5f;
    }
    self->swingTotal = self->swingLeft;
    self->player->ts->scriptFlags |= kScriptFlagCameraSwing;
    self->swingStart = self->eye;
}

// kUserCamSwing: the eye goes round the player, 2.5 metres above it. Its distance changes to 2.5 metres during the swing and
// to 5 after it. When the eye touches something, or the game is paused, the swing ends and the eye goes back to its start.
void UserCamera__UpdateSwing(UserCamera* self)
{
    Vec3f eye, d, focus, offset, dir;
    Mat33 turn;
    focus = self->player->pos;
    eye = self->eye;
    self->swingStep = self->swingTotal / (self->swingTime / FrameSeconds());
    float wantDist = self->swingLeft != 0.0f ? 2.5f : 5.0f;
    if (self->swingFlags & kSwingActive) {
        d = eye - focus;
        float dist = LenXZ(d);
        float distStep = 8.0f / (self->swingTime / FrameSeconds());
        if (Abs(dist - wantDist) < distStep) dist = wantDist;
        else if (dist > wantDist) dist -= distStep;
        else dist += distStep;
        if (!(self->swingFlags & kSwingSlowed) && Abs(self->swingLeft) < Rad(50.0f)) {
            self->swingFlags |= kSwingSlowed;
            self->swingStep *= 0.5f;
        }
        if (Abs(self->swingLeft) < Abs(self->swingStep)) {
            self->swingLeft = 0.0f;
            self->player->ts->scriptFlags &= ~kScriptFlagCameraSwing;
        } else {
            self->swingLeft -= self->swingStep;
        }
        focus = self->player->pos;
        AddY(focus, 2.5f);
        dir = self->eye - focus;
        NormFast(dir);
        YawN(dir);                          // not used
        float zero = 0.0f;                  // the code needs this one as a variable
        turn.SetRotY(self->player->yaw);
        offset.Set(zero, 0.0f, -dist);
        offset = offset * turn;
        turn.SetRotY(-self->swingLeft);
        offset = offset * turn;
        self->eye = offset + focus;
        CQuerySphere query;
        SphereShape& sphere = query.sphere;
        sphere.Set(self->eye, 0.25f);
        query.Ignore(0);
        query.excludeMask = kLayer00000020.Plus(kLayer00000080);
        PooledListChunk* contacts = CastQuery(&query);
        self->look = self->player->pos;
        AddY(self->look, 0.5f);
        if (contacts || gTime.mode == Clock::kPaused) {
            self->eye = self->swingStart;
            self->swingLeft = 0.0f;
            self->player->ts->scriptFlags &= ~kScriptFlagCameraSwing;
            return;
        }
    } else {
        self->look = self->player->pos;
        AddY(self->look, 0.5f);
        self->eye.Set(0.0f, 0.0f, -1.5f);
        self->eye = self->eye * self->player->rot;
        self->eye += self->look;
    }
}

// Start of kUserCamFront.
void UserCamera__StartFront(UserCamera* self) { self->angle = 0.0f; }

// kUserCamFront: the eye at the other actor, the look point half a metre above the player. With an angle the look point is
// put at that angle from the eye instead, at the same distance.
void UserCamera__UpdateFront(UserCamera* self)
{
    Vec3f* eye = &self->eye;
    Vec3f* look = &self->look;
    *eye = self->frontActor->pos;
    *look = self->player->pos;
    look->y += 0.5f;
    if (self->angle != kUserCamUnset) {
        Vec3f d;
        d = *eye - *look;
        float dist = d.Length();
        MathUtil__OffsetPointXZByAngle(self->angle, dist, eye, look);
        look->y = self->player->pos.y + 0.5f;
    }
    Camera__TryComputeHeadingBetweenXZPoints(eye, look->x, look->z, &self->heading);
}

void UserCamera__SetFrontActor(UserCamera* self, CActor* actor) { self->frontActor = actor; }

// Angle in degrees, or -1000 for none. The offset, which nothing here reads, is kept if the argument is -1000.
void UserCamera__SetFrontAngleAndOffset(UserCamera* self, float offset, float angle)
{
    self->angle = angle;
    if (offset != kUserCamUnset) self->frontOffset = offset;
}

// kUserCamReverse: looks at the player from four metres behind it and half a metre above.
void UserCamera__UpdateReverse(UserCamera* self)
{
    Vec3f v(0.0f, 0.0f, -4.0f);
    Vec3f* eye = &v;
    CAvatar* player = self->player;
    *eye = *eye * player->rot;
    *eye = *eye + player->pos;
    eye->y += 0.5f;
    self->eye = *eye;
    self->look = self->player->pos;
}

}
