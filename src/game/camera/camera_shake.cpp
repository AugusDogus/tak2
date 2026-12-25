// Shake of a player's view, and the matrix that looks along a direction.
#include "game/functions.h"
#include "game/camera.h"

// Shakes for at least the given time in seconds; a running shake is not shortened.
extern "C" void CCameraMgr__StartShake(CCameraMgr* self, float time, float amplitude, float speed)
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
        CCameraMgr__StartShake(self, time, amplitude, speed);
    } else if (dist < far) {
        float share = (far - dist) / (far - near);
        CCameraMgr__StartShake(self, time, amplitude * share, speed * share);
    }
}

// Shakes until CCameraMgr__FadeOutShake.
extern "C" void CCameraMgr__StartEndlessShake(CCameraMgr* self, float amplitude, float speed)
{
    CCameraMgr__StartShake(self, 1e8f, amplitude, speed);
}

// Not in retail, see banjo_camera.cpp: the same with a source in the world.
extern "C" void CCameraMgr__Dropped1(CCameraMgr* self, float amplitude, float speed, float near, float far, Vec3f source)
{
    CCameraMgr__ShakeFrom(1e8f, amplitude, speed, near, far, self, source);
}

// Lets the shake fade out.
extern "C" void CCameraMgr__FadeOutShake(CCameraMgr* self) { self->shakeTime = 0.001f; }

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

// Six functions that are not in retail, see banjo_camera.cpp. The constants are those of an up vector and, in the first and the fourth,
// of a normalisation. As they follow the rotations above they probably made whole matrices in the same way.
extern "C" void Mtx44__Dropped3(Vec3f* fwd, Mtx44* out)
{
    NormFast(*fwd);
    out->m[0][3] = 0.0f;
}
extern "C" void Mtx44__Dropped4(Vec3f* up) { up->Set(0.0f, 1.0f, 0.0f); }
extern "C" void Mtx44__Dropped5(Vec3f* up) { up->Set(0.0f, 1.0f, 0.0f); }
extern "C" void Mtx44__Dropped6(Vec3f* fwd, Mtx44* out)
{
    NormFast(*fwd);
    out->m[0][3] = 0.0f;
}
extern "C" void Mtx44__Dropped7(Vec3f* up) { up->Set(0.0f, 1.0f, 0.0f); }
extern "C" void Mtx44__Dropped8(Vec3f* up) { up->Set(0.0f, 1.0f, 0.0f); }
