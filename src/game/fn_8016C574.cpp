#include "port/types.h"
#include "math/vec.h"
extern "C" const F32 lbl_80406F68, lbl_80406F88;   // pi, degrees to radians
extern "C" float atan2f(float, float);   // atan2f
extern "C" float cosf(float);          // cosf
static inline Vec3f operator-(const Vec3f& a) { return Vec3f(-a.x, -a.y, -a.z); }
static inline float Rad(float d) { return d * lbl_80406F88; }
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline float AddDot(float c, float k, const Vec3f& a, const Vec3f& b) { return c + k * Dot(a, b); }
static inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b)
{
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { Vec3f r; SetCross(r, a, b); return r; }
static inline Vec3f MulT(const Vec3f& v, const Mtx33& M)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
static inline float Atan2(float y, float x)
{
    if (x == 0.0f) {
        if (y == 0.0f) return 0.0f;
        if (!(y <= 0.0f)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(y, x);
}
struct Rot : Mtx33 {
    Vec3f Row(int k) const { return Vec3f(m[k * 3], m[k * 3 + 1], m[k * 3 + 2]); }
};
struct Model;
struct Player {
    char pad0[0x34];
    Vec3f pos;                           // +0x34
    Rot rot;                             // +0x40
    char pad64[0x80 - 0x64];
    GP(Model) model;                     // +0x80
    char pad84[0x330 - 0x84];
    GP(char) pad;                        // +0x330
};
struct Tracker { S32 state; GP(char) anim; int Idle() { return anim == 0; } char pad8[0x190 - 8]; };
struct Ride {
    GP(Player) player;
    char pad4[0x954 - 4];
    S32 grounded, m958;                  // +0x954
    char pad95c[0x9e8 - 0x95c];
    F32 maxSpeed;                        // +0x9e8
    char pad9ec[0xa08 - 0x9ec];
    S32 flipped;                         // +0xa08
    char pada0c[0xa18 - 0xa0c];
    F32 boost;                           // +0xa18
    char pada1c[0xa2c - 0xa1c];
    F32 ma2c;                            // +0xa2c
    char pada30[0xa5c - 0xa30];
    Tracker tracker;                     // +0xa5c
    Vec3f velocity;                      // +0xbec
};
struct TypeId { U32 value, mask; };
struct Actor { U32 type; int IsA(const TypeId* t) { return (type & t->mask) == t->value; } };
struct Contact { char pad0[0x18]; GP(Ride) a; };
struct Surface { S32 m0; F32 rough; };
extern "C" {
extern GP(char) lbl_8040513C;            // surface table
extern TypeId kClass_Pickup[];
int Contact__GetPlane(Contact*, Vec3f*, Vec3f*);    // out a2=3 a3=3
void fn_802C2FD8(Contact*, Vec3f*, Vec3f*, U8*, U8*);   // in a2=3 a3=3 out a4=1 a5=1
Surface* fn_80149DD0(char* t, int k, int b);
int fn_80172760(Ride*, Surface*);
int fn_801727C0(Ride*, Surface*);
Vec3f fn_80171310(Ride*, int);           // world velocity
Vec3f fn_80171170(Ride*);
Vec3f fn_801711D0(Ride*);
int ts_GetCurrentScript(Model*, int);
void fn_80177154(Ride*, float);
void fn_8017854C(Tracker*, float, char*);
void fn_801784C4(Tracker*);
void fn_80177E74(Tracker*, int, float);
void AvatarSetScriptVarFloat(Player*, const char*, float, int);
int CAvatar_StartAnimation(Player*, int, int, int, int, int);
int Sfx_Play3D(const char*, Player*, float, float, int);
void fn_80173DE4(Ride*, Vec3f, Vec3f);
}
// Rider hits something (contact c): a fast, nearly head-on impact (within 40 degrees, speed over 10) throws the rider off
// against the surface ("d_wallsplat", snap to the contact, animation, bounce); otherwise, for a rough surface, the lateral
// speed is converted into a slide along the surface tangent.
extern "C" void fn_8016C574(Ride* s, Actor* other, Contact* c)
{
    PORT_TEMP0(Vec3f, at);
    PORT_TEMP0(Vec3f, n);
    if (!Contact__GetPlane(c, &at, &n)) return;
    Vec3f fwd, side, top, up, tan, vel;
    PORT_TEMP0(U8, ka);
    PORT_TEMP0(U8, kb);
    Vec3f* out;                          // the vector being computed: slide tangent, then local velocity
    fn_802C2FD8(c, &at, &n, &ka, &kb);
    int id;
    if (s == c->a) id = ka;
    else id = kb;
    Surface* surf = fn_80149DD0(lbl_8040513C, s->m958, id);
    if (!fn_80172760(s, surf) && fn_801727C0(s, surf)) return;
    if (fn_80172760(s, surf)) {
        s->boost = 0.0f;
        s->ma2c = 0.0f;
    }
    fwd = s->player->rot.Row(0);
    up.Set(0.0f, 1.0f, 0.0f);
    tan = Cross(fwd, up);
    side = Cross(up, tan);
    NormFast(side);
    tan = Cross(n, up);
    top = Cross(up, tan);
    NormFast(top);
    float speed;
    vel = fn_80171310(s, 0);
    if (Dot(vel, vel) < 0.001f) {
        vel = fwd;
        speed = s->velocity.x;
    } else {
        speed = vel.Length();
        NormFast(vel);
    }
    Tracker* tr = &s->tracker;
    float facing = Dot(vel, n);
    if (facing < -cosf(Rad(40.0f)) && speed > 10.0f && tr->Idle()) {
        if (other->IsA(kClass_Pickup)) return;
        if ((U8)ts_GetCurrentScript(s->player->model, 0) == 6) return;
        Vec3f w = fn_80171310(s, 0);
        float one = 1.0f;
        float r = w.Length() / s->maxSpeed;
        if (r > one) r = one;
        if (r < 0.1f) r = 0.1f;
        fn_80177154(s, r * 4.0f);
        Vec3f loc = MulT(at - s->player->pos, s->player->rot);
        float yaw = Atan2(-n.x, -n.z);
        fn_8017854C(tr, 0.0f, s->player->pad);
        fn_801784C4(tr);
        fn_80177E74(tr, 0, 0.0f);
        fn_80177E74(tr, 1, 0.0f);
        fn_80177E74(tr, 2, 0.0f);
        if (s->flipped) fn_80177E74(tr, 1, -85.0f);
        else fn_80177E74(tr, 1, 85.0f);
        s->player->pos = at - loc * s->player->rot;
        s->player->pos += n * 0.01f;
        AvatarSetScriptVarFloat(s->player, "sinWallAngle", __builtin_fabs(n.y), 0);
        CAvatar_StartAnimation(s->player, 0x2500, 1, 0, 0, 1);
        Sfx_Play3D("d_wallsplat", s->player, 1.0f, 0.0f, 0);
        fn_80173DE4(s, -n, up);
    } else if (tr->anim == 0 && surf->rough > 1.0f) {
        Mtx33 m;
        Vec3f v, t, x, a, b;
        Vec3f y(0.0f, 1.0f, 0.0f);
        v = fn_80171310(s, 1);
        float len = v.Length();
        if (len < 0.001f) v = s->player->rot.Row(0);
        else NormFast(v);
        x = Cross(n, v);
        out = &t;
        *out = Cross(x, n);
        float along = len * Dot(t, v);
        a = fn_80171170(s);
        b = fn_801711D0(s);
        out = &s->velocity;
        out->x = along * Dot(t, a);
        out->z = along * Dot(t, b);
        if (s->grounded) {
            out->x = AddDot(out->x, out->y, y, a);
            out->z = AddDot(out->z, out->y, y, b);
            out->y = 0.0f;
        }
    }
}
