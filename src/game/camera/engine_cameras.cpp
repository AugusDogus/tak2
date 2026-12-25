// The cameras of the engine: first person, free, fixed, general, link, model, orbit, watch and tether camera, and their destructors.
#include "game/functions.h"
#include "game/actor.h"
#include "game/camera.h"
#include "game/engine.h"
#include "game/variables.h"

S32 gNextFreeCameraPort = 0;                // pad port of the next FreeCamera

// Default settings of the tether cameras, the section TetherCam of a file.
F32 gTetherCamMinVelocity = 0.0f;           // nothing reads it
F32 gTetherCamMaxVelocity = 50.0f;
F32 gTetherCamSoftMinDistance = 2.0f;
F32 gTetherCamHardMinDistance = 1.0f;
F32 gTetherCamMaxDistance = 4.0f;
F32 gTetherCamFocalOffsetY = 1.32f;
F32 gTetherCamFollowOffsetY = 2.0f;

static Vec3f sUnusedUp(0.0f, 1.0f, 0.0f);   // nothing uses it

static inline float WithSignOf(float v, float s) { if (s < 0.0f) v = -v; return v; }
static inline float WithOppositeSignOf(float v, float s) { if (s >= 0.0f) v = -v; return v; }
static inline float Elevation(const Vec3f& d) { float y = d.y; return Atan2(y, LenXZ(d)); }
static inline float Degrees(float rad) { return rad * (360.0f / (kPI + kPI)); }

// ---- First person camera ----

FirstPersonCamera::FirstPersonCamera()
{
    eye.Set(0.0f, 0.0f, 0.0f);
    dir.Set(0.0f, 0.0f, -1.0f);
    up.Set(0.0f, 1.0f, 0.0f);
}

// Turns the view about the y axis, angle in radians.
extern "C" void FirstPersonCamera__Turn(FirstPersonCamera* self, float angle)
{
    Mat33 turn;
    turn.Ref().SetIdentity();
    turn.Ref().RotateY(angle);
    self->dir = self->dir * turn;
}

// Tilts the view up or down, angle in radians. The y component of the direction stays between -0.6 and 0.7.
extern "C" void FirstPersonCamera__Tilt(FirstPersonCamera* self, float angle)
{
    Mat33 look;
    Vec3f v = -self->dir;
    Mtx33__LookAlong(&look, &v);
    Mat33 tilt;
    tilt.SetIdentity();
    tilt.RotateX(angle);
    v.Set(0.0f, 0.0f, -1.0f);
    v = v * tilt;
    v = v * look;
    v.y = ClampN(v.y, -0.6f, 0.7f);
    self->dir = v;
}

void FirstPersonCamera::ComputeMatrix(Mtx44* out)
{
    Vec3f at = eye + dir;
    Mtx44__LookAt(&eye, &at, &up, out);
}

// ---- Free camera ----

// Every new free camera takes the next controller. The destructor starts again with the first one.
FreeCamera::FreeCamera()
{
    port = gNextFreeCameraPort++;
    pitch = 0.0f;
    yaw = 0.0f;
    moveSpeed = 60.0f;
    turnSpeed = 120.0f;
    eye.Set(0.0f, 0.0f, 0.0f);
    posText.SetLineHeight(25.0f);
    posText.SetPos(10.0f, 320.0f);
    focusText.SetLineHeight(25.0f);
    focusText.SetPos(10.0f, 295.0f);
    showText = 0;
}

