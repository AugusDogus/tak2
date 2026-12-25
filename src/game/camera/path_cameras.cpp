// PathCamera and SidePathCamera, which move on a path, AttachedCamera, which is fixed to an actor, and the names of the camera types.
#include "game/functions.h"
#include "game/actor.h"
#include "game/camera.h"
#include "game/engine.h"
#include "game/path.h"
#include "game/inline/helpers.h"

extern "C" {
PathManager* GetPathManager() asm("GetPathMgr");
Path* FindPath(PathManager* paths, const char* name, int groupMask) asm("PathManager__FindPath");
}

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
extern "C" void PathCamera__GoToEnd(PathCamera* self)
{
    if (self->path) self->distance = CPath__GetLength(self->path);
}

// Starts at the beginning of the named path. Without such a path the camera keeps the old one, and the result is 0.
extern "C" int PathCamera__SetPath(PathCamera* self, const char* name)
{
    Path* old = self->path;
    self->path = FindPath(GetPathManager(), name, -1);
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
        path = FindPath(GetPathManager(), "camera_fly", -1);
        if (!path) {
            DebugPrintf("PathCamera::ComputeMatrix() : No path to follow!\n");
            return;
        }
        distance = 0.0f;
    }
    Vec3f at;
    distance += speed * gTime.dt;
    if (distance >= CPath__GetLength(path)) {
        if (Path__IsClosed(path)) {
            distance = SplinePath__WrapDistance((SplinePath*)(Path*)path, distance);
            active = 1;
        } else {
            active = 0;
            distance = CPath__GetLength(path);
            if (target) {
                Vec3f v;
                Instance__GetPosition(target, &v);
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
            Instance__GetPosition(target, &at);
            if (!caught && !Same(focus, at)) {
                Vec3f d;
                d = at - focus;
                if (LenSq(d) < 0.05f) caught = 1;
                d.Normalize();
                at = focus + d * (chaseSpeed * gTime.dt);
            }
        } else if (look) {
            Instance__GetPosition(look, &at);
        } else {
            at = eye + path->GetTangentAtDistance(distance);
        }
    } else {
        caught = 0;
        if (look) {
            Instance__GetPosition(look, &at);
        } else {
            at = eye + path->GetTangentAtDistance(distance);
        }
    }
    Vec3f up(0.0f, 1.0f, 0.0f);
    focus = at;
    Mtx44__LookAt(&eye, &at, &up, out);
}

SidePathCamera::SidePathCamera()
{
    height = 2.0f;
    distance = 0.0f;
    path = 0;
    target = 0;
    unk_01C = 0;
}

#ifdef WHOLE_UNIT
// Not in retail: its linker dropped what nothing calls, but kept the string and the constant. As PathCamera__SetPath.
extern "C" int SidePathCamera__Dropped(SidePathCamera* self, const char* name)
{
    Path* old = self->path;
    self->path = FindPath(GetPathManager(), name, -1);
    if (self->path) {
        self->distance = 0.0f;
        return 1;
    }
    self->path = old;
    DebugPrintf("SidePathCamera::SetPath() : Path %s not found!\n", name);
    return 0;
}
#endif

// Looks at the target from the path, by default "camera_fly", or along the path without a target. Afterwards the camera
// moves to the point of the path nearest what it looked at; knots 5 m or more away in height are left out.
void SidePathCamera::ComputeMatrix(Mtx44* out)
{
    if (!path) {
        path = FindPath(GetPathManager(), "camera_fly", -1);
        if (!path) {
            DebugPrintf("SidePathCamera::ComputeMatrix() : No path to follow!\n");
            return;
        }
        distance = 0.0f;
    }
    if (distance >= CPath__GetLength(path)) {
        if (Path__IsClosed(path)) distance = SplinePath__WrapDistance((SplinePath*)(Path*)path, distance);
        else distance = CPath__GetLength(path);
    }
    Vec3f at;
    Vec3f eye = path->EvaluateAtDistance(distance);
    eye.y += height;
    if (target) Instance__GetPosition(target, &at);
    else at = eye + path->GetTangentAtDistance(distance);
    distance = path->GetNearestDistanceInRange(at, 5.0f, 1);
    Vec3f up(0.0f, 1.0f, 0.0f);
    look = at;
    Mtx44__LookAt(&eye, &at, &up, out);
}

AttachedCamera::AttachedCamera(CActor* actor)
{
    id = kAttachedCam;
    if (actor) AttachedCamera__Init(this, actor);
    else AttachedCamera__Reset(this);
}

AttachedCamera::~AttachedCamera() { AttachedCamera__Shutdown(this); }

extern "C" void AttachedCamera__Init(AttachedCamera* self, CActor* actor)
{
    AttachedCamera__Reset(self);
    AttachedCamera__SetTarget(self, actor);
}

// Called by the destructor, does nothing.
extern "C" void AttachedCamera__Shutdown(AttachedCamera*) {}

extern "C" void AttachedCamera__SetTarget(AttachedCamera* self, CActor* actor) { self->target = actor; }

extern "C" void AttachedCamera__SetOffset(AttachedCamera* self, const Vec3f* offset) { self->offset = *offset; }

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
    Mtx44__LookAt(&eye, &at, &up, out);
}

// No target, no offset, no rotation.
extern "C" void AttachedCamera__Reset(AttachedCamera* self)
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
