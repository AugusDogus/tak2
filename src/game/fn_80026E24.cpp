#include "port/types.h"
#include "math/vec.h"
struct Kind { char pad[0xa]; S16 kind; };
struct Model { char pad[0xf0]; GP(Kind) kind; };
struct Actor {
    char pad0[0x34];
    Vec3f pos;
    char pad40[0x80 - 0x40];
    GP(Model) model;
    char pad84[0x32c - 0x84];
    S32 state;
};
extern "C" {
Actor* ts_PopInt(void*, void*);
Mtx33* fn_8020D210(Mtx33*, Vec3f* dir, int, int, int);    // look-along matrix constructor, returns this
void fn_8010F408(Actor*, Vec3f*, float);
void fn_8010F474(Actor*, Vec3f*, float);
}
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }

// Script (thrower, target): jump the thrower to a point in front of the target (distance
// depends on the target model's kind 0x400), then land there.
extern "C" void Nightmare__SrlacTenticleHitTak(char* a, void* b)
{
    Actor* o = ts_PopInt(a, b);
    Actor* t = ts_PopInt(a, b);
    Vec3f v(0.0f,0.0f,0.0f);
   
    if (t->model->kind->kind == 0x400) v.x = -2.5f;
    else v.x = -5.0f;
    Vec3f* op = &o->pos;
    PORT_TEMP0(Vec3f, d);   // passed by address to fn_8020D210 (assigned inside the argument)
    Vec3f w;
    PORT_TEMP0(Mtx33, M);
    fn_8020D210(&M, &(d = *op - t->pos), 2, 1, 1);
    w = v * M;
    w = w + *op;
    float y = op->y;
    w.y = y;
    fn_8010F408(o, &w, y + 2.0f);
    fn_8010F474(o, &w, 0.75f);
    if (o->state == 0xb) o->state = 0xc;
}