// Reads the pad: the C stick moves with a squared response, the stick turns. With L held the C stick moves up instead of ahead.
void FreeCamera::ReadPad(F32* ahead, F32* side, F32* up, F32* pitch, F32* yaw)
{
    InputDevice* device = gInput->GetPlayerDevice(port);
    *ahead = powf(device->GetAxis(PADAXIS_C_Y) * 0.8f, 2.0f);
    *ahead = WithSignOf(*ahead, device->GetAxis(PADAXIS_C_Y));
    *side = powf(device->GetAxis(PADAXIS_C_X) * 0.8f, 2.0f);
    *side = WithOppositeSignOf(*side, device->GetAxis(PADAXIS_C_X));
    *pitch = device->GetAxis(PADAXIS_STICK_Y);
    *yaw = -device->GetAxis(PADAXIS_STICK_X);
    if (device->IsDown(PADKEY_L)) {
        *up = *ahead;
        *ahead = 0.0f;
    } else {
        *up = 0.0f;
    }
    if (IsInfOrNan(*ahead)) *ahead = 0.0f;
    if (IsInfOrNan(*side)) *side = 0.0f;
    if (IsInfOrNan(*pitch)) *pitch = 0.0f;
    if (IsInfOrNan(*yaw)) *yaw = 0.0f;
}

// Uses the real length of the frame, so it also moves while the game is paused.
void FreeCamera::ComputeMatrix(Mtx44* out)
{
    float dt = (float)gTime.delta * 0.001f;
    float aheadInput, sideInput, upInput, pitchInput, yawInput;
    ReadPad(&aheadInput, &sideInput, &upInput, &pitchInput, &yawInput);
    float aheadStep = dt * (moveSpeed * aheadInput);
    float sideStep = dt * (moveSpeed * sideInput);
    float upStep = dt * (moveSpeed * upInput);
    float turn = dt * (turnSpeed * yawInput);
    pitch += dt * (turnSpeed * pitchInput);
    if (!(pitch <= 89.9f)) pitch = 89.9f;
    if (!(pitch >= -89.9f)) pitch = -89.9f;
    yaw += turn;
    Mat33 rotX;
    rotX.Ref().SetRotX(Rad(pitch));
    Mat33 rotY;
    rotY.SetRotY(Rad(yaw));
    Vec3f at;
    at = rotX.Fwd();
    at = at * rotY;
    Vec3f side, ahead;
    ahead = at;
    side = rotY.Right();
    side *= sideStep;
    ahead *= aheadStep;
    Vec3f up;
    {
        Vec3f right, upward, fwd;
        right = rotY.Right();
        fwd = rotX.Fwd();
        fwd = fwd * rotY;
        upward = Cross(right, fwd);
        NormFast(upward);
        up = upward;
        up *= -upStep;
    }
    eye += ahead + side + up;
    Vec3f& pos = eye;
    at += pos;
    Mtx44__LookAt(&pos, &at, &kUpVector, out);
    if (showText) {
        char text[100];
        sprintf(text, "{Pos} %.2f, %.2f, %.2f", pos.x, pos.y, pos.z);
        posText.SetText(text);
        posText.Draw();
        sprintf(text, "{Foc} %.2f, %.2f, %.2f", at.x, at.y, at.z);
        focusText.SetText(text);
        focusText.Draw();
    }
}

// ---- Fixed camera ----

FixedCamera::FixedCamera()
{
    pitch = 0.0f;
    yaw = 0.0f;
    ZeroVec(eye);
}

void FixedCamera::ComputeMatrix(Mtx44* out)
{
    Mtx44 rot;
    rot.Ref().SetRotX(Rad(pitch));
    rot.RotateY(Rad(yaw));
    Vec3f fwd(0.0f, 0.0f, 1.0f);
    Vec3f at = rot.Transform(fwd);
    at += eye;
    Mtx44__LookAt(&eye, &at, &kUpVector, out);
}

// Not in retail, see banjo_camera.cpp: a vector of half a metre along the z axis.
extern "C" void FixedCamera__Dropped1(Vec3f* fwd)
{
    fwd->Set(0.0f, 0.0f, 1.0f);
    *fwd *= 0.5f;
}

// ---- General camera ----

GeneralCamera::GeneralCamera()
{
    useLook = 0;
    dir.Set(0.0f, 0.0f, 1.0f);
    look.Set(1.0f, 0.0f, 0.0f);
    ZeroVec(eye);
    up.Set(0.0f, 1.0f, 0.0f);
}

