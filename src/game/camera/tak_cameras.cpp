// The game's versions of the free, tether, first person and banjo camera, and the SpectatorCamera.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/camera.h"
#include "game/engine.h"
#include "game/level.h"
#include "game/query.h"
#include "game/world.h"

// ---- Free and tether camera ----

TakFreeCamera::TakFreeCamera() { target = 0; }

// Starts 2 m from the target along the z axis and 1 m above it.
void TakFreeCamera::OnActivate()
{
    if (!target) return;
    eye = target->pos;
    SetZ(eye, Z(eye) - 2.0f);
    AddY(eye, 1.0f);
}

// The functions named Dropped are not in retail: its linker dropped what nothing calls, but kept the constants. The code is a guess.
#ifdef WHOLE_UNIT
extern "C" void TakFreeCamera__Dropped(TakFreeCamera* self) { self->eye = self->target->pos + Vec3f(0.0f, 0.5f, 0.0f); }
#endif

void TakFreeCamera::ComputeMatrix(Mtx44* out) { FreeCamera::ComputeMatrix(out); }

// Starts behind the target.
void TakTetherCamera::OnActivate() { TetherCamera__PlaceBeside(this, 3); }

// ---- First person camera ----

TakFirstPersonCamera::TakFirstPersonCamera()
{
    player = 0;
    yaw = 0.0f;
}

// The stick turns the view, and the player with it. The speed is the square of the deflection, at most 1 rad/s.
void TakFirstPersonCamera::ComputeMatrix(Mtx44* out)
{
    InputDevice* device = gInput->GetPlayerDevice(player->playerIndex);
    float heading = player->yaw;
    float dt = gTime.dt;
    float pitch = -device->GetAxis(PADAXIS_STICK_Y);
    pitch = pitch * (Abs(pitch) * dt);
    float turn = -device->GetAxis(PADAXIS_STICK_X);
    turn = turn * (Abs(turn) * dt);
    player->yaw = heading + turn;
    FirstPersonCamera__Turn(this, turn);
    FirstPersonCamera__Tilt(this, pitch);
    FirstPersonCamera::ComputeMatrix(out);
}

// Starts at the neck of the player, in the direction the player faces.
void TakFirstPersonCamera::OnActivate()
{
    eye = TakFirstPersonCamera__GetEyePos(this);
    dir = player->rot.Fwd();
    yaw = player->yaw;
}

// Half a metre above the neck of the player.
extern "C" Vec3f TakFirstPersonCamera__GetEyePos(TakFirstPersonCamera* self)
{
    U8 neck;
    CActor__FindBoneId(self->player, "neck", &neck);
    Vec3f offset(0.0f, 0.5f, 0.0f);
    Vec3f r = CActor__GetBoneStartPosOffset(self->player, neck, offset);
    return r;
}

#ifdef WHOLE_UNIT
extern "C" void TakFirstPersonCamera__Dropped(TakFirstPersonCamera* self, Mtx44* out)
{
    Vec3f at(self->eye + self->dir);
    Vec3f up(0.0f, 1.0f, 0.0f);
    Mtx44__LookAt(&self->eye, &at, &up, out);
}
#endif

// Free flight with the first controller: the stick turns the view, the C stick moves the eye along it, at most 4 m/s.
// Nothing calls it.
extern "C" void FirstPersonCamera__FlyWithPad(FirstPersonCamera* self, Mtx44* out)
{
    float dt = gTime.dt;
    InputDevice* device = gInput->GetPlayerDevice(0);
    float x = device->GetAxis(PADAXIS_STICK_X);
    float y = device->GetAxis(PADAXIS_STICK_Y);
    float move = device->GetAxis(PADAXIS_C_Y);
    Mat33 rot;
    rot.Ref().SetRotY(-x * dt);
    rot.Ref().RotateX(y * dt);
    self->dir = self->dir * rot;
    float speed = dt * 4.0f;
    self->eye += self->dir * (move * speed);
    Vec3f at(self->eye + self->dir);
    Vec3f up(0.0f, 1.0f, 0.0f);
    Mtx44__LookAt(&self->eye, &at, &up, out);
}

// ---- Banjo camera ----

TakBanjoCamera::TakBanjoCamera()
{
    fixedDirection = 0;
    unk_14C = 0;
    unk_150 = 0;
    closeMode = 0;
    toggleMode = 0;
    unk_160 = 0.0f;
    unk_164 = 0.0f;
    unk_168 = 5.0f;
    unk_17C = 0.0f;
    stillTime = 0.0f;
    seated = 1;
    BanjoCamera__SetFollow(this, 0.5f);
}

