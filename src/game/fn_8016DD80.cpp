#include "port/types.h"
#include "game/vtab.h"
extern "C" float sqrtf(float x);  // sqrtf
extern "C" const F32 lbl_80406F88;       // degrees to radians
static inline bool IsZero(float f, float ref)
{
    unsigned e = (*(unsigned*)&f >> 23) & 0xff;
    if (e != 0) return ((*(unsigned*)&ref >> 23) & 0xff) >= e + 127;
    return true;
}
// math/vec.h with operators that read through getters: the number of RTL insns in the debug block decides where the
// compiler flushes its CSE table (after 1000 insns); of the forms tried, only this one puts the flush where retail has it.
struct Vec3f {
    F32 x, y, z;
    float X() const { return x; }
    float Y() const { return y; }
    float Z() const { return z; }
    Vec3f() {}
    Vec3f(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    Vec3f operator+(const Vec3f& o) const { return Vec3f(X() + o.X(), Y() + o.Y(), Z() + o.Z()); }
    Vec3f operator-(const Vec3f& o) const { return Vec3f(X() - o.X(), Y() - o.Y(), Z() - o.Z()); }
    Vec3f operator*(const Vec3f& o) const { return Vec3f(x * o.x, y * o.y, z * o.z); }
    Vec3f operator*(float s) const { return Vec3f(X() * s, Y() * s, Z() * s); }
    Vec3f operator*=(float s) { *this = *this * s; return *this; }
    float Sum() const { return x + y + z; }
    const Vec3f& Ref() const { return *this; }
    float Length() const { return sqrtf((*this * *this).Ref().Sum()); }
    void Normalize() { float l = Length(); if (!IsZero(l, 1.0f)) *this *= 1.0f / l; }
};
static inline float Abs(float x) { return __builtin_fabs(x); }
static inline void SetRad(Vec3f& d, const Vec3f& a) { d.Set(a.x * lbl_80406F88, a.y * lbl_80406F88, a.z * lbl_80406F88); }
struct M4 {
    F32 m[16];
    Vec3f Right() const { return Vec3f(m[0], m[1], m[2]); }
    Vec3f Up() const { return Vec3f(m[4], m[5], m[6]); }
};
struct Cam { char pad[0x5c]; S32 airborne; void SetAirborne(int v) { if (v) v = 1; airborne = v; } };
struct CamMgr { char pad[0x70]; char modes[1]; };
struct Model;
struct Player {
    char pad0[0x34];
    Vec3f pos;                           // +0x34
    char pad40[0x64 - 0x40];
    Vec3f vel;                           // +0x64
    char pad70[0x80 - 0x70];
    GP(Model) model;                     // +0x80
    char pad84[0x8c - 0x84];
    S32 mortal, health;                  // +0x8c
    char pad94[0x114 - 0x94];
    F32 frozen;                          // +0x114
    char pad118[0x330 - 0x118];
    GP(char) pad;                        // +0x330
    char pad334[0x36c - 0x334];
    F32 heading;                         // +0x36c
    char pad370[0x5bc4 - 0x370];
    GP(CamMgr) cams;                     // +0x5bc4
    char pad5bc8[0x633c - 0x5bc8];
    S32 effect, effect2;                 // +0x633c
    char pad6344[0x6360 - 0x6344];
    GP(char) trail;                      // +0x6360
    char pad6364[0x6370 - 0x6364];
    F32 fade;                            // +0x6370
    int Dead() const { int d = 0; if (mortal && health <= 0) d = 1; return d; }
};
struct Anim {
    char pad[0x14];
    virtual void s0(); virtual Vec3f Pos(float t); virtual Vec3f Dir(float t); VS4(f) virtual void Refresh();
};
struct Tracker {                         // trick tracker
    S32 state;
    GP(Anim) anim;
    Vec3f ang;                           // +8 degrees
    char pad14[0x4c - 0x14];
    S32 m4c;
    char pad50[0x180 - 0x50];
    S32 lanes;                           // +0x180 address of the lane table
    Anim* Current() const { return anim; }
    void Clear() { m4c = 0; }
    const Vec3f& Ang() const { return ang; }
};
struct Result { U32 flags; S32 r[4]; };
struct Ride {
    GP(Player) player;
    char pad4[0x748 - 4];
    char label[0x934 - 0x748];           // +0x748
    F32 m934, m938;
    S32 m93c, m940, m944, m948;
    char pad94c[0x954 - 0x94c];
    S32 grounded, m958, wasGrounded, m960, m964, m968;   // +0x954
    char pad96c[0x994 - 0x96c];
    S32 boostSound;                      // +0x994
    char pad998[0x9d8 - 0x998];
    F32 turn;                            // +0x9d8
    char pad9dc[0xa00 - 0x9dc];
    F32 airTime;                         // +0xa00
    S32 ma04, flipped;
    char pada0c[0xa14 - 0xa0c];
    S32 boosting;                        // +0xa14
    F32 boost;                           // +0xa18
    char pada1c[0xa54 - 0xa1c];
    F32 maxLean, lean;                   // +0xa54
    Tracker tracker;                     // +0xa5c
    Vec3f rad;                           // +0xbe0
    char padbec[0xc4c - 0xbec];
    Vec3f points[7];                     // +0xc4c
    F32 dist[7];                         // +0xca0
    Vec3f normal;                        // +0xcbc
    char padcc8[0xcfc - 0xcc8];
    S32 finished, done;                  // +0xcfc
};
struct Owner { char pad[0xc]; VS4(a) virtual int Kind(); };
struct Mode { char pad[0x80]; GP(Owner) cur; int Kind() { if (!cur) return 0; return cur->Kind(); } };
struct Level { S32 pad, id; };
struct World { char pad[0x3a0]; GP(Level) level; };
extern "C" {
extern GP(Mode) gCameraMgr;
extern GP(World) gWorld;
extern GP(char) gGame;
extern const F32 lbl_80406F68, lbl_80406F6C, lbl_80406F8C;   // pi, 2 pi, radians to degrees
extern F32 lbl_80405154, lbl_80405158;
extern S32 lbl_8040515C, lbl_8040514C;
extern char lbl_803E0370[], lbl_803A369C[];
extern Vec3f lbl_803C6400, lbl_803C640C, lbl_803C6418, lbl_803C6424, lbl_803C6430, lbl_803C643C, lbl_803C6448, lbl_803C6454;
void fn_80055000(char*, const char*, int);
void fn_80177BD4(Tracker*);
void fn_801784C4(Tracker*);
void CTextItem_SetText(char*, const char*);
void CMenuItem_Draw(char*);
int Emitter__Deactivate(int);
void fn_801742F0(Ride*);
void fn_801757F4(Ride*, Vec3f*, float, float, int);
void fn_80174AEC(Ride*, float);
Cam* CameraList_Find(char*, int);
void fn_801BDA74(const Vec3f&, const Vec3f&, int);   // in a1=3 a2=3
void fn_801BDB48(const Vec3f*, int, float);   // in a1=3
Anim* fn_8016AB04(Anim*);
float CPath_GetLength(Anim*);
int fn_80119BE8(char*, int);
void fn_80174C48(Ride*, float);
void CActor_SetAnimScriptVarInt(Player*, const char*, int, int);
void fn_80170A74(Ride*, M4*);   // out a2=16
void fn_802F3A24(char*, int, float, float);
int Sfx_Play3D(const char*, Player*, float, float, S32*);
int Emitter__Activate(int);
int ParticleEffect_Spawn(const char*, Vec3f*, Vec3f*, F32*, int, float, float, int, float, float, int, int, int, int);   // in a3=3 a4=1
void DisplayShake__Reset(char*);
void SfxLoop_Stop(S32*);
void fn_801782CC(Tracker*);
void fn_801782D8(Tracker*, char*);
int sprintf(char*, const char*, ...);   // out a1=4
void fn_802D3300(char*, int, int, int, int);
void fn_80175140(Ride*, Model*, float);
void fn_80178F1C(Tracker*, float, Result*, char*);   // out a2=5
void fn_8016F3B0(Ride*, Result*, float);        // in a2=5
void fn_80177F34(Tracker*, float, int);
void fn_801791CC(Tracker*, float, Result*, char*, Vec3f*, Vec3f*, Vec3f*, Vec3f*, int);   // out a2=5 in a4=3 a5=3 a6=3 a7=3
void fn_80175B5C(Ride*, Model*, float);
void fn_80179028(Tracker*, float, Result*, char*, Vec3f*, Vec3f*, Vec3f*, Vec3f*);   // out a2=5 in a4=3 a5=3 a6=3 a7=3
void fn_80178038(Tracker*, int, float);
void fn_8016F8F8(Ride*, const Vec3f&);
void fn_80170520(Ride*, float);
void fn_802F5A18(char*, Vec3f*, Vec3f*, int);
}
static inline void AddY(Vec3f& v, float d) { v.y += d; }
static inline void SubY(Vec3f& v, float d) { v.y -= d; }
static inline bool SameSign(float a, float b)
{
    if (a == 0.0f || b == 0.0f) return true;
    if (a < 0.0f && b < 0.0f) return true;
    return a > 0.0f && b > 0.0f;
}
static inline float WrapPi(float a)
{
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
// Per-frame update of the snowboard ride (s; *s = player): nothing while the screen fades or the ride is over, a dead or
// frozen player only falls, debug mode 1 draws the lane animations. Otherwise: lean limit, ground contact, the boost
// (sound, effect, lane table), the air time label, the trick tracker for air and ground, and the trail.
extern "C" void fn_8016DD80(Ride* s, float dt)
{
    Result res;
    Vec3f up, normal, right, pos;
    M4 m;
    if (gCameraMgr->Kind() == 0xb && s->m940 == 0) {
        s->m940 = 1;
        int id = gWorld->level->id;
        if (id > 0x18)
            if (id <= 0x1b) fn_80055000(gGame + 0x15c, "SnowPathCameraStarted", 1);
    }
    if (s->player->fade > 0.0f) return;
    if (s->done) return;
    if (s->finished && s->grounded) {
        Tracker* t = &s->tracker;
        char* label = s->label;
        fn_80177BD4(t);
        fn_801784C4(t);
        CTextItem_SetText(label, "");
        CMenuItem_Draw(label);
        if (s->player->effect) Emitter__Deactivate(s->player->effect);
        if (s->player->effect2) Emitter__Deactivate(s->player->effect2);
        s->done = 1;
    }
    if (s->player->frozen != 0.0f || s->player->Dead()) {
        AddY(s->player->pos, s->player->vel.y * dt);
        SubY(s->player->vel, dt * 9.8f);
        return;
    }
    s->tracker.Clear();
    Model* model = s->player->model;
    if (s->m948) return;
    fn_801742F0(s);
    if (lbl_8040514C == 0 && s->m944 == 0) {
        if (SameSign(s->turn, s->lean) && Abs(s->turn) > 0.25f) {
            float max = lbl_80406F88 * 180.0f;
            float rate = max - lbl_80406F88 * 60.0f;
            float half = dt * 0.5f;
            s->maxLean += rate * half * Abs(s->turn);
            if (s->maxLean > max) s->maxLean = max;
        }
        if (s->grounded && s->tracker.state != 2) {
            if (s->wasGrounded) fn_801757F4(s, &s->normal, s->player->heading, dt, 1);
            else fn_801757F4(s, &s->normal, s->player->heading, dt, 1);
        }
        fn_80174AEC(s, dt);
    }
    CameraList_Find(s->player->cams->modes, 14)->SetAirborne(s->tracker.state);
    fn_801742F0(s);
    if (lbl_8040514C == 1) {
        Vec3f x(1.0f, 0.0f, 0.0f), y(0.0f, 1.0f, 0.0f), z(0.0f, 0.0f, 1.0f);
        fn_801BDA74(lbl_803C6400, lbl_803C640C, 1);
        fn_801BDA74(lbl_803C6400 - x * 0.25f, lbl_803C6400 + x * 0.25f, 2);
        fn_801BDA74(lbl_803C6400 - y * 0.25f, lbl_803C6400 + y * 0.25f, 2);
        fn_801BDA74(lbl_803C6400 - z * 0.25f, lbl_803C6400 + z * 0.25f, 2);
        fn_801BDA74(lbl_803C6418, lbl_803C6424, 0);
        fn_801BDA74(lbl_803C6418 - x * 0.25f, lbl_803C6418 + x * 0.25f, 2);
        fn_801BDA74(lbl_803C6418 - y * 0.25f, lbl_803C6418 + y * 0.25f, 2);
        fn_801BDA74(lbl_803C6418 - z * 0.25f, lbl_803C6418 + z * 0.25f, 2);
        fn_801BDA74(lbl_803C6430, lbl_803C643C, 2);
        fn_801BDA74(lbl_803C6430 - x * 0.25f, lbl_803C6430 + x * 0.25f, 2);
        fn_801BDA74(lbl_803C6430 - y * 0.25f, lbl_803C6430 + y * 0.25f, 2);
        fn_801BDA74(lbl_803C6430 - z * 0.25f, lbl_803C6430 + z * 0.25f, 2);
        fn_801BDA74(lbl_803C6448, lbl_803C6454, 2);
        fn_801BDA74(lbl_803C6448 - x * 0.25f, lbl_803C6448 + x * 0.25f, 2);
        fn_801BDA74(lbl_803C6448 - y * 0.25f, lbl_803C6448 + y * 0.25f, 2);
        fn_801BDA74(lbl_803C6448 - z * 0.25f, lbl_803C6448 + z * 0.25f, 2);
        Anim* anim = s->tracker.Current();
        if (!anim) return;
        Anim* a = anim;                  // the animation and its partner (fn_8016AB04)
        a->Refresh();
        fn_8016AB04(a)->Refresh();
        lbl_80405154 += lbl_80405158 * dt;
        if (lbl_80405154 > CPath_GetLength(a)) lbl_80405154 = 0.0f;
        if (lbl_80405154 > CPath_GetLength(fn_8016AB04(a))) lbl_80405154 = 0.0f;
        {
            Vec3f p, d;
            p = anim->Pos(lbl_80405154);
            d = anim->Dir(lbl_80405154);
            fn_801BDA74(p, p + d, 0);
            fn_801BDB48(&p, 0, 0.1f);
        }
        a = fn_8016AB04(anim);
        {
            Vec3f p, d;
            p = a->Pos(lbl_80405154);
            d = a->Dir(lbl_80405154);
            fn_801BDA74(p, p + d, 0);
            fn_801BDB48(&p, 0, 0.1f);
        }
        if (fn_80119BE8(s->player->pad, 15)) lbl_80405158 *= 0.95f;
        if (fn_80119BE8(s->player->pad, 13)) lbl_80405158 *= 1.05f;
        if (fn_80119BE8(s->player->pad, 12)) lbl_8040515C ^= 1;
        if (lbl_80405158 < 0.0f) lbl_80405158 = 0.0f;
        if (lbl_80405158 > 20.0f) lbl_80405158 = 20.0f;
        return;
    }
    if (s->m944 == 0) {
        fn_80174C48(s, dt);
        CActor_SetAnimScriptVarInt(s->player, "onGround", s->grounded, 0);
        fn_80170A74(s, &m);
        pos = s->player->pos;
        up = m.Up();
        right = m.Right();
        normal = s->normal;
        if (s->boost > 0.0f && s->m964 == 0) {
            if (!s->boosting) {
                fn_802F3A24(lbl_803E0370, 2, 9999.0f, 1.0f);
                Sfx_Play3D("turbo", s->player, 1.0f, 1.0f, &s->boostSound);
                if (s->player->effect2) Emitter__Activate(s->player->effect2);
                Vec3f v; v = s->player->vel;
                F32 len = v.Length();
                v.Normalize();
                if (len < 0.001f)
                    ParticleEffect_Spawn("Turbo", &s->player->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
                else
                    ParticleEffect_Spawn("Turbo", &s->player->pos, &v, &len, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
                s->boosting = 1;
            }
        }
        if (!(s->boost > 0.0f) || s->m964) {
            if (s->boosting) {
                s->boost = 0.0f;
                DisplayShake__Reset(lbl_803E0370);
                SfxLoop_Stop(&s->boostSound);
                if (s->player->effect2) Emitter__Deactivate(s->player->effect2);
                s->boosting = 0;
            }
        }
        if (s->boost > 0.0f && s->tracker.lanes != (int)PORT_ADDR(lbl_803A369C)) {
            fn_801782CC(&s->tracker);
            fn_801782D8(&s->tracker, lbl_803A369C);
            s->tracker.lanes = (int)PORT_ADDR(lbl_803A369C);
        }
        if (!s->grounded) {
            if (s->m93c) {
                char text[16];
                s->airTime += dt;
                int sec = (int)s->airTime;
                sprintf(text, "%d:%02d", sec, (int)((s->airTime - (float)sec) * 100.0f));
                char* label = s->label;
                fn_802D3300(label, 0xff, 0xff, 0x20, 0xff);
                if (gWorld->level->id == 0x1b) CTextItem_SetText(label, text);
                CMenuItem_Draw(label);
                s->m938 = 0.0f;
            }
            fn_80175140(s, model, dt);
            fn_80178F1C(&s->tracker, dt, &res, s->player->pad);
            fn_8016F3B0(s, &res, dt);
        } else {
            s->m93c = 1;
            s->ma04 = 0;
            if (!s->wasGrounded) {
                float a = Abs(WrapPi(s->tracker.Ang().y * lbl_80406F88) * lbl_80406F8C);
                if (a > 90.0f && s->tracker.state != 2 && s->tracker.state != 3) {
                    if (s->tracker.Ang().y < 0.0f) fn_80177F34(&s->tracker, s->tracker.Ang().y + 180.0f, 1);
                    else fn_80177F34(&s->tracker, s->tracker.Ang().y - 180.0f, 1);
                    s->flipped ^= 1;
                }
                fn_801791CC(&s->tracker, dt, &res, s->player->pad, &pos, &up, &right, &normal, 0);
                fn_8016F3B0(s, &res, dt);
            }
            s->m938 += dt;
            if (s->m938 > 5.0f) {
                char* label = s->label;
                CTextItem_SetText(label, "");
                CMenuItem_Draw(label);
            }
            if (s->airTime > 0.0f) {
                s->airTime = (float)(int)(s->airTime * 100.0f);
                s->m934 += s->airTime * 0.01f;
                char* label = s->label;
                fn_802D3300(label, 0x20, 0xff, 0x20, 0xff);
                CMenuItem_Draw(label);
                s->m938 = 0.0f;
            }
            s->airTime = 0.0f;
            fn_80175B5C(s, model, dt);
            fn_80179028(&s->tracker, dt, &res, s->player->pad, &pos, &up, &right, &normal);
            fn_8016F3B0(s, &res, dt);
        }
    }
    fn_80178038(&s->tracker, 1, dt);
    int on = 0;
    SetRad(s->rad, s->tracker.ang);
    fn_8016F8F8(s, s->rad);
    fn_80170520(s, dt);
    if (s->grounded && !s->m964 && !s->m968) on = 1;
    if (s->tracker.state && s->tracker.Current()) on = 0;
    if (on) {
        Vec3f v; v = s->player->vel;
        if (s->m960 && s->dist[3] < 5000.0f) fn_802F5A18(s->player->trail, &s->points[3], &v, 1);
        else fn_802F5A18(s->player->trail, &s->points[3], &v, 0);
    }
    if (s->boost > 0.0f) s->boost -= dt;
    if (s->boost < 0.0f) s->boost = 0.0f;
    s->m960 = on;
    s->wasGrounded = s->grounded;
}
