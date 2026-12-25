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

// The same with a source in the world.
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

// The same as a matrix of four rows with a place, and as a view matrix. Each has three forms: from a forward and an up vector, from a
// forward vector, and from a point to look at.
static inline void SetPlace(Mtx44* out, const Vec3f& pos)
{
    out->m[0][3] = 0.0f; out->m[1][3] = 0.0f; out->m[2][3] = 0.0f;
    out->m[3][0] = pos.x; out->m[3][1] = pos.y; out->m[3][2] = pos.z;
    out->m[3][3] = 1.0f;
}

extern "C" void Mtx44__Dropped3(Mtx44* out, const Vec3f* pos, Vec3f fwd, Vec3f up)
{
    Vec3f side = Cross(up, fwd);
    up = Cross(fwd, side);
    NormFast(side);
    NormFast(up);
    NormFast(fwd);
    out->m[0][0] = side.x; out->m[0][1] = side.y; out->m[0][2] = side.z;
    out->m[1][0] = up.x; out->m[1][1] = up.y; out->m[1][2] = up.z;
    out->m[2][0] = fwd.x; out->m[2][1] = fwd.y; out->m[2][2] = fwd.z;
    SetPlace(out, *pos);
}

extern "C" void Mtx44__Dropped4(Mtx44* out, const Vec3f* pos, const Vec3f* fwd)
{
    Vec3f up(0.0f, 1.0f, 0.0f);
    Mtx44__Dropped3(out, pos, *fwd, up);
}

extern "C" void Mtx44__Dropped5(Mtx44* out, const Vec3f* pos, const Vec3f* at)
{
    Vec3f up(0.0f, 1.0f, 0.0f);
    Mtx44__Dropped3(out, pos, *at - *pos, up);
}

extern "C" void Mtx44__Dropped6(Mtx44* out, const Vec3f* pos, Vec3f fwd, Vec3f up)
{
    NormFast(fwd);
    Vec3f at = *pos + fwd;
    Mtx44__LookAt(pos, &at, &up, out);
    out->m[0][3] = 0.0f;
}

extern "C" void Mtx44__Dropped7(Mtx44* out, const Vec3f* pos, const Vec3f* fwd)
{
    Vec3f up(0.0f, 1.0f, 0.0f);
    Mtx44__Dropped6(out, pos, *fwd, up);
}

extern "C" void Mtx44__Dropped8(Mtx44* out, const Vec3f* pos, const Vec3f* at)
{
    Vec3f up(0.0f, 1.0f, 0.0f);
    Mtx44__LookAt(pos, at, &up, out);
}
