#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_8026BB24=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "game/vtab.h"
#include "math/vec.h"
struct Curve { char pad[0x14]; VS1(a) virtual Vec3f Pos(float t); virtual Vec3f Dir(float t); };   // slots 1, 2
struct Mover {
    char pad[4];
    GP(Curve) curve;
    char pad8[0x1c - 8];
    F32 t;
    char pad20[4];
    F32 speed, target, rate;
    char pad30[0x38 - 0x30];
    Vec3f dir;
    Vec3f pos;
    char pad50[0x7c - 0x50];
    S32 done;
    char pad80[4];
    S32 pingPong;
    char pad88[4];
    S32 constant;
};
extern "C" {
float fn_8026BB1C(Curve* c);
int fn_8026BB24(Curve* c);
void fn_801FE910(Mover* o);
Vec3f fn_8026CE50(Curve* c, float t);
Vec3f fn_8026CF70(Curve* c, float t);
}
// Advances the curve parameter; at either end wraps, reverses or stops. Then samples position and direction.
extern "C" void fn_801FDF2C(Mover* o, float dt)
{
    o->done = 0;
    o->t += dt;
    if (o->t < 0.0f || o->t > fn_8026BB1C(o->curve)) {
        o->done = 1;
        if (fn_8026BB24(o->curve)) {
            fn_801FE910(o);
        } else if (o->pingPong) {
            o->rate = -o->rate;
            o->target = -o->speed;
        } else {
            if (o->t < 0.0f) o->t = 0.0f;
            else o->t = fn_8026BB1C(o->curve);
            o->rate = 0.0f;
        }
    }
    if (o->constant) {
        o->pos = fn_8026CE50(o->curve, o->t);
        o->dir = fn_8026CF70(o->curve, o->t);
    } else {
        o->pos = o->curve->Pos(o->t);
        o->dir = o->curve->Dir(o->t);
    }
}
