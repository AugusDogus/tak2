#include "port/types.h"
#include "math/vec.h"
struct Move { Vec3f from, to, velFrom, velTo; S32 mask; S32 kind; F32 t; F32 f3c; F32 dur; };
struct Obj { char pad[0x34]; Vec3f pos; char pad40[0x64 - 0x40]; Vec3f vel; char pad70[0x4d8 - 0x70]; GP(Move) move; F32 speed; };
extern "C" int fn_801E2870(Obj* o, int on);
// Starts a straight move to a point on the axes in the mask: duration t (from the distance and the speed at +0x4dc when 0); snaps when already there.
extern "C" int fn_801E236C(Obj* o, Vec3f* to, float t, int mask)
{
    if (!o->move) o->move = PORT_NEW(Move);
    o->move->kind = 0;
    o->move->mask = mask;
    if (__builtin_fabsf(t) < 1e-7f) {
        Vec3f vv;
        Vec3f& v = vv;
        v.Set(0.0f, 0.0f, 0.0f);
        Vec3f d = *to - o->pos;
        if (mask & 1) v.x = d.x;
        if (mask & 2) v.y = d.y;
        if (mask & 4) v.z = d.z;
        t = v.Length() / o->speed;
    }
    Vec3f vv;
    Vec3f& v = vv;
    v.Set(0.0f, 0.0f, 0.0f);
    if (mask & 1) v.x = o->pos.x - to->x;
    if (mask & 2) v.y = o->pos.y - to->y;
    if (mask & 4) v.z = o->pos.z - to->z;
    if (v.Length() < 0.01f) {
        if (mask & 1) o->pos.x = to->x;
        if (mask & 2) o->pos.y = to->y;
        if (mask & 4) o->pos.z = to->z;
        fn_801E2870(o, 0);
    } else {
        o->move->from = o->pos;
        o->move->to = *to;
        o->move->t = 0.0f;
        o->move->dur = t;
        o->move->velFrom.Set(0.0f, 0.0f, 0.0f);
        o->move->velTo.Set(0.0f, 0.0f, 0.0f);
        Vec3f vel = (o->move->to - o->move->from) * (1.0f / t);
        if (mask & 1) o->vel.x = vel.x;
        if (mask & 2) o->vel.y = vel.y;
        if (mask & 4) o->vel.z = vel.z;
        fn_801E2870(o, 1);
    }
}
