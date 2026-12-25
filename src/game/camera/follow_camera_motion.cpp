// Movement of the follow camera: focus, stick control, speed, distance and height settings, and the tests for a free view of the target.
#define OWNS_800F905C
#include "game/functions.h"
#include "game/actor.h"
#include "game/actor_types.h"
#include "game/avatar.h"
#include "game/camera.h"
#include "game/collision.h"
#include "game/level.h"
#include "game/query.h"
#include "game/script.h"
#include "game/simple.h"
#include "game/variables.h"
#include "game/world.h"

// Bits of FollowCamera::flags.
enum FollowCameraFlag {
    kFollowEasing = 0x1,            // FollowCamera__EaseDistance changes the distance
    kFollowGoalHidden = 0x2,        // result of the tests in FollowCamera__FindFreeView
    kFollowPushed = 0x40,           // an obstacle pushed the camera
    kFollowStick = 0x200,           // turned by the stick
    kFollowTurnLeft = 0x2000,       // turns without the stick
    kFollowTurnRight = 0x4000,
    kFollowGoalBlocked = 0x20000,
    kFollowViewBlocked = 0x40000,   // something is between the camera and the target
    kFollowDetour = 0x80000,        // goes to a breadcrumb
    kFollowDetourEnd = 0x100000,
    kFollowHurry = 0x1000000,       // at least 20 fast, FollowCamera__SlowDown does not slow it down
    kFollowHurryHeld = 0x4000000    // sets kFollowHurry until the target moves
};

// Bits of FollowCamera::moveState.
enum { kTargetStands = 4, kTargetMoves = 8 };

// Bit of ts_Actor::scriptFlags of an avatar: the camera looks at CAvatar::camTarget.
enum { kScriptCamTarget = 0x200 };

// Argument `mode` of the setters of distance, height and focal height.
enum FollowSetMode {
    kFollowSet = 0,                 // a locked value stays, the new one is kept for the unlocking
    kFollowSetAndLock = 1,
    kFollowUnlock = 2               // sets the value that was kept, if there is one
};

extern "C" {
extern F32 lbl_80406F8C;            // 180 / pi

void FollowCamera__ClearFlags(FollowCamera* self, unsigned bits);
int FollowCamera__LoadSettings(FollowCamera* self, const char* file);
void Vec3f__ZeroSmallComponents(Vec3f* v);
void FollowCamera__TestView(FollowCamera* self, Vec3f* focus, Vec3f* goal, float dt, int bits);
int FollowCamera__IgnoresHit(FollowCamera* self, CActor* actor, RayHit* hit);
void FollowCamera__SlowDown(FollowCamera* self, int force);
void FollowCamera__RaiseSpeed(FollowCamera* self, float speed);
void FollowCamera__EaseDistance(FollowCamera* self, float dt, int pullIn, Vec3f* goal, Vec3f* focus);
int FollowCamera__FindPushOut(FollowCamera* self, const Vec3f* p, float r, float, Vec3f* out);

Vec3f GetGripPosition(CAvatar* avatar) asm("CAvatar__GetSpinePosition");
}

static inline float Deg(float rad) { return rad * lbl_80406F8C; }

// The heading in radians.
extern "C" float FollowCamera__GetHeadingRadians(FollowCamera* self) { return Rad(self->heading); }

