// SoundListener, the ear of a view: its position and its smoothed velocity.
#include "game/functions.h"
#include "game/engine.h"
#include "game/offset.h"
#include "game/sound.h"

extern "C" const char soundListenerVtable[] asm("_vt.13SoundListener");

// The rotation part of a matrix times a column vector.
static inline Vec3f MulCol(const Mtx44& m, const Vec3f& v)
{
    return Vec3f(v.x * m.m[0][0] + v.y * m.m[0][1] + v.z * m.m[0][2],
                 v.x * m.m[1][0] + v.y * m.m[1][1] + v.z * m.m[1][2],
                 v.x * m.m[2][0] + v.y * m.m[2][1] + v.z * m.m[2][2]);
}

// Constructor.
extern "C" SoundListener* SoundListener__Construct(SoundListener* self, Mtx44* view)
{
    OFF(const char*, self, 0x24) = soundListenerVtable;
    self->view = view;
    ZeroVec(self->pos);
    self->time = 0.0f;
    ZeroVec(self->vel);
    self->speed = 0.0f;
    return self;
}

// Takes the place of the eye from the view matrix. A jump of more than 30 units counts as a cut: the velocity becomes 0.
void SoundListener::Update()
{
    Vec3f offset;
    Vec3f eye = view->Pos();
    offset = eye;
    eye = MulCol(*view, offset);
    Negate(eye);
    Vec3f move;
    move = eye - pos;
    float now = gTime.time;
    if (LenSq(move) > 900.0f) {
        ZeroVec(vel);
        speed = 0.0f;
    } else {
        float dt = now - time;
        if (!(__builtin_fabsf(dt) < 0.0000001f)) {
            Vec3f newVel;
            newVel = move * (1.0f / dt);
            vel = newVel * 0.99f + vel * (1.0f - 0.99f);
            speed = vel.Length();
        }
    }
    pos = eye;
    time = now;
}
