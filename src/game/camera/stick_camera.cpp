// StickCamera, which looks at the player from the place of another actor, and the empty defaults of the Camera base class.
#define OWNS_8000512C
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/camera.h"
#include "game/offset.h"

// StickCamera::angle and the arguments of its setters: no value.
#define kStickCamUnset -1000.0f

extern "C" {
void Heap_Delete(void*);
extern char lbl_80345390[];             // vtable of Camera
}

StickCamera::StickCamera()
{
    player = 0;
    target = 0;
    up.Zero();
    up.SetY(1.0f);
    eye.Zero();
    look.Zero();
    angle = 0.0f;
    heading = 0.0f;
    distance = 0.0f;
    xModelOffset = 0.0f;
    focusAboveActor = 0.0f;
    eyeLocked = 0;
}

// Makes this the camera of its player and remembers the camera to return to.
// Outside of the interact mode the eye is unlocked.
extern "C" void StickCamera__Start(StickCamera* self)
{
    CCameraMgr* camera = self->player->camera;
    int current = camera->stack.CurrentId();
    if (current != kStickCam) self->savedCamera = current;
    if (self->player->mode != AVATAR_MODE_INTERACT) self->eyeLocked = 0;
    camera->SetMode(kStickCam);
}

// Returns to the camera from before without a blend: transitions stay off afterwards. A FollowCamera goes on from the view of this one.
extern "C" void StickCamera__End(StickCamera* self)
{
    self->eyeLocked = 0;
    CCameraMgr* camera = self->player->camera;
    if (camera->stack.CurrentId() == kStickCam) {
        CCameraMgr__SetBlendTime(camera, 1.0f);
        camera->blending = 0;
        camera->SetMode(self->savedCamera);
        if (self->savedCamera == kFollowCam) {
            FollowCamera* follow = (FollowCamera*)CameraList__Find(&camera->stack, kFollowCam);
            follow->eye = self->eye;
            follow->focus = self->look;
            follow->targetGrip = self->look;
            follow->targetCentre = self->look;
        }
    }
}

// The eye is at the target, the look point at the player, both raised by focusAboveActor. With an angle the look point is
// put at that angle and distance from the eye instead. The look point closes a quarter of the way per call to a height
// half a metre above that. A locked eye stays where it is.
void StickCamera::ComputeMatrix(Mtx44* out)
{
    float oldY = Y(look);
    look = player->pos;
    AddY(look, focusAboveActor);
    if (!eyeLocked) {
        eye = target->pos;
        AddY(eye, focusAboveActor);
    }
    float dy = (Y(look) + 0.5f) - oldY;
    if (angle != kStickCamUnset && !eyeLocked) MathUtil__OffsetPointXZByAngle(angle, distance, &eye, &look);
    SetY(look, dy * 0.25f + oldY);
    Camera__TryComputeHeadingBetweenXZPoints(&eye, look.x, Z(look), &heading);
    heading = Rad(heading);
    Mtx44__LookAt(&eye, &look, &up, out);
}

// Sets xModelOffset, which nothing here reads.
extern "C" void StickCamera__SetXModelOffset(StickCamera* self, float offset)
{
    if (offset != kStickCamUnset) self->xModelOffset = offset;
}

// Sets the angle in degrees and the distance; -1000 as the distance keeps the old one, as the angle it turns the angle off.
extern "C" void StickCamera__SetDistanceAndAngle(StickCamera* self, float distance, float angle)
{
    self->angle = angle;
    if (distance != kStickCamUnset) self->distance = distance;
}

extern "C" void StickCamera__SetFocusAboveActor(StickCamera* self, float height) { self->focusAboveActor = height; }

void Camera::Camera_v02() {}

void Camera::Camera_v03() {}

int Camera::Camera_v04() { return id; }

// Destructor. The one of Camera is inlined, so only its vtable is left.
extern "C" void StickCamera__dtor(StickCamera* self, int flags)
{
    OFF(void*, self, 0xC) = lbl_80345390;
    if (flags & 1) Heap_Delete(self);
}

Camera::~Camera() {}

void Camera::ComputeMatrix(Mtx44*) {}
