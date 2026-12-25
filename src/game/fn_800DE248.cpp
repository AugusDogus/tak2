#include "port/types.h"
#include "math/vec.h"
extern "C" float sinf(float);   // sinf
extern "C" float cosf(float);   // cosf
struct M33 {
    F32 m[9];
    M33() {}
    M33& operator=(const M33& b) {
        m[0] = b.m[0]; m[1] = b.m[1]; m[2] = b.m[2];
        m[3] = b.m[3]; m[4] = b.m[4]; m[5] = b.m[5];
        m[6] = b.m[6]; m[7] = b.m[7]; m[8] = b.m[8];
        return *this;
    }
    void SetRotZ(float a) {
        float s = sinf(a);
        float c = cosf(a);
        m[0] = c; m[1] = s; m[2] = 0.0f;
        m[3] = -s; m[4] = c; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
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
    void RotateXr(float a);
};
struct RotX : M33 { RotX(float a) { SetRotX(a); } };
inline void M33::RotateXr(float a) { RotX r(a); Mul(r); }
struct Pad {
    S32 f0;
    F32 x, y;             // 0x04, 0x08 stick
};
struct Mission { S32 f0; S32 level; };
struct Game {
    char p0[0x3a0];
    GP(Mission) mission;  // 0x3a0
};
struct Level {
    char p0[0x20];
    U32 flags;            // 0x20
    char p24[0x34 - 0x24];
};
struct ModelDef { char p0[4]; U8 flags;
    int SetFlag(U8 f) { U8 old = flags; flags = old | f; return old; }
    void Restore(U8 old) { flags = old; }
};
struct Model {
    char p0[0xfc];
    GP(ModelDef) def;     // 0xfc
};
struct Projectile {
    char p0[0x64];
    Vec3f vel;            // 0x64
    char p70[0x80 - 0x70];
    GP(Model) model;      // 0x80
    void SetVel(const Vec3f& v) { Vec3f& d = vel; d.z = v.z; d.y = v.y; d.x = v.x; }
};
struct Cannon {
    char p0[0x40];
    M33 rot;              // 0x40
    char p64[0x82c - 0x64];
    GP(Pad) pad;          // 0x82c
    char p830[0x854 - 0x830];
    Vec3f angle;          // 0x854 pitch, yaw, roll
    S32 active;           // 0x860
    char p864[0x874 - 0x864];
    F32 turn;             // 0x874
    F32 tilt;             // 0x878
    F32 yaw;              // 0x87c
    char p880[0x88c - 0x880];
    S32 large;            // 0x88c
    char p890[0x894 - 0x890];
    S32 animating;        // 0x894
    F32 animTime;         // 0x898
    F32 arc;              // 0x89c
    F32 arcCentre;        // 0x8a0
    char p8a4[0x8ac - 0x8a4];
    S32 turnSound;        // 0x8ac
    S32 firing;           // 0x8b0
    S32 anim;             // 0x8b4
    F32 cooldown;         // 0x8b8
    char p8bc[0x8c0 - 0x8bc];
    S32 avatar;           // 0x8c0
};
extern "C" {
extern const F32 lbl_80406F88;           // pi / 180
extern F32 lbl_803D5278[];               // frame time
extern GP(Game) gWorld;            // game globals
extern Level gLevels[];             // level table
void fn_800933A8(Cannon*);
int fn_800DF054(Cannon*);
int fn_80066B3C(Game*);
int fn_80054618(Pad*, int, int);
int fn_801C0BA4(const char*, Cannon*, S32*);
int CActor_GetBoneMatrix(Cannon*, const char*, U8*);
Vec3f fn_8023BF5C(Cannon*, int);
Vec3f CActor_GetBonePos(Cannon*, int);
Projectile* fn_80099780(const char*, const char*, const char*, const char*, Vec3f*, int, float);
void fn_8020679C(Projectile*, const Vec3f*);
void fn_80204A04(Projectile*);
void ts_SetVarInt(Model*, int, const char*, int);
void* ParticleEmitter_Create(const char* name, Vec3f* pos, Vec3f*, Vec3f*, int, int, int, int, int);
int fn_80294D88(void*, float);
void fn_800939A8(Cannon*, int);
void** fn_800939CC(Cannon*, int);
void fn_800939F8(Cannon*, int);
void fn_80093A50(void* self, Vec3f* target, int mode, float time);
void SfxLoop_Stop(S32*);
}
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline float ToRad(float d) { return d * lbl_80406F88; }
static inline float ClampA(float v, float lo, float hi)
{
    if (!(v >= lo)) return lo;
    if (!(v <= hi)) return hi;
    return v;
}
static inline float ClampB(float v, float lo, float hi)
{
    if (v < lo) return lo;
    if (!(v <= hi)) return hi;
    return v;
}
// Chicken cannon turret per frame: stick input turns it (yaw +0x858 within its arc, pitch +0x854 clamped), the fire
// button either shoots a chicken projectile from the "cannon" bone (levels flagged 0x80) or starts the ride launch, the
// turning sound follows the stick, and the body matrix is rebuilt as Rz(roll) * Rx(pitch) * Ry(yaw).
extern "C" void fn_800DE248(Cannon* o)
{
    fn_800933A8(o);
    float dt = lbl_803D5278[0];
    if (o->animating) {
        o->animTime += dt;
        if (!(o->animTime <= 0.3f)) fn_800DF054(o);
    }
    if (!o->active) return;
    if (o->pad && fn_80066B3C(gWorld)) {
        o->turn = -o->pad->x;
        o->tilt = o->pad->y;
        if (o->cooldown == 0.0f && !o->firing && fn_80054618(o->pad, 1, 1)) {
            if (!o->large) {
                o->anim = 0x3b;
                fn_801C0BA4("elec_bang", o, 0);
            } else {
                o->anim = 0x3c;
                fn_801C0BA4("elec_bang", o, 0);
            }
            o->firing = 1;
        } else if ((gLevels[gWorld->mission->level].flags & 0x80) && o->firing && o->cooldown == 0.0f) {
            o->firing = 0;
            o->cooldown = 0.125f;
            U8 bone;
            CActor_GetBoneMatrix(o, "cannon", &bone);
            Vec3f base = fn_8023BF5C(o, bone);
            Vec3f tip = CActor_GetBonePos(o, bone);
            Projectile* proj = fn_80099780("chicken", "chicken", "", "environ\\chicken\\chickenProjectile.adb", &base, -1, Y(o->angle));
            Vec3f vel = (tip - base) * 45.0f;
            proj->SetVel(vel);
            Vec3f size(1.5f, 1.5f, 1.5f);
            fn_8020679C(proj, &size);
            fn_80204A04(proj);
            U8 old = proj->model->def->SetFlag(2);
            ts_SetVarInt(proj->model, 3, "avatarID", o->avatar);
            proj->model->def->Restore(old);
            Vec3f up(0.0f, 2.0f, 0.0f);
            Vec3f dir = tip - base;
            fn_80294D88(ParticleEmitter_Create("ChickCanShoot", &tip, &up, &dir, 0, 0, 1, 0, -1), 1.0f);
        } else if (o->firing && o->cooldown == 0.0f) {
            o->firing = 0;
            o->cooldown = 1.0f;
            fn_800939A8(o, o->anim);
            fn_800939CC(o, o->anim);
            fn_800939F8(o, 1);
            fn_80093A50(o, 0, 0, 10.0f);
        } else if (!(o->cooldown <= 0.0f)) {
            o->cooldown -= dt;
            if (!(o->cooldown >= 0.0f)) o->cooldown = 0.0f;
        } else if (!(o->cooldown >= 0.0f)) {
            o->cooldown += dt;
            if (!(o->cooldown <= 0.0f)) o->cooldown = 0.0f;
        }
    } else {
        o->tilt = o->turn = 0.0f;
    }
    if ((o->turn != 0.0f || o->tilt != 0.0f) && !o->turnSound) {
        fn_801C0BA4("cannon_turn", o, &o->turnSound);
    } else if (o->turn == 0.0f && o->tilt == 0.0f && o->turnSound) {
        SfxLoop_Stop(&o->turnSound);
        o->turnSound = 0;
    }
    float turn = o->turn * 0.9f;
    SetY(o->angle, Y(o->angle) + turn * dt);
    float tilt = o->tilt * 0.6f;
    o->angle.x += tilt * dt;
    o->angle.x = ClampA(o->angle.x, -0.75f, 0.53f);
    if (!(o->arc >= 360.0f)) {
        float half = ToRad(o->arc * 0.5f);
        SetY(o->angle, ClampB(Y(o->angle), o->arcCentre - half, o->arcCentre + half));
    }
    o->rot.SetRotZ(Z(o->angle));
    o->rot.RotateXr(o->angle.x);
    { M33 t; M33& r = t; r.SetRotY(Y(o->angle)); o->rot.Mul(r); }
    o->yaw = Y(o->angle);
}
