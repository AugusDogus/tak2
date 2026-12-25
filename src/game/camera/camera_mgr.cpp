// The view of a player (CCameraMgr): look-at matrices, the current camera, the blend between cameras and the shake.
#include "game/functions.h"
#include "game/camera.h"
#include "game/engine.h"

CCameraMgr* gCameraMgr = 0;

// ---- View matrices ----

// Negates in place and returns a copy.
static inline Vec3f Flip(Vec3f& v)
{
    v = -v;
    return v;
}

// Dot product without the temporary of Dot.
static inline float Along(const Vec3f& a, const Vec3f& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

// Translation of a view matrix: the negated eye in the frame of the three axes.
extern "C" void Mtx44__ViewTranslation(const Vec3f* right, const Vec3f* up, const Vec3f* back, const Vec3f* eye, Vec3f* out)
{
    Vec3f n = *eye;
    Flip(n);
    out->x = Along(*right, n);
    out->y = Along(*up, n);
    out->z = Along(*back, n);
}

static inline void SetElements(Mtx44& o, float m00, float m01, float m02, float m03, float m10, float m11, float m12, float m13,
                               float m20, float m21, float m22, float m23, float m30, float m31, float m32, float m33)
{
    o.m[0][0] = m00; o.m[0][1] = m01; o.m[0][2] = m02; o.m[0][3] = m03;
    o.m[1][0] = m10; o.m[1][1] = m11; o.m[1][2] = m12; o.m[1][3] = m13;
    o.m[2][0] = m20; o.m[2][1] = m21; o.m[2][2] = m22; o.m[2][3] = m23;
    o.m[3][0] = m30; o.m[3][1] = m31; o.m[3][2] = m32; o.m[3][3] = m33;
}

// Only the axes of a camera, as rows.
extern "C" void Mtx44__Dropped1(const Vec3f* right, const Vec3f* up, const Vec3f* back, Mtx44* out)
{
    SetElements(*out, right->x, right->y, right->z, 0.0f, up->x, up->y, up->z, 0.0f, back->x, back->y, back->z, 0.0f,
                0.0f, 0.0f, 0.0f, 1.0f);
}

// The inverse of Mtx44__SetView: the place of a camera in the world.
extern "C" void Mtx44__Dropped2(const Vec3f* right, const Vec3f* up, const Vec3f* back, const Vec3f* eye, Mtx44* out)
{
    SetElements(*out, right->x, right->y, right->z, 0.0f, up->x, up->y, up->z, 0.0f, back->x, back->y, back->z, 0.0f,
                eye->x, eye->y, eye->z, 1.0f);
}

// View matrix of an eye with the three axes, which become the columns.
extern "C" void Mtx44__SetView(const Vec3f* right, const Vec3f* up, const Vec3f* back, const Vec3f* eye, Mtx44* out)
{
    Vec3f t;
    Mtx44__ViewTranslation(right, up, back, eye, &t);
    const Vec3f& p = t;
    SetElements(*out, right->x, up->x, back->x, 0.0f, right->y, up->y, back->y, 0.0f, right->z, up->z, back->z, 0.0f,
                p.x, p.y, p.z, 1.0f);
}

// View matrix of an eye that looks at a point.
extern "C" void Mtx44__LookAt(const Vec3f* eye, const Vec3f* at, const Vec3f* worldUp, Mtx44* out)
{
    Vec3f right, up, back;
    back = *eye;
    back -= *at;
    back.Normalize();
    up = *worldUp;
    up -= back * Dot(*worldUp, back);
    up.Normalize();
    right = Cross(up, back);
    Mtx44__SetView(&right, &up, &back, eye, out);
}

// ---- Cameras of a player ----

// CameraStack::SetCurrent: makes the camera of a type the current one; 0 if there is none.
extern "C" int CameraStack__SetCurrent(CameraStack* self, int type)
{
    Camera* camera = CameraStack__Find(self, type);
    int found;
    if (camera) {
        self->cur = camera;
        camera->OnActivate();
        found = 1;
    } else {
        found = 0;
    }
    return found;
}

// The camera of a type (CameraType), 0 if there is none. The search goes backwards from the current camera.
extern "C" Camera* CameraStack__Find(CameraStack* self, int type)
{
    Camera* first = self->cur;
    if (!first) return 0;
    Camera* c = first;
    do {
        if (c->GetType() == type) return c;
        c = c->prev;
    } while (c != self->cur && c);
    return 0;
}

// Blends take two seconds by default.
CCameraMgr::CCameraMgr()
{
    blending = 0;
    blendTime = 2.0f;
    blendLeft = 0.0f;
    blendOnce = 0;
    unk_0DC = 0;
    CCameraMgr__ClearShake(this);
    shakeEnabled = 1;
    view.SetIdentity();
    ZeroVec(pos);
    rot.SetIdentity();
}

// ---- Update ----

static inline void GetFrame(const Mtx44& m, Mtx33& rot, Vec3f& pos)
{
    m.GetRot(rot);
    pos.x = m.m[3][0]; pos.y = m.m[3][1]; pos.z = m.m[3][2];
}

// Computes the view of the current camera. A blend moves eye, look point (1 m in front of the eye) and up vector along a
// quarter of a sine wave.
extern "C" void CCameraMgr__Update(CCameraMgr* self)
{
    Mtx33 r;
    Vec3f p;
    if (self->stack.cur) self->stack.cur->ComputeMatrix(&self->view);
    GetFrame(self->view, r, p);
    self->rot.SetTransposed(r);
    self->pos = -p * self->rot;
    if (self->blendLeft > 0.0f && self->blending) {
        self->blendLeft -= gTime.dt;
        if (self->blendLeft < 0.0f) {
            self->blendLeft = 0.0f;
            if (self->blendOnce) {
                self->blendOnce = 0;
                self->blending = 0;
            }
        }
        float s = sinf(kHalfPI * (1.0f - self->blendLeft / self->blendTime));
        Vec3f eye;
        eye = self->pos - self->fromPos;
        eye *= s;
        eye += self->fromPos;
        Vec3f at;
        {
            Vec3f from;
            from = self->fromRot.Row(2);
            from *= -1.0f;
            from += self->fromPos;
            at = self->rot.Row(2);
            at *= -1.0f;
            at += self->pos;
            at -= from;
            at *= s;
            at += from;
        }
        Vec3f up(0.0f, 1.0f, 0.0f);
        {
            Vec3f from;
            from = self->fromRot.Row(1);
            up = self->rot.Row(1);
            up -= from;
            up *= s;
            up += from;
            NormFast(up);
        }
        Mtx44__LookAt(&eye, &at, &up, &self->view);
        GetFrame(self->view, r, p);
        self->rot.SetTransposed(r);
        self->pos = -p * self->rot;
    }
    if (self->shakeAmplitude > 0.0f) {
        self->pos = CCameraMgr__UpdateShake(self, &self->pos);
        Vec3f at, up;
        at = self->rot.Row(2);
        up = self->rot.Row(1);
        at = self->pos - at;
        Mtx44__LookAt(&self->pos, &at, &up, &self->view);
    }
}

// Sets the length of the blends in seconds.
extern "C" void CCameraMgr__SetBlendTime(CCameraMgr* self, float time) { self->blendTime = time; }

// ---- Shake ----

// Advances the shake and returns the shaken position: it moves up and down. After shakeTime seconds the amplitude falls by
// 0.1 m per second.
extern "C" Vec3f CCameraMgr__UpdateShake(CCameraMgr* self, const Vec3f* pos)
{
    Vec3f r = *pos;
    float dt = gTime.dt;
    Approach(self->shakeTime, 0.0f, dt);
    if (self->shakeTime == 0.0f) Approach(self->shakeAmplitude, 0.0f, dt * 0.1f);
    if (self->shakeAmplitude > 0.0f) self->shakePhase = self->shakeSpeed * dt + self->shakePhase;
    else self->shakePhase = 0.0f;
    Vec3f& shaken = r;
    float y = shaken.y;
    shaken.y = self->shakeAmplitude * sinf(self->shakePhase) + y;
    return r;
}

// Ends the shake.
extern "C" void CCameraMgr__ClearShake(CCameraMgr* self)
{
    self->shakeAmplitude = 0.0f;
    self->shakeSpeed = 0.0f;
    self->shakeTime = 0.0f;
    self->shakePhase = 0.0f;
}

// Allows shakes or not; ends the current one when they are switched off.
extern "C" void CCameraMgr__EnableShake(CCameraMgr* self, int enable)
{
    self->shakeEnabled = enable;
    if (!enable) CCameraMgr__ClearShake(self);
}