// Computes the point the camera looks at. While a script has set a camera target it goes there with 2 units per second at most.
// `reset` moves the camera's own focus there at once and forgets the breadcrumbs.
extern "C" void FollowCamera__ComputeFocus(FollowCamera* self, Vec3f* out, float dt, int reset)
{
    ts_Actor* ts = self->target->ts;
    Vec3f grip, centre, d;
    Vec3f lift(0.0f, 0.4205f, 0.0f);
    Vec3f vel, goal, step;
    grip = GetGripPosition(self->target);
    centre = *self->target->Actor_v10();
    vel = self->target->vel;
    Vec3f__ZeroSmallComponents(&vel);
    AvatarMode* current = self->target->CurrentMode();
    int mode = self->target->mode;
    self->holding = 0;
    FollowCamera__CheckHolding(self, mode, (char*)current, &self->holding);
    if (vel.x == 0.0f && vel.y == 0.0f && vel.z == 0.0f && !(ts->scriptFlags & kScriptCamTarget)
        && !(mode == AVATAR_MODE_MOUNT && self->holding == 0) && mode != AVATAR_MODE_ROPE && mode != AVATAR_MODE_INTERACT
        && mode != AVATAR_MODE_ZIPLINE && !reset) {
        grip = self->targetGrip;
        centre = self->targetCentre;
    } else {
        self->targetGrip = grip;
        self->targetCentre = centre;
    }
    d = grip - centre;
    if ((ts->scriptFlags & kScriptCamTarget) && !reset) {
        goal = self->target->camTarget + lift;
        goal.y += self->FocalHeight;
        step = goal - self->focus;
        if (step.y > dt * 2.0f) out->y = Y(self->focus) + dt * 2.0f;
        else out->y = Y(self->focus) + step.y;
        if (Abs(step.x) > dt * 2.0f) {
            if (step.x < 0.0f) out->x = self->focus.x - dt * 2.0f;
            else out->x = self->focus.x + dt * 2.0f;
        } else {
            out->x = self->focus.x + step.x;
        }
        if (Abs(step.z) > dt * 2.0f) {
            if (step.z < 0.0f) out->z = Z(self->focus) - dt * 2.0f;
            else out->z = Z(self->focus) + dt * 2.0f;
        } else {
            out->z = Z(self->focus) + step.z;
        }
    } else {
        *out = centre;
        out->y += self->FocalHeight;
    }
    if (reset) {
        self->focus = *self->target->Actor_v10();
        SetY(self->focus, Y(self->focus) + self->FocalHeight);
        F32 yaw = Y(self->angles);
        Camera__TryComputeHeadingBetweenXZPoints(&self->eye, out->x, out->z, &yaw);
        SetY(self->angles, yaw);
        self->freeAngles.y = Rad(Y(self->angles));
        self->lastFocus = self->focus;
        CCameraMgr__StopShake_802152D8((char*)gCameraMgr);
        self->targetGrip = *self->target->Actor_v10();
        self->targetCentre = self->targetGrip;
        memset(lbl_803C60B0, 0, sizeof(lbl_803C60B0));
        self->acceleration = 16.0f;
        self->maxSpeed = 20.0f;
    }
}

static inline int IAbs(int x) { return (int)__builtin_fabs(x); }
static inline float GetAxis(InputDevice* pad, int axis) { if (pad->axesOn) return pad->axes[axis]; return 0.0f; }
static inline int HasBars(CutscenePlayer* cutscene) { int on = 1; if (!cutscene->bottomBar) on = 0; return on; }
static inline void SinCos(float a, float& s, float& c) { s = sinf(a); c = cosf(a); }