// Not in retail, see banjo_camera.cpp: an up vector that is not parallel to the direction.
extern "C" void GeneralCamera__Dropped1(GeneralCamera* self)
{
    NormFast(self->dir);
    self->up.Set(0.0f, 1.0f, 0.0f);
    if (self->dir.y > 0.9f) self->up.Set(0.0f, 0.0f, 1.0f);
}

// Not in retail, see banjo_camera.cpp: the up vector alone.
extern "C" void GeneralCamera__Dropped2(GeneralCamera* self) { self->up.Set(0.0f, 1.0f, 0.0f); }

void GeneralCamera::ComputeMatrix(Mtx44* out)
{
    Vec3f at;
    switch (useLook) {
    case 0:
        at = eye;
        at += dir;
        break;
    case 1:
        at = look;
        break;
    }
    Mtx44__LookAt(&eye, &at, &up, out);
}

// Sets a direction to look along.
extern "C" void GeneralCamera__SetDir(GeneralCamera* self, const Vec3f& dir)
{
    self->dir = dir;
    self->useLook = 0;
}

// Sets a point to look at.
extern "C" void GeneralCamera__SetLook(GeneralCamera* self, const Vec3f& look)
{
    self->look = look;
    self->useLook = 1;
}

extern "C" void GeneralCamera__SetEye(GeneralCamera* self, const Vec3f& eye) { self->eye = eye; }

extern "C" void GeneralCamera__SetUp(GeneralCamera* self, const Vec3f& up) { self->up = up; }

extern "C" const Vec3f& GeneralCamera__GetDir(GeneralCamera* self) { return self->dir; }

extern "C" const Vec3f& GeneralCamera__GetEye(GeneralCamera* self) { return self->eye; }

extern "C" const Vec3f& GeneralCamera__GetUp(GeneralCamera* self) { return self->up; }

// ---- Link camera ----

LinkCamera::LinkCamera()
{
    target = 0;
    other = 0;
    ZeroVec(otherPos);
    yaw = Rad(180.0f);
    pitch = Rad(20.0f);
    minPitch = Rad(-10.0f);
    maxPitch = Rad(80.0f);
    height = 0.0f;
    port = -1;
    offset.Set(0.0f, 0.0f, 1.0f);
}

extern "C" void LinkCamera__SetTargets(LinkCamera* self, CActor* target, CActor* other, int port)
{
    self->target = target;
    self->other = other;
    self->port = port;
}

// Starts on the side of the current view.
void LinkCamera::OnActivate()
{
    Vec3f at;
    LinkCamera__GetLookPoint(this, &at);
    Vec3f d = gCameraMgr->pos - at;
    yaw = Yaw(d);
    pitch = Elevation(d);
    if (!(pitch >= minPitch)) pitch = minPitch;
    if (!(pitch <= maxPitch)) pitch = maxPitch;
}

// The C stick turns the camera. The eye is 5 m from the look point.
void LinkCamera::ComputeMatrix(Mtx44* out)
{
    if (port != -1) {
        InputDevice* device = gInput->GetPlayerDevice(port);
        float x = device->GetAxis(PADAXIS_C_X);
        float y = device->GetAxis(PADAXIS_C_Y);
        float dt = gTime.dt;
        pitch += y * dt;
        if (pitch < minPitch) pitch = minPitch;
        if (pitch > maxPitch) pitch = maxPitch;
        yaw += x * dt;
    }
    Vec3f at;
    LinkCamera__GetLookPoint(this, &at);
    Mat33 rot;
    rot.SetRotX(-pitch);
    rot.RotateY(yaw);
    Vec3f v = offset * rot;
    v *= 5.0f;
    Vec3f from = at + v;
    Mtx44__LookAt(&from, &at, &kUpVector, out);
    eye = from;
    look = at;
}

