#include "port/types.h"
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x92500000/0x92600000 PPC_POKE=0x92600080=0x92700000,0x927000f0=0x92710000,0x92600084=0x92720000,0x927000f4=0x92730000,0x927200f0=0x92740000,0x92730008=0x400,0x92740008=0x400,0x92710008=0x400
// ppcdiff-run: PPC_RETSEQ=fn_802AB650=0x92500000/0x92600000 PPC_POKE=0x92600080=0x92700000,0x927000f0=0x92710000,0x92600084=0x92720000,0x927000f4=0x92730000,0x927200f0=0x92740000,0x92730008=0x400,0x92740008=0x400,0x92710008=0x404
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
Actor* fn_802AB650(void*, void*);
Mtx33* fn_8020D210(Mtx33*, Vec3f* dir, int, int, int);    // look-along matrix constructor, returns this
void fn_8010F408(Actor*, Vec3f*, float);
void fn_8010F474(Actor*, Vec3f*, float);
}
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }

// Script (thrower, target): jump the thrower to a point in front of the target (distance
// depends on the target model's kind 0x400), then land there.
extern "C" void fn_80026E24(char* a, void* b)
{
    Actor* o = fn_802AB650(a, b);
    Actor* t = fn_802AB650(a, b);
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
