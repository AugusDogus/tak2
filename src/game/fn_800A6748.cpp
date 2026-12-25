#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
extern char gEvents[];              // message hub
int Sfx_Play3DAtPos(const char*, const Vec3f&, int);    // sound at position
void CEventDispatcher_Send(void*, int, void*, void*, void*);  // post a message
unsigned fn_801BC6C4(void);              // milliseconds
float sinf(float);                // sin
float cosf(float);                // cos
}
struct M33 : Mtx33 {
    M33() {}
    M33& operator=(const M33& b) {
        m[0] = b.m[0]; m[1] = b.m[1]; m[2] = b.m[2];
        m[3] = b.m[3]; m[4] = b.m[4]; m[5] = b.m[5];
        m[6] = b.m[6]; m[7] = b.m[7]; m[8] = b.m[8];
        return *this;
    }
    void SetRotX(float a) {
        float s = sinf(a);
        float c = cosf(a);
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = c; m[5] = s;
        m[6] = 0.0f; m[7] = -s; m[8] = c;
    }
    void SetRotY(float a) {
        float s = sinf(a);
        float c = cosf(a);
        m[0] = c; m[1] = 0.0f; m[2] = -s;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = s; m[7] = 0.0f; m[8] = c;
    }
    void SetRotZ(float a) {
        float s = sinf(a);
        float c = cosf(a);
        m[0] = c; m[1] = s; m[2] = 0.0f;
        m[3] = -s; m[4] = c; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
    }
    // *this = *this * r
    void Mul(const M33& r) {
        M33 t;
        t.m[0] = m[0] * r.m[0] + m[1] * r.m[3] + m[2] * r.m[6];
        t.m[1] = m[0] * r.m[1] + m[1] * r.m[4] + m[2] * r.m[7];
        t.m[2] = m[0] * r.m[2] + m[1] * r.m[5] + m[2] * r.m[8];
        t.m[3] = m[3] * r.m[0] + m[4] * r.m[3] + m[5] * r.m[6];
        t.m[4] = m[3] * r.m[1] + m[4] * r.m[4] + m[5] * r.m[7];
        t.m[5] = m[3] * r.m[2] + m[4] * r.m[5] + m[5] * r.m[8];
        t.m[6] = m[6] * r.m[0] + m[7] * r.m[3] + m[8] * r.m[6];
        t.m[7] = m[6] * r.m[1] + m[7] * r.m[4] + m[8] * r.m[7];
        t.m[8] = m[6] * r.m[2] + m[7] * r.m[5] + m[8] * r.m[8];
        *this = t;
    }
    void RotateY(float a);
    void RotateZ(float a);
};
// Rotation about one axis.
struct RotY : M33 { RotY(float a) { SetRotY(a); } };
struct RotZ : M33 { RotZ(float a) { SetRotZ(a); } };
inline void M33::RotateY(float a) { RotY r(a); Mul(r); }
inline void M33::RotateZ(float a) { RotZ r(a); Mul(r); }
struct Box { char p0[0x14]; Vec3f max; };
struct Shape {
    VS8(a) VS6(b)
    virtual Box* Bounds();               // slot 14
};
struct Teeter {
    char p0[0x34];
    Vec3f pos;
    M33 rot;             // 0x40
    char p64[0x70 - 0x64];
    Vec3f vel;           // 0x70
    char p7c[0x190 - 0x7c];
    char shape[4];       // 0x190
    char name[0x250 - 0x194];
    S32 active;          // 0x250
    char p254[0x27c - 0x254];
    Vec3f pivot;         // 0x27c
    Vec3f localPivot;    // 0x288
    char p294[0x2a0 - 0x294];
    Vec3f ang;           // 0x2a0
    char p2ac[0x4ec - 0x2ac];
    S32 seesaw;          // 0x4ec: tilts about one axis only
    F32 f4f0, mass;
    F32 minX, maxX, minZ, maxZ;     // 0x4f8
    F32 initX;           // 0x508
    F32 maxSpeed;        // 0x50c
    char p510[0x53c - 0x510];
    F32 torqueX, lastVelX;      // 0x53c
    F32 torqueZ, lastVelZ;      // 0x544
    U32 soundTime;       // 0x54c
    S32 swinging;        // 0x550
    Vec3f lastAng;       // 0x554
    S32 told;            // 0x560
    Vec3f& Pos() { return pos; }