// Not in retail, see banjo_camera.cpp: the constants are those of the angle of a direction.
extern "C" float LinkCamera__Dropped1(const Vec3f& d) { return Elevation(d); }

// The look point: the middle between the two actors, raised by the height.
extern "C" void LinkCamera__GetLookPoint(LinkCamera* self, Vec3f* out)
{
    Vec3f a = self->target->pos;
    Vec3f b;
    if (self->other) b = self->other->pos;
    else b = self->otherPos;
    Vec3f middle = (a + b) * 0.5f;
    *out = middle;
    out->y = out->y + self->height;
}

// ---- Model camera ----

// A hundredth of a unit of bone length is 1 mm of focal length for 35 mm film (17.5 is half of its
// width). Three quarters of the horizontal angle are the vertical one, which is set in all scenes that go to the screen.
void ModelCamera::ComputeMatrix(Mtx44* out)
{
    if (!model) {
        out->SetIdentity();
        return;
    }
    Vec3f at = CActor__GetBonePos(model, 1);     // the end of the bone
    Vec3f from = CActor__GetBoneStartPos(model, 1);
    float length = (at - from).Length();
    float halfWidth = atanf(17.5f / (length * 100.0f));
    float fov = Degrees((halfWidth + halfWidth) * 0.75f);
    for (Scene* scene = (Scene*)SceneMgr__FindSceneByType(kSceneScreen); scene;
         scene = (Scene*)SceneMgr__FindSceneInListByType(scene, kSceneScreen)) {
        scene->view.SetFov(fov);
    }
    Vec3f up(0.0f, 1.0f, 0.0f);
    Mtx44__LookAt(&from, &at, &up, out);
}

// ---- Orbit camera ----

OrbitCamera::OrbitCamera()
{
    pitch = 0.0f;
    yaw = 0.0f;
    distance = 1.0f;
    target = 0;
    ZeroVec(offset);
}

// The angles are relative to the target. The offset is not used.
void OrbitCamera::ComputeMatrix(Mtx44* out)
{
    if (target) look = target->pos;
    Mat33 rot;
    rot.SetIdentity();
    rot.RotateX(pitch);
    rot.RotateY(yaw);
    Vec3f v(0.0f, 0.5f, 1.0f);
    NormFast(v);
    v.z *= distance;
    if (target) {
        v = v * rot;
        v = v * target->rot;
        v += look;
    } else {
        v = v * rot + look;
    }
    Mtx44__LookAt(&v, &look, &kUpVector, out);
}

// ---- Watch camera ----

WatchCamera::WatchCamera()
{
    target = 0;
    ZeroVec(eye);
}

void WatchCamera::ComputeMatrix(Mtx44* out)
{
    Vec3f at = *target->GetPosition();
    Mtx44__LookAt(&eye, &at, &kUpVector, out);
}

// ---- Tether camera ----

TetherCamera::TetherCamera()
{
    target = 0;
    TetherCamera__SetDefaults(this);
    eye.Set(0.0f, 10.0f, -10.0f);
    wantedEye = eye;
    look.Set(0.0f, 10.0f, -7.0f);
}

// Pulls the eye along when the target gets farther away than the distance for its speed, and pushes it when it comes too close.
// The view is built from viewEye, not from the eye set here.
void TetherCamera::ComputeMatrix(Mtx44* out)
{
    if (!target) return;
    Vec3f p = target->pos;
    AddY(p, eyeHeight);
    Vec3f d = eye;
    d -= p;
    float len = d.Length();
    float speed = target->vel.Length();
    float share;
    if (!(speed <= fullSpeed)) share = 1.0f;
    else share = speed / fullSpeed;
    float dist = maxDist - minDist;
    dist = dist * share + minDist;
    if (!(len <= dist)) {
        NormFast(d);
        d *= dist;
        eye = d + p;
    } else if (!(len >= closest)) {
        NormFast(d);
        d *= closest;
        eye = d + p;
    }
    Vec3f at = target->pos;
    AddY(at, lookHeight);
    wantedEye = eye;
    look = at;
    Mtx44__LookAt(&viewEye, &at, &kUpVector, out);
}