// Turns the camera around the target, unless TakBanjoCamera__SetFixedDirection has fixed its direction.
extern "C" void TakBanjoCamera__Spin(TakBanjoCamera* self, float spin, float decay)
{
    if (self->fixedDirection == 0) BanjoCamera__SetSpin(self, spin, decay);
}

#ifdef WHOLE_UNIT
extern "C" void TakBanjoCamera__Dropped1(TakBanjoCamera* self)
{
    BanjoCamera__SetLeadDistance(self, 0.0f);
    BanjoCamera__SetFollow(self, 0.5f);
}
#endif

// Moves the eye around the target to a heading, in radians.
extern "C" void TakBanjoCamera__SetHeading(TakBanjoCamera* self, float heading)
{
    Vec3f d = self->eye;
    d -= *self->target->GetPosition();
    Mtx33 m;
    m.SetRotY(heading - Yaw(d));
    d = d * m;
    self->eye = *self->target->GetPosition();
    self->eye += d;
}

// With 1 the eye takes over all of the target's movement and cannot be turned, with 0 half of it.
extern "C" void TakBanjoCamera__SetFixedDirection(TakBanjoCamera* self, int fixed)
{
    if (fixed == self->fixedDirection) return;
    self->fixedDirection = fixed;
    if (fixed) BanjoCamera__SetFollow(self, 1.0f);
    else BanjoCamera__SetFollow(self, 0.5f);
}

#ifdef WHOLE_UNIT
extern "C" void TakBanjoCamera__Dropped2(TakBanjoCamera* self)
{
    BanjoCamera__SetLeadDistance(self, 0.0f);
    BanjoCamera__SetFollow(self, 0.5f);
    BanjoCamera__SetDistance(self, 3.0f);
    BanjoCamera__SetHeight(self, 1.0f);
}
extern "C" void TakBanjoCamera__Dropped3(TakBanjoCamera* self) { BanjoCamera__SetFollow(self, 0.5f); }
#endif

// Switches closeMode: twice the distance, no lead, and a fixed view from the +z side. 0 restores the distances from before.
extern "C" void TakBanjoCamera__SetCloseMode(TakBanjoCamera* self, int close)
{
    if (close == self->closeMode) return;
    if (close == 0) {
        BanjoCamera__SetDistance(self, self->savedDistance);
        BanjoCamera__SetLeadDistance(self, self->savedLeadDistance);
        BanjoCamera__SetFollow(self, 0.5f);
        self->Start(0);
        TakBanjoCamera__SetFixedDirection(self, 0);
        self->closeMode = close;
    } else {
        float distance = gPlatCamDistance + gPlatCamDistance;
        self->savedLeadDistance = BanjoCamera__SetLeadDistance(self, 0.0f);
        self->savedDistance = BanjoCamera__SetDistance(self, distance);
        BanjoCamera__SetFollow(self, 1.0f);
        self->Start(0);
        TakBanjoCamera__SetHeading(self, 0.0f);
        TakBanjoCamera__SetFixedDirection(self, 1);
        self->closeMode = 1;
    }
}

extern "C" void TakBanjoCamera__ToggleCloseMode(TakBanjoCamera* self) { TakBanjoCamera__SetCloseMode(self, self->closeMode ^ 1); }

// Sets the target and the height at which the camera starts. The distance is not used.
extern "C" void TakBanjoCamera__SetTarget(TakBanjoCamera* self, CActor* target, float distance, float height)
{
    self->startHeight = height;
    BanjoCamera__SetTarget(self, target, distance, height);
}

void TakBanjoCamera::HandleEvent(int, void*, CActor*) {}

void TakBanjoCamera::Start(Vec3f* start)
{
    height = startHeight;
    BanjoCamera::Start(start);
}

// The C stick raises and turns the camera. It swings behind the target when something is within 1 m behind the eye, and once
// when the target has stood still for more than 2 seconds.
void TakBanjoCamera::ComputeMatrix(Mtx44* out)
{
    if (toggleMode) {
        TakBanjoCamera__ToggleCloseMode(this);
        toggleMode = 0;
    }
    InputDevice* device = gInput->GetPlayerDevice(((CAvatar*)(CActor*)target)->playerIndex);
    float x = device->GetAxis(PADAXIS_C_X);
    float y = device->GetAxis(PADAXIS_C_Y);
    float dt = gTime.dt;
    float rise = y * dt * 2.0f;
    height += rise;
    BanjoCamera__SetHeight(this, height + rise);     // the step counts twice
    dt *= 10.0f;
    float turn = x * dt;
    if (turn != 0.0f) TakBanjoCamera__Spin(this, turn, 3.0f);
    BanjoCamera::ComputeMatrix(out);
    CQueryLine q;
    q.includeMask = kLayerWorld;
    RayShape& ray = q.ray;
    ray.Set(eye, Unit(eye - look));
    ray.SetMode(kRayAny);
    CCollisionMgr* collision = gCollision;    // not CastQuery, which orders the loads in another way
    collision->pool.Rewind();
    if (collision->Find(&q)) TakBanjoCamera__SwingBehindTarget(this);
    Vec3f pos = target->pos;
    if ((lastPos - pos).Length() < 0.001f) {
        if (!seated && stillTime > 2.0f) TakBanjoCamera__SwingBehindTarget(this);
        stillTime += gTime.dt;
    } else {
        seated = 0;
        stillTime = 0.0f;
    }
    lastPos = pos;
}

