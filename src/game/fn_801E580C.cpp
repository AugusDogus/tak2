#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
static inline float Y(const Vec3f& v) { return v.y; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void AddY(Vec3f& v, float y) { v.y += y; }
static inline void AddX(Vec3f& v, float y) { v.x += y; }
static inline void AddZ(Vec3f& v, float y) { v.z += y; }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
struct ActorBase {
    char p0[0x30];
    VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS6(g) virtual int IsFlying();   // slot 54
};
struct Path { S32 active; };
struct Actor : ActorBase {
    Vec3f pos;                      // 0x34
    Mtx33 rot;                      // 0x40
    Vec3f vel;                      // 0x64
    char p70[0x250 - 0x70];
    S32 f250;
    char p254[0x270 - 0x254];
    S32 f270;
    char p274[0x27c - 0x274];
    Vec3f world;                    // 0x27c
    Vec3f local;                    // 0x288
    char p294[0x3b8 - 0x294];
    S32 f3b8;
    char p3bc[0x4cc - 0x3bc];
    Vec3f move;                     // 0x4cc
    char p4d8[0x4f0 - 0x4d8];
    S32 f4f0;
    char p4f4[4];
    S32 avoid;                      // 0x4f8
    char p4fc[4];
    S32 grounded;                   // 0x500
    char p504[0x520 - 0x504];
    S32 f520;
    char p524[0x530 - 0x524];
    F32 friction;                   // 0x530
    F32 fallSpeed;                  // 0x534
    Path path;                      // 0x538
    char p53c[0x58c - 0x53c];
    F32 f58c;
    char p590[4];
    S32 f594;
    void UpdateWorld() { if (!f270) world = local * rot + pos; }
};
extern "C" {
Vec3f fn_801E5030(Actor*, float);
float fn_801F85D8(Actor*);
void fn_80206C10(Actor*, float);
void fn_801F9CA8(Actor*);
void MathUtil__AdvanceBallisticPath(Path*, Vec3f*, Vec3f*, float, float);
void fn_801E2C4C(Actor*, float);
}
// Moves the character for one step: sums the accelerations, then follows its ballistic path or integrates the velocity.
extern "C" void fn_801E580C(Actor* o, float dt)
{
    if (!o->f250) return;
    Vec3f v;
    Zero(v);
    if (o->avoid) v += fn_801E5030(o, dt);
    SetY(v, o->fallSpeed);
    float up = fn_801F85D8(o);
    if (!(up <= 0.0f)) AddY(v, up);
    if (!(o->f58c <= 0.0f) && !(Y(o->move) >= 2.0f)) v += o->move * -3.0f;
    fn_80206C10(o, dt);
    Path* p = &o->path;
    if (p->active) {
        if (o->f520) fn_801F9CA8(o);
        MathUtil__AdvanceBallisticPath(p, &o->pos, &o->vel, 0.0f, dt);
    } else if (!o->f594) {
        if (o->f4f0 && o->grounded) {
            float k = -o->friction;
            AddX(v, k * o->move.x);
            AddZ(v, k * o->move.z);
        }
        int on = 0;
        if (!o->IsFlying() && !o->f3b8) on = 1;
        if (on) o->vel = o->move + v * dt;
        fn_801E2C4C(o, dt);
    }
    o->UpdateWorld();
}