// Takes over the default settings.
extern "C" void TetherCamera__SetDefaults(TetherCamera* self)
{
    float closest = gTetherCamHardMinDistance;
    float minDist = gTetherCamSoftMinDistance;
    float maxDist = gTetherCamMaxDistance;
    float fullSpeed = gTetherCamMaxVelocity;
    float eyeHeight = gTetherCamFollowOffsetY;
    float lookHeight = gTetherCamFocalOffsetY;
    self->lookHeight = lookHeight;
    self->minDist = minDist;
    self->maxDist = maxDist;
    self->fullSpeed = fullSpeed;
    self->eyeHeight = eyeHeight;
    self->closest = closest;
}

// Not in retail, see banjo_camera.cpp: reads the settings of one camera. The keys are retail's.
extern "C" void TetherCamera__Dropped1(TetherCamera* self, PropertyStream* settings)
{
#define READ_FLOAT(key) Attr__ReadFloat(settings, key, key)
    self->minDist = READ_FLOAT("distanceMin");
    self->maxDist = READ_FLOAT("distanceMax");
    self->fullSpeed = READ_FLOAT("velocityMax");
    self->closest = READ_FLOAT("distanceMinHard");
    self->eyeHeight = READ_FLOAT("offsetFollow");
    self->lookHeight = READ_FLOAT("offsetFocal");
    int side = Attr__ReadInt(settings, "startPosition", "startPosition");
#undef READ_FLOAT
    if (self->fullSpeed < 1.0f) self->fullSpeed = 1.0f;
    TetherCamera__PlaceBeside(self, side);
}

// Places the eye on a side of the target: 1, 2 or 3 against its x, y or z axis, negative along the axis. 3 is behind it.
extern "C" void TetherCamera__PlaceBeside(TetherCamera* self, int side)
{
    if (!self->target) return;
    Vec3f p = self->target->pos;
    AddY(p, self->eyeHeight);
    Vec3f dir;
    self->target->rot.GetAxis((side < 0 ? -side : side) - 1, dir);
    if (side > 0) Negate(dir);
    float speed = self->target->vel.Length();
    float share;
    if (!(speed <= self->fullSpeed)) share = 1.0f;
    else share = speed / self->fullSpeed;
    self->eye = p + dir * ((self->maxDist - self->minDist) * share + self->minDist);
    self->wantedEye = self->eye;
    self->look = self->target->pos;
    AddY(self->look, self->lookHeight);
}

// Not in retail, see banjo_camera.cpp: loads the default settings from a file, as BanjoCamera__LoadSettings does.
// The names are retail's.
extern "C" void TetherCamera__Dropped2(TetherCamera* self, char* file)
{
    char* section = "TetherCam";
    CmdCon__RemoveContext(gConsole, section);
    CmdCon__SetContextScriptPath(gConsole, section, file);
    CConsole__BindFloat(1.0f, gConsole, section, "MinVelocity", &gTetherCamMinVelocity, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, section, "MaxVelocity", &gTetherCamMaxVelocity, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, section, "SoftMinDistance", &gTetherCamSoftMinDistance, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, section, "HardMinDistance", &gTetherCamHardMinDistance, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, section, "MaxDistance", &gTetherCamMaxDistance, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, section, "FocalOffsetY", &gTetherCamFocalOffsetY, 0, 0, -1, 0);
    CConsole__BindFloat(1.0f, gConsole, section, "FollowOffsetY", &gTetherCamFollowOffsetY, 0, 0, -1, 0);
    CConsole__ExecFile(gConsole, file);
    CmdCon__RemoveContext(gConsole, section);
    TetherCamera__SetDefaults(self);
}
