// Shake of a player's view, and the matrix that looks along a direction.
#define OWNS_80215320
#include "game/functions.h"
#include "game/camera.h"

extern "C" {
void Camera__StartShake_80215320(CCameraMgr* self, float time, float amplitude, float speed);
void Mtx33__LookAlongUp(Mtx33* out, Vec3f fwd, Vec3f up);
}

// Shakes for at least the given time in seconds; a running shake is not shortened.
extern "C" void Camera__StartShake_80215320(CCameraMgr* self, float time, float amplitude, float speed)
{
    if (!self->shakeEnabled) return;
    float left = self->shakeTime;
    self->shakeAmplitude = amplitude;
    if (!(time < left)) self->shakeTime = time;
    self->shakeSpeed = speed;
}

// Shake with a source in the world: full strength within the near distance of the camera, none beyond the far one.
extern "C" void CCameraMgr__ShakeFrom(float time, float amplitude, float speed, float near, float far, CCameraMgr* self, Vec3f source)
{
    Vec3f d = source - self->pos;
    float dist = d.Length();
    if (dist < near) {
        Camera__StartShake_80215320(self, time, amplitude, speed);
    } else if (dist < far) {
        float share = (far - dist) / (far - near);
        Camera__StartShake_80215320(self, time, amplitude * share, speed * share);
    }
}

// Shakes until CCameraMgr__StopShake_802154A0.
extern "C" void CCameraMgr__StartEndlessShake(CCameraMgr* self, float amplitude, float speed)
{
    Camera__StartShake_80215320(self, 1e8f, amplitude, speed);
}

// Lets the shake fade out.
extern "C" void CCameraMgr__StopShake_802154A0(CCameraMgr* self) { self->shakeTime = 0.001f; }

// Rotation that looks along a direction, upright.
extern "C" void Mtx33__LookAlong(Mtx33* out, const Vec3f* fwd)
{
    Vec3f up(0.0f, 1.0f, 0.0f);
    Mtx33__LookAlongUp(out, *fwd, up);
}

// Rotation from a forward and an up vector, which need not be orthogonal or of unit length.
extern "C" void Mtx33__LookAlongUp(Mtx33* out, Vec3f fwd, Vec3f up)
{
    Vec3f side;
    side = Cross(up, fwd);
    up = Cross(fwd, side);
    NormFast(side);
    NormFast(up);
    NormFast(fwd);
    out->SetRows(side, up, fwd);
}