    Vec3f& Vel() { return vel; }
    Vec3f& Ang() { return ang; }
};
extern "C" {
void fn_80206C10(Teeter*, float);         // integrate the rotation
void fn_801E2C4C(Teeter*, float);
}
static inline float Max(float a, float b) { if (!(a <= b)) return a; return b; }
static inline float Min(float a, float b) { if (!(a >= b)) return a; return b; }
static inline bool SameSide(float a, float b)
{
    if (a == 0.0f || b == 0.0f || (!(a >= 0.0f) && !(b >= 0.0f)))
        return true;
    return !(a <= 0.0f) && b > 0.0f;
}
// Teeter-totter per frame: angular velocity from the torque, clamped, rotation integrated and stopped at the tilt
// limits (thump sound once per swing) and the twist limits, "tilted far" message once, creak sounds while moving,
// body matrix Rx * Ry * Rz rebuilt after a stop, pivot point updated.
extern "C" void fn_800A6748(Teeter* s, float dt)
{
    if (!s->active)
        return;
    Vec3f& vel = s->vel;
    vel.x = s->torqueX * dt + s->lastVelX;
    vel.x = Max(vel.x, -s->maxSpeed);
    vel.x = Min(vel.x, s->maxSpeed);
    vel.z = s->torqueZ * dt + s->lastVelZ;
    vel.z = Max(vel.z, -s->maxSpeed);
    vel.z = Min(vel.z, s->maxSpeed);
    int dirty = 0;
    fn_80206C10(s, dt);
    if (!(s->ang.x >= s->minX)) {
        s->ang.x = s->minX;
        s->vel.x = 0.0f;
        dirty = 1;
        if (s->swinging) {
            Vec3f off(0.0f, 0.0f, -((Shape*)s->shape)->Bounds()->max.z);
            Sfx_Play3DAtPos("teeter_thump", s->Pos() + off * s->rot, 0);
            s->swinging = 0;
        }
    } else if (!(s->ang.x <= s->maxX)) {
        s->ang.x = s->maxX;
        s->vel.x = 0.0f;
        dirty = 1;
        if (s->swinging) {
            Vec3f off(0.0f, 0.0f, ((Shape*)s->shape)->Bounds()->max.z);
            Sfx_Play3DAtPos("teeter_thump", s->Pos() + off * s->rot, 0);
            s->swinging = 0;
        }
    }
    if (!(__builtin_fabsf(s->initX) - __builtin_fabsf(s->ang.x) <= 0.17453289999999998) && !s->told) {
        CEventDispatcher_Send(gEvents, 0x20138, 0, s, s->name);
        s->told = 1;
    }
    if (!SameSide(s->ang.x, s->lastAng.x))
        s->swinging = 1;
    s->lastAng = s->ang;
    if (!s->seesaw) {
        if (s->Ang().z < s->minZ) {
            s->Ang().z = s->minZ;
            s->Vel().z = 0.0f;
            dirty = 1;
        } else if (!(s->Ang().z <= s->maxZ)) {
            s->Ang().z = s->maxZ;
            s->Vel().z = 0.0f;
            dirty = 1;
        }
    }
    if (s->vel.x > 0.3f || !(s->vel.x >= -0.3f)) {
        if (fn_801BC6C4() > s->soundTime + 1300) {
            s->soundTime = fn_801BC6C4();
            if (!(s->vel.x <= 0.0f))
                Sfx_Play3DAtPos("g_ttr_tottr3", s->pos, 0);
            else
                Sfx_Play3DAtPos("g_ttr_tottr4", s->pos, 0);
        }
    }
    if (dirty) {
        s->rot.SetRotX(s->ang.x);
        s->rot.RotateY(s->Ang().y);
        s->rot.RotateZ(s->Ang().z);
    }
    fn_801E2C4C(s, dt);
    s->pivot = s->localPivot * s->rot + s->pos;
}
