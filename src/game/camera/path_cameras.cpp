// PathCamera and SidePathCamera, which move on a path, AttachedCamera, which is fixed to an actor, and the names of the camera types.
#define OWNS_800FF4B0
#include "game/functions.h"
#include "game/actor.h"
#include "game/camera.h"
#include "game/engine.h"
#include "game/path.h"

extern "C" {
void* PathMgr() asm("GetPathMgr");
Path* FindPath(void* mgr, const char* name, int id) asm("PathManager__FindPath");

void fn_80100168(AttachedCamera* self, CActor* actor);
void fn_801001A4(AttachedCamera* self);
void fn_801001A8(AttachedCamera* self, CActor* actor);
void fn_80100610(AttachedCamera* self);
}

static inline bool Same(const Vec3f& a, const Vec3f& b) { return a.x == b.x && a.y == b.y && a.z == b.z; }

PathCamera::PathCamera()
{
    height = 2.0f;
    speed = 10.0f;
    distance = 0.0f;
    path = 0;
    look = 0;
    target = 0;
}

// Goes to the end of the path.
extern "C" void fn_800FF80C(PathCamera* self)
{
    if (self->path) self->distance = CPath_GetLength(self->path);
}

// Starts at the beginning of the named path. Without such a path the camera keeps the old one, and the result is 0.
extern "C" int fn_800FF848(PathCamera* self, const char* name)
{
    Path* old = self->path;
    self->path = FindPath(PathMgr(), name, -1);
    if (self->path) {
        self->distance = 0.0f;
        return 1;
    }
    self->path = old;
    DebugPrintf("PathCamera::SetPath() : Path %s not found!\n", name);
    return 0;
}

// Flies along the path, by default "camera_fly". On the way it looks at `look`, or ahead. At the end of an open path it
// turns to `target`: the focus covers 4/3 of the remaining way per second, and stays on the target once it is close.
void PathCamera::ComputeMatrix(Mtx44* out)
{
    if (!path) {
        path = FindPath(PathMgr(), "camera_fly", -1);
        if (!path) {
            DebugPrintf("PathCamera::ComputeMatrix() : No path to follow!\n");
            return;
        }
        distance = 0.0f;
    }
    Vec3f at;
    distance += speed * gTime.dt;
    if (distance >= CPath_GetLength(path)) {
        if (fn_8026BB24(path)) {
            distance = fn_8026DCDC(path, distance);
            active = 1;
        } else {
            active = 0;
            distance = CPath_GetLength(path);
            if (target) {
                Vec3f v;
                fn_8026F918(target, &v);
                if (!Same(v, focus)) {
                    v = v - focus;
                    chaseSpeed = v.Length() * 1.3333334f;
                }
            }
        }
    } else {
        active = 1;
    }
    Vec3f eye = path->EvaluateAtDistance(distance);
    eye.y += height;
    if (!active) {
        if (target) {
            fn_8026F918(target, &at);
            if (!caught && !Same(focus, at)) {
                Vec3f d;
                d = at - focus;
                if (LenSq(d) < 0.05f) caught = 1;
                d.Normalize();
                at = focus + d * (chaseSpeed * gTime.dt);
            }
        } else if (look) {
            fn_8026F918(look, &at);
        } else {
            at = eye + path->GetTangentAtDistance(distance);
        }
    } else {
        caught = 0;
        if (look) {
            fn_8026F918(look, &at);
        } else {
            at = eye + path->GetTangentAtDistance(distance);
        }
    }
    Vec3f up(0.0f, 1.0f, 0.0f);
    focus = at;
    fn_8021428C(&eye, &at, &up, out);
}

SidePathCamera::SidePathCamera()
{
    height = 2.0f;
    distance = 0.0f;
    path = 0;
    target = 0;
    unk_01C = 0;
}

// Looks at the target from the path, by default "camera_fly", or along the path without a target. Afterwards the camera
// moves to the point of the path nearest what it looked at; knots 5 m or more away in height are left out.
void SidePathCamera::ComputeMatrix(Mtx44* out)
{
    if (!path) {
        path = FindPath(PathMgr(), "camera_fly", -1);
        if (!path) {
            DebugPrintf("SidePathCamera::ComputeMatrix() : No path to follow!\n");
            return;
        }
        distance = 0.0f;
    }
    if (distance >= CPath_GetLength(path)) {
        if (fn_8026BB24(path)) distance = fn_8026DCDC(path, distance);
        else distance = CPath_GetLength(path);
    }
    Vec3f at;
    Vec3f eye = path->EvaluateAtDistance(distance);
    eye.y += height;
    if (target) fn_8026F918(target, &at);
    else at = eye + path->GetTangentAtDistance(distance);
    distance = path->GetNearestDistanceInRange(at, 5.0f, 1);
    Vec3f up(0.0f, 1.0f, 0.0f);
    look = at;
    fn_8021428C(&eye, &at, &up, out);
}

AttachedCamera::AttachedCamera(CActor* actor)
{
    id = kAttachedCam;
    if (actor) fn_80100168(this, actor);
    else fn_80100610(this);
}

inline Camera::~Camera() {}

AttachedCamera::~AttachedCamera() { fn_801001A4(this); }

extern "C" void fn_80100168(AttachedCamera* self, CActor* actor)
{
    fn_80100610(self);
    fn_801001A8(self, actor);
}

// Called by the destructor, does nothing.
extern "C" void fn_801001A4(AttachedCamera*) {}

extern "C" void fn_801001A8(AttachedCamera* self, CActor* actor) { self->target = actor; }

extern "C" void fn_801001B0(AttachedCamera* self, const Vec3f* offset) { self->offset = *offset; }

// Offset and rotation are in the frame of the target.
void AttachedCamera::ComputeMatrix(Mtx44* out)
{
    Vec3f eye(target->pos);
    Mat33 m = (const Mat33&)target->rot;
    Vec3f v = offset;
    v = v * m;
    eye += v;
    m = m * rot;
    Vec3f at;
    at = m.Fwd();
    at += eye;
    Vec3f up;
    up = m.Up();
    fn_8021428C(&eye, &at, &up, out);
}

// No target, no offset, no rotation.
extern "C" void fn_80100610(AttachedCamera* self)
{
    self->target = 0;
    self->offset.Zero();
    self->rot.SetIdentity();
}

// Name of a CameraType.
extern "C" const char* CameraModeName(int type)
{
    const char* names[] = {
        "UnknownCam", "BanjoCam", "1stPersonCam", "TetherCam", "GeneralCam", "AttachedCam", "SpectatorCam",
        "RaceCam", "CinematicCam", "LinkCam", "FollowCam", "PathCam", "SidePathCam", "UserCam",
        "BoardCam", "FlexibleCam", "StickCam", "FreeCam", "OrbitCam", "CollisionCam", "FixedCam"
    };
    return names[type];
}
