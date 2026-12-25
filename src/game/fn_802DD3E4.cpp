#include "math/vec.h"
struct Actor { char p0[0x34]; Vec3f pos; char p40[0x24]; Vec3f vel; };
struct Mover { GP(Actor) actor; F32 maxSpeed, power; S32 fc; GP(Mover) next; };
struct Wind { GP(Vec3f) pos; GP(Vec3f) vel; F32 maxSpeed, power; S32 f10; GP(Wind) next; };
struct Field { char p0[0x3b4]; GP(Field) next; };
struct O { S32 f0; GP(Field) fields; char p8[0xc]; GP(Mover) movers; char p18[0xc]; GP(Wind) winds; };
struct Clock { char p0[0x1c]; F32 dt; char p20[0x1c]; S32 running; };
extern "C" {
extern Clock lbl_803D525C;
void fn_801BCD70(int);
void fn_801BCE44(int);
void fn_802E2010(Field*, Vec3f*, float);
void fn_802E2140(Field*, float, void*);
}
static inline float Clamp(float v, float lo, float hi)
{
    if (v < lo) return lo;
    if (!(v <= hi)) return hi;
    return v;
}
extern "C" void fn_802DD3E4(O* o, void* arg)
{
    float dt = lbl_803D525C.dt;
    if (!lbl_803D525C.running) return;
    fn_801BCD70(15);
    for (Mover* m = o->movers; m; m = m->next) {
        Vec3f vel = m->actor->vel;
        Vec3f& v = vel;
        v.y *= 0.25f;
        float t = Clamp(v.Length() / m->maxSpeed, 0.0f, 1.0f);
        if (!(__builtin_fabsf(t) < 1e-7f)) {
            float s = t * m->power;
            for (Field* f = o->fields; f; f = f->next) fn_802E2010(f, &m->actor->pos, s);
        }
    }
    for (Wind* w = o->winds; w; w = w->next) {
        float t;
        if (!w->vel) t = 1.0f;
        else t = Clamp(w->vel->Length() / w->maxSpeed, 0.0f, 1.0f);
        if (!(__builtin_fabsf(t) < 1e-7f)) {
            float s = t * w->power;
            for (Field* f = o->fields; f; f = f->next) fn_802E2010(f, w->pos, s);
        }
    }
    for (Field* f = o->fields; f; f = f->next) fn_802E2140(f, dt, arg);
    fn_801BCE44(15);
}
