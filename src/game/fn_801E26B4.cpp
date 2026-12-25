#include "port/types.h"
#include "math/vec.h"
struct Move { Vec3f from, to, velFrom, velTo; S32 mask; S32 kind; F32 t; F32 f3c; F32 dur; };
struct Obj { char pad[0x34]; Vec3f pos; char pad40[0x64 - 0x40]; Vec3f vel; char pad70[0x4d8 - 0x70]; GP(Move) move; F32 speed; };
extern "C" int fn_801E2870(Obj* o, int on);
// Starts a curved move to a point with the given end velocities over f seconds; snaps when already there.
extern "C" void fn_801E26B4(Obj* o, Vec3f* t, Vec3f* b, Vec3f* c, float f)
{
    if (!o->move) o->move = PORT_NEW(Move);
    float len = (o->pos - *t).Length();
    if (len < 0.01f) {
        o->pos = *t;
        fn_801E2870(o, 0);
    } else {
        o->move->kind = 1;
        o->move->mask = 7;
        o->move->from = o->pos;
        o->move->to = *t;
        o->move->t = 0.0f;
        o->move->dur = f;
        o->move->velFrom = *b;
        o->move->velTo = *c;
        fn_801E2870(o, 1);
    }
}
