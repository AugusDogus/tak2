#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_80406F68;                 // pi
float atan2f(float, float);         // atan2
float sinf(float);                // sin
float cosf(float);                // cos
}
struct M33 {
    F32 m[9];
    M33() {}
    M33& operator=(const M33& b)
    {
        m[0] = b.m[0]; m[1] = b.m[1]; m[2] = b.m[2];
        m[3] = b.m[3]; m[4] = b.m[4]; m[5] = b.m[5];
        m[6] = b.m[6]; m[7] = b.m[7]; m[8] = b.m[8];
        return *this;
    }
    void SetRotY(float a)
    {
        float s = sinf(a);
        float c = cosf(a);
        m[0] = c; m[1] = 0.0f; m[2] = -s;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = s; m[7] = 0.0f; m[8] = c;
    }
    void SetRotZ(float a)
    {
        float s = sinf(a);
        float c = cosf(a);
        m[0] = c; m[1] = s; m[2] = 0.0f;
        m[3] = -s; m[4] = c; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
    }
    // *this = *this * r
    void Mul(const M33& r)
    {
        PORT_TEMP0(M33, t);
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
    M33& Ref() { return *this; }   // writes the rotation through a pointer, as the original does
    // *this = *this * rotation about Z
    void RotateZ(float a)
    {
        M33 t;
        t.Ref().SetRotZ(a);
        Mul(t);
    }
};
inline Vec3f operator*(const Vec3f& v, const M33& M)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[3] + v.z * M.m[6],
                 v.x * M.m[1] + v.y * M.m[4] + v.z * M.m[7],
                 v.x * M.m[2] + v.y * M.m[5] + v.z * M.m[8]);
}
struct Cam;
struct Rig { char p0[0x104]; U32 flags; U16 frame; };
struct Actor {
    char p0[0x34];
    Vec3f pos;                           // +0x34
    M33 rot;                           // +0x40
    Vec3f vel, acc;                      // +0x64
    char p7c[4];
    GP(Rig) rig;                         // +0x80
    char p84[0x110];
    char brain[0x1d8];                   // +0x194
    F32 yaw;                             // +0x36c
    char p370[0x5854];
    GP(Cam) cam;                         // +0x5bc4
};
struct Hook {
    char p0[0x34];
    Vec3f pos;
    char p40[0x24];
    Vec3f vel;                           // +0x64
    char p70[0x10];
    GP(Rig) rig;                         // +0x80
    char p84[0x110];
    char brain[0x3a0];                   // +0x194
    F32 f534;
};
struct Control { char p0[0x27e4]; S32 mode; };
struct Links {
    GP(char) v[0x3a];
    void Set(int i, char* x) { v[i] = x; }
};
struct Swing {
    GP(Actor) owner;
    S32 f4;
    Links links;                         // +8
    GP(Control) ctl;                     // +0xf0
    char pf4[0x1c];
    char onA[0x10], onB[0x10], onC[0x10], onD[0x10];   // +0x110: event handlers
    S32 state;                           // +0x150
    GP(Hook) hook;                       // +0x154
    Vec3f dir;                           // +0x158
    GP(Actor) target;                    // +0x164
    Vec3f grip;                          // +0x168
    F32 timer;                           // +0x174
    S32 accepted;                        // +0x178
    F32 f17c, hintTime;
    S32 hints, hintOn, f18c;             // +0x184
    GP(char) reticle;                    // +0x190
    Vec3f aim;                           // +0x194
    S32 f1a0;
    char p1a4[0x10];
    Vec3f f1b4;
    F32 f1c0, f1c4, f1c8, yaw, f1d0, f1d4, roll, rollTo, rollRate, dist;   // +0x1c0
};
struct Clock { char p0[0x1c]; F32 dt, now; };
struct CamMode { char pad[0xc]; VS4(a) virtual S32 Id(); };
struct Cam {
    char p0[0x40];
    Vec3f pos;                           // +0x40
    M33 rot;
    char modes[0x10];                    // +0x70
    GP(CamMode) mode;
    int ModeId() { int id; if (!mode) id = 0; else id = mode->Id(); return id; }
};
struct Segment { Vec3f a, b; };
extern "C" {
extern Clock gTime;               // game clock
extern Vec3f lbl_803D6148;               // up vector
extern GP(char) gWater;            // terrain
extern GP(char) gSplashes;            // dynamic surfaces
void fn_80163C28(Swing*);
int fn_802DD678(void*, Segment*, Vec3f* hit, int);
int fn_802FC184(void*, Segment*, Vec3f* hit, int);
int ParticleEffect_Spawn(const char*, Vec3f*, int, int, int, float, float, int, float, float, int, int, int, int);
int Sfx_Play3D(const char*, Hook*, float, float, int);
int ParticleEmitter_Kill(char*);
char* CameraList_Find(char*, int);           // camera mode object by id
Vec3f* fn_80217588(char*);
Vec3f* fn_80217590(char*);
void fn_80217548(char*, const Vec3f&);
void fn_80217568(char*, const Vec3f&);
}
static inline void AddY(Vec3f& v, float k) { v.y += k; }
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline float Atan2(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (x > 0.0f) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(x, z);
}
static inline float Yaw(const Vec3f& v) { return Atan2(v.x, v.z); }
// Carried-object power, camera side (sibling of fn_801627EC). State 7: the object follows its target with a local
// offset. State 5: it has been thrown; when it comes down through the ground / water surface it splashes and the state
// goes to 13. While the camera is in mode 4 and the state is 5..9 or 11, the follow camera is placed behind the object
// along the throw direction at an eased distance (s+0x1e4), with an eased roll (s+0x1d8 toward s+0x1dc); and in mode 4
// the look-at point (s+0x194) is kept 4 units ahead of the camera.
extern "C" void fn_801632C4(Swing* s)
{
    if (s->state == 0 && LenSq(s->owner->vel) > 0.1f * 0.1f) fn_80163C28(s);
    if (s->state == 7) s->hook->pos = s->target->pos + s->grip * s->target->rot;
    if (s->state == 5) {
        Segment seg;
        Vec3f hit;
        Vec3f normal;                    // unused
        seg.a = s->hook->pos;
        seg.b = s->hook->pos;
        AddY(seg.a, 5.0f);
        if ((fn_802DD678(gWater, &seg, &hit, 0) || fn_802FC184(gSplashes, &seg, &hit, 0) != -1) && hit.y > s->hook->pos.y) {
            ParticleEffect_Spawn("SplashSm", &hit, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
            Sfx_Play3D("water_exit", s->hook, 0.5f, 0.0f, 0);
            s->state = 13;
            s->timer = gTime.now + 0.5f;
            s->hook->vel *= 0.25f;
        }
    }
    if (s->owner->cam->ModeId() == 4) {
        switch (s->state) {
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 11: {
            if (s->reticle) {
                ParticleEmitter_Kill(s->reticle);
                s->reticle = 0;
            }
            if (s->dist == 0.0f) s->dist = (s->owner->cam->pos - s->hook->pos).Length();
            switch (s->state) {
            case 5:
                s->dist -= gTime.dt;
                if (s->dist < 0.75f) s->dist = 0.75f;
                break;
            case 8:
            case 9:
                s->dist += gTime.dt * 20.0f;
                if (s->dist > 4.0f) s->dist = 4.0f;
                break;
            case 6:
            case 7:
                s->dist += gTime.dt * 20.0f;
                if (s->dist > 2.0f) s->dist = 2.0f;
                break;
            case 11:
                s->dist += gTime.dt * 20.0f;
                if (s->dist > 3.0f) s->dist = 3.0f;
                break;
            }
            char* view = CameraList_Find(s->owner->cam->modes, 4);
            fn_80217548(view, s->hook->pos - s->dir * s->dist);
            float step = s->rollRate * gTime.dt;
            if (s->roll < s->rollTo) {
                s->roll += step;
                if (s->roll > s->rollTo) s->roll = s->rollTo;
            } else if (s->roll > s->rollTo) {
                s->roll -= step;
                if (s->roll < s->rollTo) s->roll = s->rollTo;
            }
            M33 rot;
            rot.SetRotY(Yaw(s->dir));
            rot.RotateZ(s->roll);
            fn_80217568(view, lbl_803D6148 * rot);
            break;
        }
        }
    }
    if (s->owner->cam->ModeId() == 4) {
        char* view = CameraList_Find(s->owner->cam->modes, 4);
        s->aim = *fn_80217590(view) + *fn_80217588(view) * 4.0f;
    }
}