// Starts behind the target as seen from the current view.
void TakBanjoCamera::OnActivate()
{
    CActor* actor = target;
    if (actor) {
        Vec3f p;
        p = gCameraMgr->rot.Fwd();
        p *= gPlatCamDistance;
        p += *actor->GetPosition();
        AddY(p, height);
        Start(&p);
    }
}

// Loads the settings of the level, worlds\LEVEL\PlatCam.
void TakBanjoCamera::LoadSettings()
{
    GameSetup* setup = ((CWorld*)CWorld__GetInstance())->setup;
    CWorld__GetInstance();
    const char* name = gLevels[setup->level].name;
    char file[0x100];
    strcpy(file, "worlds\\");
    strcat(file, name);
    strcat(file, "\\PlatCam");
    BanjoCamera__LoadSettings(this, file);
}

// Turns the camera towards the place behind the target.
extern "C" void TakBanjoCamera__SwingBehindTarget(TakBanjoCamera* self)
{
    Vec3f d = self->eye;
    CActor* target = self->target;
    d -= target->pos;
    SetY(d, 0.0f);
    NormFast(d);
    Vec3f fwd;
    fwd = target->rot.Fwd();
    SetY(fwd, 0.0f);
    NormFast(fwd);
    Vec3f right;
    right = target->rot.Right();
    SetY(right, 0.0f);
    float c = Dot(d, fwd);
    float side = Dot(d, right);
    if (c > 1.0f) c = 1.0f;
    if (c < -1.0f) c = -1.0f;
    float angle = kPI - ACos(c);
    if (side < 0.0f) angle = -angle;
    TakBanjoCamera__Spin(self, angle, 1.0f);
    self->seated = 1;
}

#ifdef WHOLE_UNIT
// Turns the camera by the angle with this cosine, at most 5 radians.
extern "C" void TakBanjoCamera__Dropped4(TakBanjoCamera* self, float c, float side, float decay)
{
    if (c > 1.0f) c = 1.0f;
    if (c < -1.0f) c = -1.0f;
    float angle = kPI - ACos(c);
    if (side < 0.0f) angle = -angle;
    if (angle > 5.0f) angle = 5.0f;
    if (angle < -5.0f) angle = -5.0f;
    TakBanjoCamera__Spin(self, angle, decay);
}
#endif

// ---- Spectator camera ----

SpectatorCamera::SpectatorCamera()
{
    eye.Zero();
    target = 0;
    id = kSpectatorCam;
}

// Looks at the target. In the Dream Fortress the look point stays inside a wedge: z from 5.8 to 7.4 and |x| at most
// 0.273 * (9.5 - z).
void SpectatorCamera::ComputeMatrix(Mtx44* out)
{
    Vec3f at(*target->GetPosition());
    Vec3f up(0.0f, 1.0f, 0.0f);
    if (gWorld->setup->level == LEVEL_DRMFORT) {
        if (Z(at) > 7.4f) SetZ(at, 7.4f);
        if (Z(at) < 5.8f) SetZ(at, 5.8f);
        if (at.x > 0.0f) {
            float limit = (9.5f - Z(at)) * 0.273f;
            if (at.x > limit) at.x = limit;
        }
        if (at.x < 0.0f) {
            float limit = (9.5f - Z(at)) * -0.273f;
            if (at.x < limit) at.x = limit;
        }
    }
    Mtx44__LookAt(&eye, &at, &up, out);
}

#ifdef WHOLE_UNIT
extern "C" void SpectatorCamera__Dropped(SpectatorCamera* self) { self->eye = self->target->pos + Vec3f(0.0f, 0.5f, 0.0f); }
#endif

extern "C" void SpectatorCamera__SetEye(SpectatorCamera* self, const Vec3f* eye) { self->eye = *eye; }

extern "C" void SpectatorCamera__SetTarget(SpectatorCamera* self, CActor* target) { self->target = target; }