// Mtx44 with setters of its own: the code needs sine and cosine to be passed by reference, and Mul inline in SetEuler.
struct EulerMatrix : Mtx44 {
    void SetRotX(float a)
    {
        float s, c;
        SinCos(a, s, c);
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = c; m[1][2] = s; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = -s; m[2][2] = c; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetRotY(float a)
    {
        float s, c;
        SinCos(a, s, c);
        m[0][0] = c; m[0][1] = 0.0f; m[0][2] = -s; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = s; m[2][1] = 0.0f; m[2][2] = c; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetRotZ(float a)
    {
        float s, c;
        SinCos(a, s, c);
        m[0][0] = c; m[0][1] = s; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = -s; m[1][1] = c; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    // Rotation about y, then x, then z.
    void SetEuler(const Vec3f& a)
    {
        EulerMatrix tx;
        EulerMatrix& x = tx;
        EulerMatrix y;
        EulerMatrix z;
        Mtx44 t;
        x.SetRotX(a.x);
        y.SetRotY(a.y);
        z.SetRotZ(a.z);
        t.Mul(x, z);
        Mul(y, t);
    }
};

#define kStickStep ((1.0f - 0.2f) / 20.0f)

// The stick turns the camera around the focus and, while the target stands, raises it. The stick range from 0.2 to 1 gives 20 steps of the
// pitch, which the camera approaches; it stays within 35 degrees. The change of the goal goes to `offset`.
extern "C" void FollowCamera__ApplyStick(FollowCamera* self, Vec3f* focus, float dt, Vec3f* goal)
{
    EulerMatrix rot;
    Vec3f angles;
    Vec3f arm;
    F32 heading;
    self->flags &= ~kFollowStick;
    ZeroVec(self->offset);
    if (self->target->mode == AVATAR_MODE_ROPE) return;
    InputDevice* pad = gInput->GetPlayerDevice(self->target->playerIndex);
    float stickX = GetAxis(pad, PADAXIS_C_X);
    float stickY = GetAxis(pad, PADAXIS_C_Y);
    if (gWorld->setup->level == LEVEL_D_GLIDE && gWorld->GetPlayer(0)->cameraOverridden) stickX = stickY = 0.0f;
    CutscenePlayer* cutscene = gGame->cutscenePlayer;
    // 0x800: a cutscene runs.
    if ((cutscene->flags & 0x800) || HasBars(cutscene)) stickX = stickY = 0.0f;
    float rate;
    if (self->moveState & kTargetStands) rate = 90.0f; else rate = 100.0f;
    Vec3f vel(self->target->vel);
    int canPitch = 1;
    Vec3f__ZeroSmallComponents(&vel);
    if (vel.x != 0.0f || vel.y != 0.0f || vel.z != 0.0f) canPitch = 0;
    if (self->height - self->defaultHeight > 1.0f) canPitch = 0;
    if (self->target->state->AvatarState_v23()) canPitch = 1;
    if (!canPitch) stickY = 0.0f;
    float part = Abs(stickX * stickX * stickX);
    if (part > 1.0f) part = 1.0f;
    float turn = rate * part;
    if (stickX < -0.3f || (self->flags & kFollowTurnLeft)) FollowCamera__Turn(self, focus, -turn, dt);
    else if (stickX > 0.3f || (self->flags & kFollowTurnRight)) FollowCamera__Turn(self, focus, turn, dt);
    else if (vel.x != 0.0f || vel.z != 0.0f || (self->flags & 0xC)) FollowCamera__Turn(self, focus, 0.0f, dt);

    int step = 0;
    arm = *goal - *focus;
    angles.Set(0.0f, Rad(self->turn), 0.0f);
    rot.SetEuler(angles);
    arm = rot.Transform(arm);
    Camera__TryComputeHeadingBetweenXZPoints(&arm, 0.0f, 0.0f, &heading);
    heading *= lbl_80406F88;
    angles.Set(0.0f, -heading, 0.0f);
    rot.SetEuler(angles);
    arm = rot.Transform(arm);

    float a = Abs(stickY);
    if (a >= 0.2f) {
        if (a >= 0.2f)      // the code has this test twice
            do step++; while (step <= 20 && a >= (float)step * kStickStep + 0.2f);
    }
    if (step > 18) step = 25;
    if (stickY < 0.0f) step = -step;
    int current;
    for (current = 0; current <= 20 && Deg(Abs(self->pitch)) >= (float)current * 1.75f; current++) ;
    if (self->pitch < 0.0f) current = -current;
    int diff = step - current;
    self->pitchStep = step;
    int n = IAbs(diff);
    if (n > 1) {
        if (a > 0.2f) {
            self->flags |= kFollowStick;
            float speed = (float)diff * 0.07f;
            self->pitch += dt * speed;
        } else {
            // Back to level.
            float speed = (float)n * 0.07f;
            float d = dt * speed;
            if (Abs(self->pitch) < d) self->pitch = 0.0f;
            else if (self->pitch > 0.0f) self->pitch -= d;
            else if (self->pitch < 0.0f) self->pitch += d;
        }
    }
    if (self->pitch > lbl_80406F88 * 35.0f) self->pitch = lbl_80406F88 * 35.0f;
    if (self->pitch < 0.0f) {
        if (self->pitch < lbl_80406F88 * -35.0f) self->pitch = lbl_80406F88 * -35.0f;
        self->lift = self->pitch / (lbl_80406F88 * -60.0f) * 1.5f;
    }
    angles.Set(self->pitch, 0.0f, 0.0f);
    rot.SetEuler(angles);
    arm = rot.Transform(arm);
    angles.Set(0.0f, heading, 0.0f);
    rot.SetEuler(angles);
    arm = rot.Transform(arm);
    arm += *focus;
    self->offset = arm - *goal;

    if (!(self->flags & kFollowHurryHeld)) self->flags &= ~kFollowHurry;
    if ((self->moveState & kTargetMoves) && self->target->mode != AVATAR_MODE_MOUNT) self->flags &= ~kFollowHurryHeld;
    if (!(self->flags & kFollowStick)) {
        // Key 16 does not exist on a GameCube controller.
        if (pad->IsDown(16) || (self->flags & kFollowHurryHeld)) {
            self->flags |= kFollowHurry | kFollowHurryHeld;
            if (!(self->flags & kFollowEasing)) FollowCamera__RaiseSpeed(self, 20.0f);
        }
    } else {
        if (!(self->flags & kFollowEasing)) FollowCamera__RaiseSpeed(self, 20.0f);
    }
    if ((self->flags & kFollowPushed) && IAbs(step) <= 24) {
        if ((self->flags & (kFollowHurry | kFollowStick)) || self->contactState) FollowCamera__EaseDistance(self, dt, 1, goal, focus);
        else if (self->measuredDistance > self->Distance) FollowCamera__EaseDistance(self, dt, 0, goal, focus);
    } else if (self->measuredDistance > self->Distance) {
        FollowCamera__EaseDistance(self, dt, 0, goal, focus);
    }
}

// Measures the distance between focus and camera.
extern "C" void FollowCamera__MeasureDistance(FollowCamera* self, Vec3f* focus, Vec3f* eye, float)
{
    Vec3f d;
    Vec3f t = *eye - *focus;
    d = t;
    self->measuredDistance = -d.Length();
}

// Puts the camera behind its target at once.
extern "C" void FollowCamera__Reset(FollowCamera* self)
{
    CAvatar* target = self->target;
    if (target == 0) return;
    target->ts->scriptFlags &= ~kScriptCamTarget;
    Vec3f p;
    Vec3f unused;
    Vec3f* focus = &self->focus;
    Vec3f* angles = &self->angles;
    FollowCamera__ComputeFocus(self, &p, 0.0333f, 1);
    *focus = p;
    self->flags &= ~kFollowHurryHeld;
    angles->y = Deg(self->target->yaw);
    FollowCamera__ComputeGoal(self, self->distance, angles->y, self->height, &p, &self->eye, 0.033f, 1);
    self->freeAngles.y = Rad(angles->y);
    self->lastFocus = *focus;
    self->blockedTime = 0.0f;
    CCameraMgr__StopShake_802152D8((char*)gCameraMgr);
    gCameraMgr->blending = 0;
    self->targetGrip = *self->target->Actor_v10();
    memset(lbl_803C60B0, 0, sizeof(lbl_803C60B0));
    self->acceleration = 16.0f;
    self->maxSpeed = 20.0f;
}

extern "C" void FollowCamera__SetFlags(FollowCamera* self, int bits) { self->flags |= bits; }

// Clears flags. Clearing 0x800 sets 0x1000.
extern "C" void FollowCamera__ClearFlags(FollowCamera* self, unsigned bits)
{
    self->flags &= ~bits;
    if (bits & 0x800) self->flags |= 0x1000;
}

static inline void HeadingTo(Vec3f* from, F32* degrees, const Vec3f& to) { Camera__TryComputeHeadingBetweenXZPoints(from, to.x, to.z, degrees); }

// Turns the camera to its target.
extern "C" void FollowCamera__FaceTarget(FollowCamera* self)
{
    Vec3f pos = self->target->CActor::pos;
    F32 heading;
    HeadingTo(&self->eye, &heading, pos);
    self->angles.SetY(Deg(WrapPiN(Rad(heading))));
}

// The settings in a FollowCamera, with those that were read last.
struct FollowSettings {
    char unk_000[0x144];
    F32 distance, height, focalHeight;
    F32 radius;
    F32 loadedDistance, loadedHeight, loadedFocalHeight;    // 0x154
};
OFFSET_CHECK(FollowSettings, loadedDistance, 0x154);

// Reads the distance and the two heights from the settings file; returns 0 if there is none.
extern "C" int FollowCamera__LoadSettings(FollowCamera* self, const char* file)
{
    char* section = "FollowCam";
    CmdCon__RemoveContext(gConsole, section);
    CmdCon__SetContextScriptPath(gConsole, section, (char*)file);
    CConsole__BindFloat(1.0f, gConsole, section, "Distance", &self->Distance, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, section, "FollowHeight", &self->FollowHeight, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, section, "FocalHeight", &self->FocalHeight, 0, 0, -1, 0);
    int found;
    if (CConsole__ExecFile(gConsole, (char*)file)) {
        FollowSettings* settings = (FollowSettings*)self;
        settings->loadedDistance = settings->distance;
        settings->loadedHeight = settings->height;
        settings->loadedFocalHeight = settings->focalHeight;
        CmdCon__RemoveContext(gConsole, section);
        self->distance = self->Distance;
        found = 1;
    } else {
        CmdCon__RemoveContext(gConsole, section);
        found = 0;
    }
    return found;
}

// Loads the settings of the level, or the general ones.
void FollowCamera::Camera_v03()
{
    char file[256];
    GameSetup* setup = ((CWorld*)CWorld__GetInstance())->setup;
    CWorld__GetInstance();
    const char* level = gLevels[setup->level].name;
    strcpy(file, "worlds\\");
    strcat(file, level);
    strcat(file, "\\FollowCam");
    if (!FollowCamera__LoadSettings(this, file)) FollowCamera__LoadSettings(this, "FollowCam");
    noCollide = CSurfaceTable__FindType(gSurfaces, "CamNoCollide", -1);
}

// Sets the components that are nearly 0 to 0.
extern "C" void Vec3f__ZeroSmallComponents(Vec3f* v)
{
    if (Abs(v->x) < 0.03f) v->x = 0.0f;
    if (Abs(v->y) < 0.03f) v->y = 0.0f;
    if (Abs(v->z) < 0.03f) v->z = 0.0f;
}

// Moves the camera towards the goal with its current speed, which grows up to maxSpeed; `goal` becomes the place it reaches in this step.
extern "C" void FollowCamera__MoveToGoal(FollowCamera* self, Vec3f* goal, Vec3f*, float dt, float scale)
{
    AvatarMode* current = self->target->CurrentMode();
    int mode = self->target->mode;
    self->holding = 0;
    FollowCamera__CheckHolding(self, mode, (char*)current, &self->holding);
    Vec3f d, dir, vel;
    d = *goal - self->eye;
    dir = d;
    dir.Normalize();
    vel = self->target->vel;
    float speed = self->targetSpeed;
    float dist = d.Length();
    int onTrampoline = 0;
    if (self->grounded && mode == AVATAR_MODE_ROAM) {
        CSimple* ground = (CSimple*)(CActor*)((AvatarModeRoam*)self->target->CurrentMode())->ground;
        if (ground && IsType(ground, kClass_Simple)) onTrampoline = ground->actorType == ACTOR_TRAMPOLINE;
    }
    if (dist < Abs(self->farDistance) && speed < 0.5f
        && !(self->flags & (kFollowStick | kFollowGoalBlocked | kFollowDetour))
        && !(mode == AVATAR_MODE_MOUNT && self->holding == 0)
        && mode != AVATAR_MODE_ROPE && mode != AVATAR_MODE_INTERACT && mode != AVATAR_MODE_ZIPLINE && self->grounded && !onTrampoline) {
        FollowCamera__SlowDown(self, 1);
    } else if (!(self->moveState & kTargetStands) || (self->flags & kFollowStick)) {
        if (self->speed < self->maxSpeed) self->speed += dt * self->acceleration;
        if (!(mode == AVATAR_MODE_MOUNT && self->holding == 0)) {
            if (speed < 29.0f && self->speed >= 29.0f) self->speed = 29.0f;
            if (self->speed > self->maxSpeed) self->speed = self->maxSpeed;
        } else if (self->flags & (kFollowPushed | kFollowDetour | kFollowDetourEnd)) {
            FollowCamera__SlowDown(self, 1);
            FollowCamera__RaiseSpeed(self, 6.0f);
        } else {
            FollowCamera__RaiseSpeed(self, 35.0f);
        }
    }
    if (speed < self->maxSpeed && Abs(self->measuredDistance) < Abs(self->farDistance) && dir.y < 0.8f)
        speed = self->speed;
    else
        speed = self->speed * 2.0f;
    if (gWorld->setup->level == LEVEL_D_GLIDE && gWorld->GetPlayer(0)->cameraOverridden) speed *= 10.0f;
    speed *= scale * dt;
    if (dist > (dir * speed).Length()) *goal = self->eye + dir * speed;
}

static inline int Cast(CQueryLine& q, RayHit& hit) { return hit.Fill(q.GetRay(), gCollision->Find(&q)); }

// The view is free: clears the bits. With kFollowViewBlocked a detour ends as well.
static inline void ClearBlocked(FollowCamera* self, int bits)
{
    self->flags &= ~bits;
    if (bits & kFollowViewBlocked) {
        self->blockedTime = 0.0f;
        if (self->flags & kFollowDetour) {
            self->flags &= ~kFollowDetour;
            self->flags |= kFollowDetourEnd;
            ZeroVec(self->crumbRaw);
        }
    }
}

// Tests whether the target can be seen from `goal`, with rays to a point near its feet and to two points 0.85 above that, 0.075 to the left and
// to the right. If all three are blocked, sets `bits` in the flags and adds dt to blockedTime, else clears the bits.
extern "C" void FollowCamera__TestView(FollowCamera* self, Vec3f* focus, Vec3f* goal, float dt, int bits)
{
    Vec3f feet;
    Vec3f right;
    Vec3f left;
    Vec3f top;
    CQueryLine q;
    RayHit hit;
    F32 heading;
    gCollision->pool.Rewind();
    q.Ignore(self->target);
    q.GetRay().SetMode(kRayNearest);
    Camera__TryComputeHeadingBetweenXZPoints(focus, goal->x, goal->z, &heading);
    feet = *focus;
    Self(feet).y = focus->y - self->FocalHeight + 0.25f;
    q.GetRay().SetSegment(*goal, feet);
    gCollision->pool.Rewind();
    if (!Cast(q, hit)) {
        ClearBlocked(self, bits);
        return;
    }
    if (FollowCamera__IgnoresHit(self, hit.actor, &hit) == 1) {
        ClearBlocked(self, bits);
        return;
    }
    top = feet;
    top.y += 0.85f;
    MathUtil__OffsetPointXZByAngle(heading + 90.0f, 0.075f, &feet, &left);
    left.y = Self(feet).y + 0.85f;
    q.GetRay().SetSegment(*goal, left);
    gCollision->pool.Rewind();
    if (!Cast(q, hit)) {
        ClearBlocked(self, bits);
        return;
    }
    MathUtil__OffsetPointXZByAngle(heading - 90.0f, 0.075f, &feet, &right);
    right.y = Self(feet).y + 0.85f;
    q.GetRay().SetSegment(*goal, right);
    gCollision->pool.Rewind();
    if (!Cast(q, hit)) {
        ClearBlocked(self, bits);
        return;
    }
    self->flags |= bits;
    self->blockedTime += dt;
}

// Sets the distance (negative, 0 for the default), which the camera approaches with `rate` units per second. mode: FollowSetMode.
extern "C" void FollowCamera__SetDistance(FollowCamera* self, int mode, float distance, float rate)
{
    if (Abs(distance) < 1e-7f) distance = self->defaultDistance;
    switch (mode) {
    case kFollowSet:
        if (self->distanceLocked) {
            self->distanceSaved = 1;
            self->savedDistance = distance;
            self->reach = sqrtf(distance * distance + self->height * self->height);
            if (self->reach < 3.5f) self->reach = 3.5f;
            return;
        }
        break;
    case kFollowSetAndLock:
        self->distanceLocked = 1;
        break;
    case kFollowUnlock:
        if (self->distanceSaved) {
            distance = self->savedDistance;
            self->distanceSaved = 0;
        }
        self->distanceLocked = 0;
        break;
    }
    self->distanceRate = rate;
    self->easedDistance = self->distance;
    self->distanceEasing = 1;
    self->nearDistance = distance + 0.7f;
    self->distance = distance;
    self->farDistance = distance + -0.3f;
    self->reach = sqrtf(distance * distance + self->height * self->height);
    if (self->reach < 3.5f) self->reach = 3.5f;
}

// Sets the height, 0 for the default. mode: FollowSetMode.
extern "C" void FollowCamera__SetHeight(FollowCamera* self, int mode, float height)
{
    if (Abs(height) < 1e-7f) height = self->defaultHeight;
    switch (mode) {
    case kFollowSet:
        if (self->heightLocked) {
            self->heightSaved = 1;
            self->savedHeight = height;
            self->reach = sqrtf(height * height + self->distance * self->distance);
            if (self->reach < 3.5f) self->reach = 3.5f;
            return;
        }
        break;
    case kFollowSetAndLock:
        self->heightLocked = 1;
        break;
    case kFollowUnlock:
        if (self->heightSaved) {
            height = self->savedHeight;
            self->heightSaved = 0;
        }
        self->heightLocked = 0;
        break;
    }
    self->height = height;
    self->reach = sqrtf(height * height + self->distance * self->distance);
    if (self->reach < 3.5f) self->reach = 3.5f;
}

// Sets the height of the focus above the target, 0 for the default. mode: FollowSetMode.
extern "C" void FollowCamera__SetFocalHeight(FollowCamera* self, int mode, float height)
{
    if (Abs(height) < 1e-7f) height = self->defaultFocalHeight;
    switch (mode) {
    case kFollowSet:
        if (self->focalHeightLocked) {
            self->savedFocalHeight = height;
            self->focalHeightSaved = 1;
            return;
        }
        break;
    case kFollowSetAndLock:
        self->focalHeightLocked = mode;
        break;
    case kFollowUnlock:
        if (self->focalHeightSaved) {
            height = self->savedFocalHeight;
            self->focalHeightSaved = 0;
        }
        self->focalHeightLocked = 0;
        break;
    }
    self->FocalHeight = height;
}

extern "C" int fn_800FE9A8(FollowCamera*) { return 0; }

// Takes the place of the target as the last one seen.
extern "C" void FollowCamera__ResetTargetPoints(FollowCamera* self)
{
    Vec3f* grip = &self->targetGrip;
    *grip = self->target->CActor::pos;
    grip->y = grip->y + self->FocalHeight;
    self->targetCentre = self->target->CActor::pos;
}

// Whether the camera passes through an entity: ropes and bridges, hidden actors, bugs, feathers and other small things.
extern "C" int FollowCamera__IgnoresContact(FollowCamera* self, CStageEntity* entity, int)
{
    if (!entity) return 0;
    if (IsType(entity, kClass_Rope) || IsType(entity, kClass_Zipline) || IsType(entity, kClass_SuspensionBridge)) return 1;
    if (((CActor*)entity)->ts->flags & 1) return 1;
    if (IsType(entity, kClass_Simple)) {
        switch (((CSimple*)entity)->actorType) {
        case ACTOR_MUMMY:
        case ACTOR_NEEDLZ:
        case ACTOR_PINZ:
        case ACTOR_ALCMY_A_PURPLE_GRUB:
        case ACTOR_ALCMY_A_PURPLE_FLY:
        case ACTOR_ALCMY_A_PURPLE_DRAGONFLY:
        case ACTOR_ALCMY_A_BLUE_BEETLE:
        case ACTOR_ALCMY_A_BLUE_BUTTERFLY:
        case ACTOR_ALCMY_A_GREEN_FLY:
        case ACTOR_ALCMY_A_YELLOW_DRAGONFLY:
        case ACTOR_ALCMY_A_RED_BUTTERFLY:
        case ACTOR_ALCMY_A_DREAM_SLUG:
        case ACTOR_ALCMY_A_DREAM_SLUGBIG:
        case ACTOR_ALCMY_A_DREAM_FLY:
        case ACTOR_FEATHER:
        case ACTOR_PURPLEFEATHER:
        case ACTOR_BLUEFEATHER:
        case ACTOR_YELLOWFEATHER:
        case ACTOR_TIKI:
        case ACTOR_MAGIC_SPHERE:
        case ACTOR_RIFT_PIECE:
        case ACTOR_DINKYGOOD:
        case ACTOR_DINKYBAD:
        case ACTOR_TRIGGER_VOLUME:
            return 1;
        }
    }
    return 0;
}

// Whether a hit does not block the view: the surface "CamNoCollide", ropes and bridges, hidden actors, small things and some
// creatures. For a target on a mount for which AvatarModeMount__IsCatapult is not 0 only simple actors block the view. When the surface is not
// known yet it is looked up, but not compared with this hit.
extern "C" int FollowCamera__IgnoresHit(FollowCamera* self, CActor* actor, RayHit* hit)
{
    S32 surface = self->noCollide;
    if (surface != -1) {
        if (hit->surface == surface) return 1;
    } else {
        self->noCollide = CSurfaceTable__FindType(gSurfaces, "CamNoCollide", -1);
    }
    if (actor == 0) return 0;
    if (IsType(actor, kClass_Rope) || IsType(actor, kClass_Zipline) || IsType(actor, kClass_SuspensionBridge)) return 1;
    if (actor->ts->flags & 1) return 1;
    if (IsType(actor, kClass_Simple)) {
        switch (((CSimple*)actor)->actorType) {
        case ACTOR_TRAMPOLINE:
        case 15:
        case ACTOR_BEAR:
        case ACTOR_MUMMY:
        case ACTOR_NEEDLZ:
        case ACTOR_PINZ:
        case ACTOR_RHINO:
        case ACTOR_SHEEP:
        case ACTOR_NIGHTMAREANGLER:
        case ACTOR_NIGHTMAREPUFFER:
        case ACTOR_ALCMY_A_PURPLE_GRUB:
        case ACTOR_ALCMY_A_PURPLE_FLY:
        case ACTOR_ALCMY_A_PURPLE_DRAGONFLY:
        case ACTOR_ALCMY_A_BLUE_BEETLE:
        case ACTOR_ALCMY_A_BLUE_BUTTERFLY:
        case ACTOR_ALCMY_A_GREEN_FLY:
        case ACTOR_ALCMY_A_YELLOW_DRAGONFLY:
        case ACTOR_ALCMY_A_RED_BUTTERFLY:
        case ACTOR_ALCMY_A_DREAM_SLUG:
        case ACTOR_ALCMY_A_DREAM_SLUGBIG:
        case ACTOR_ALCMY_A_DREAM_FLY:
        case ACTOR_FEATHER:
        case ACTOR_PURPLEFEATHER:
        case ACTOR_BLUEFEATHER:
        case ACTOR_YELLOWFEATHER:
        case ACTOR_TIKI:
        case ACTOR_MAGIC_SPHERE:
        case ACTOR_BOLAHEAD:
        case ACTOR_RIFT_PIECE:
        case ACTOR_DINKYGOOD:
        case ACTOR_DINKYBAD:
        case ACTOR_MINI_DREAM_MANA:
        case ACTOR_TRIGGER_VOLUME:
        case ACTOR_SPAWN_DROPPER:
        case ACTOR_SPAWN_GENERATOR:
        case ACTOR_SPAWN_GENERATOR_EXP:
        case ACTOR_POWERCANNON:
            return 1;
        }
    } else {
        CAvatar* target = self->target;
        AvatarMode* current = target->CurrentMode();
        if (target->mode == AVATAR_MODE_MOUNT && AvatarModeMount__IsCatapult((char*)current) != 0) return 1;
    }
    return 0;
}

// Slows the camera down to 1.5, without `force` only while it is nearer than 3.75.
extern "C" void FollowCamera__SlowDown(FollowCamera* self, int force)
{
    if (!(self->measuredDistance > -3.75f) && force != 1) return;
    if (self->flags & kFollowHurry) return;
    self->speed = 1.5f;
}

// Makes the camera at least this fast.
extern "C" void FollowCamera__RaiseSpeed(FollowCamera* self, float speed)
{
    if (self->speed < speed) self->speed = speed;
}

// Rate for a camera that is nearer than the distance d: 1.6 times the part of d that is left.
static inline float EaseRate(float measured, float d) { return Abs((Abs(d) - Abs(measured - d)) / d) * 1.6f; }

// Changes the distance by one step: in to 0.8 when obstacles leave no room, or else back out to the setting, unless something
// is in the way.
extern "C" void FollowCamera__EaseDistance(FollowCamera* self, float dt, int pullIn, Vec3f* goal, Vec3f* focus)
{
    float rate;
    if (pullIn) {
        if (self->distance < -0.8f) {
            FollowCamera__SlowDown(self, 1);
            if (self->measuredDistance > self->Distance * 0.75f) {
                rate = EaseRate(self->measuredDistance, self->Distance);
                if (rate < 0.5f) rate = 0.5f;
                else if (rate > 1.6f) rate = 1.6f;
                FollowCamera__RaiseSpeed(self, 2.0f);
            } else {
                rate = 1.6f;
                FollowCamera__RaiseSpeed(self, 6.0f);
            }
            self->flags |= kFollowEasing;
            if (self->measuredDistance > self->distance) self->distance = self->measuredDistance;
            self->distance += rate * dt;
            if (self->distance > -0.8f) self->distance = -0.8f;
        } else {
            self->flags &= ~kFollowEasing;
        }
    } else {
        if (self->distance > self->Distance) {
            if (self->moveState & kTargetMoves) {
                self->distance = self->Distance;
                self->nearDistance = self->distance + 0.7f;
                self->farDistance = self->distance + -0.3f;
                self->flags &= ~kFollowEasing;
                return;
            }
            if (self->measuredDistance > self->Distance * 0.6f) {
                rate = EaseRate(self->measuredDistance, self->Distance);
                if (rate < 1.0f) rate = 1.0f;
                else if (rate > 1.6f) rate = 1.6f;
            } else {
                rate = 1.6f;
                FollowCamera__RaiseSpeed(self, 29.0f);
            }
            Vec3f p(*goal);
            Vec3f to;
            Vec3f push;
            F32 heading;
            float step = rate * dt;
            step = -step;
            Camera__TryComputeHeadingBetweenXZPoints(goal, focus->x, focus->z, &heading);
            MathUtil__OffsetPointXZByAngle(heading, step, &p, &to);
            to.y = goal->y;
            if (FollowCamera__FindPushOut(self, &to, self->radius, 4.0f, &push) == 1) return;
            self->flags &= ~kFollowEasing;
            self->distance += step;
            if (self->distance < self->Distance) self->distance = self->Distance;
        } else {
            self->flags &= ~kFollowEasing;
        }
    }
    self->nearDistance = self->distance + 0.7f;
    self->farDistance = self->distance + -0.3f;
}

// Whether the camera can see the target from the point at this heading (degrees) and distance from the focus.
#define TRY_PLACE(degrees, dist)                                    \
    MathUtil__OffsetPointXZByAngle(degrees, dist, focus, goal);     \
    FollowCamera__TestView(self, &pos, goal, 0.0f, kFollowGoalHidden);         \
    if (!(self->flags & kFollowGoalHidden)) return;

// Looks for a place for the camera from which the target can be seen: in the present direction, behind the target, then around it.
extern "C" void FollowCamera__FindFreeView(FollowCamera* self, Vec3f* focus, Vec3f* goal)
{
    Vec3f pos;
    pos = *self->target->Actor_v10();
    AddY(pos, self->FocalHeight);
    float y = Y(pos);
    float behind = Deg(self->target->yaw);
    float height;
    if (self->target->cameraOverridden) height = y + 0.25f; else height = y + self->height;
    goal->y = height;
    float dist = Abs(self->Distance * 0.7f);
    F32 heading;
    self->flags &= ~kFollowHurryHeld;
    if (Camera__TryComputeHeadingBetweenXZPoints(&self->eye, pos.x, Z(pos), &heading) == 1) {
        TRY_PLACE(heading, -dist)
        TRY_PLACE(heading, -dist * 0.7f)
        TRY_PLACE(heading, -dist * 0.5f)
    }
    TRY_PLACE(behind, -dist)
    TRY_PLACE(behind, -dist * 0.7f)
    TRY_PLACE(behind, -dist * 0.5f)
    TRY_PLACE(behind + 45.0f, -dist)
    TRY_PLACE(behind - 45.0f, -dist)
    TRY_PLACE(behind, dist)
    TRY_PLACE(behind + 90.0f, dist)
    TRY_PLACE(behind - 90.0f, dist)
    TRY_PLACE(behind + 45.0f, dist)
    TRY_PLACE(behind - 45.0f, dist)
    MathUtil__OffsetPointXZByAngle(heading, -0.5f, focus, goal);
    self->flags &= ~kFollowGoalHidden;
}
