// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92200000,a4=0x92300000,f1=0.5 PPC_RET=fn_801BB8D8=0x92600000 PPC_POKE=0x920004d8=0x0,0x92100000=0x3f800000,0x92100004=0x40000000,0x92100008=0x40400000,0x92000034=0x3f800000,0x92000038=0x40000000,0x9200003c=0x41200000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92200000,a4=0x92300000,f1=0.5 PPC_RET=fn_801BB8D8=0x92600000 PPC_POKE=0x920004d8=0x92500000,0x92100000=0x3f800000,0x92100004=0x40000000,0x92100008=0x40400000,0x92000034=0x3f800000,0x92000038=0x40000000,0x9200003c=0x41200000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92200000,a4=0x92300000,f1=0.5 PPC_RET=fn_801BB8D8=0x92600000 PPC_POKE=0x920004d8=0x92500000,0x92100000=0x3f800000,0x92100004=0x40000000,0x92100008=0x40400000,0x92000034=0x3f800000,0x92000038=0x40000000,0x9200003c=0x40400000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92200000,a4=0x92300000,f1=0.5 PPC_RET=fn_801BB8D8=0x92600000 PPC_POKE=0x920004d8=0x0,0x92100000=0x3f800000,0x92100004=0x40000000,0x92100008=0x40400000,0x92000034=0x3f800000,0x92000038=0x40000000,0x9200003c=0x40400000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92200000,a4=0x92300000,f1=0.5 PPC_POKE=0x920004d8=0x92500000,0x92100000=0x3f800000,0x92100004=0x40000000,0x92100008=0x40400000,0x92000034=0x3f80a3d7,0x92000038=0x40000000,0x9200003c=0x40400000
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
