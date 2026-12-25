#include "port/types.h"
#include "math/vec.h"
struct Power;
extern "C" {
extern const F32 lbl_80406F70;           // pi / 2
extern F32 lbl_803D5278[];               // frame time
int fn_8011A730(Power*);                 // sprint requested
int fn_8011B0F8(Power*, int, float);     // spend power
float fn_80182684(Power*, int);          // power left
}
struct Rot : Mtx33 {
    Vec3f Right() const { return Vec3f(m[0], m[1], m[2]); }
    Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); }
};
static inline Vec3f operator-(const Vec3f& a) { return Vec3f(-a.x, -a.y, -a.z); }
static inline int CanPay(Power* p, float cost) { return !(fn_80182684(p, 0x14) < cost); }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetZ(Vec3f& v, float z) { v.z = z; }
struct Player {
    char pad0[0x34];
    Vec3f pos;                           // +0x34
    Rot rot;                             // +0x40
    char pad64[0x2ec - 0x64];
    F32 sprintCost;                      // +0x2ec
    char pad2f0[0x5bf8 - 0x2f0];
    GP(Power) power;                     // +0x5bf8
};
struct Body {
    char pad0[0x6b8];
    S32 pitchOn; F32 pitch, pitchRate;   // +0x6b8
    char pad6c4[0x6d4 - 0x6c4];
    S32 rollOn; F32 roll, rollRate;      // +0x6d4
    S32 velOn; Vec3f vel;                // +0x6e0
    void SetPitch(float a, float r)
    {
        pitchOn = 1;
        if (!(a >= -lbl_80406F70)) pitch = -lbl_80406F70;
        else if (!(a <= lbl_80406F70)) pitch = lbl_80406F70;
        else pitch = a;
        pitchRate = r;
    }
    void SetRoll(float a, float r) { rollOn = 1; roll = a; rollRate = r; }
    void SetVel(const Vec3f& v) { velOn = 1; vel = v; }
};
struct State {
    GP(Player) player;
    char pad4[0xf0 - 4];
    GP(Body) body;                       // +0xf0
    char padf4[0x138 - 0xf4];
    F32 rate;                            // +0x138
    char pad13c[0x1bc - 0x13c];
    S32 unbound;                         // +0x1bc
};
// Player state (flying carpet style free flight in a fixed arena): the stick (sx, sy) sets the body's pitch and roll
// targets (a quarter of pi/2 per unit) and the wanted velocity (forward * sy - right * sx) * speed (2, or 4 while
// sprinting on power 0x14). Unless unbound the flight is kept inside x in [-52.5, -45] and z in [-108.5, -103] at
// height 60.
extern "C" void fn_8017BCDC(State* s, float sx, float sy)
{
    float speed = 2.0f;
    if (fn_8011A730(s->player->power)) {
        if (CanPay(s->player->power, s->player->sprintCost)) {
            speed = 4.0f;
            fn_8011B0F8(s->player->power, 0, s->player->sprintCost * lbl_803D5278[0]);
        }
    }
    s->body->SetPitch(sy * lbl_80406F70 * 0.25f, s->rate);
    Vec3f v = s->player->rot.Fwd() * sy;
    v += -s->player->rot.Right() * sx;
    v *= speed;
    if (!s->unbound) {
        if (!(s->player->pos.x <= -45.0f) && !(v.x <= 0.0f)) v.x = 0.0f;
        if (!(s->player->pos.x >= -52.5f) && !(v.x >= 0.0f)) v.x = 0.0f;
        if (!(s->player->pos.z <= -103.0f) && !(Z(v) <= 0.0f)) SetZ(v, 0.0f);
        if (!(s->player->pos.z >= -108.5f) && !(Z(v) >= 0.0f)) SetZ(v, 0.0f);
        s->player->pos.y = 60.0f;
    }
    s->body->SetVel(v);
    s->body->SetRoll(sx * lbl_80406F70 * 0.25f, s->rate);
}
