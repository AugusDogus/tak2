// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x74=0
// ppcdiff-run: PPC_POKE=a1+0x74=1
// ppcdiff-run: PPC_POKE=a1+0x74=2
// ppcdiff-run: PPC_POKE=a1+0x74=3
// ppcdiff-run: PPC_POKE=a1+0x74=4
// ppcdiff-run: PPC_POKE=a1+0x74=3 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
struct Curve { char pad[0x14]; VS1(a) virtual Vec3f Pos(float t); virtual Vec3f Dir(float t); };   // slots 1, 2
struct Mover {
    char pad[4];
    GP(Curve) curve;
    char pad8[0x1c - 8];
    F32 t;
    char pad20[4];
    F32 top, target, speed, rate, decel;
    Vec3f dir, pos;
    char pad50[0x70 - 0x50];
    F32 delay;
    U32 state;
    S32 wrapped, done, fixed, pingPong, face, constant;
    char pad90[0xa0 - 0x90];
    VS7(a)
    virtual void Update();             // 7
    VS8(b) VS3(c)
    virtual void Accelerate(float dt); // 19
    virtual void Stop(float dt);       // 20
    virtual void Reverse(float dt);    // 21
};
extern "C" {
float fn_8026BB1C(Curve* c);
int fn_8026BB24(Curve* c);
Vec3f fn_8026CE50(Curve* c, float t);
Vec3f fn_8026CF70(Curve* c, float t);
}
static inline Vec3f Neg(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
// Path follower update: 0 start delay, 1 run (wrap at the end or start braking), 2 stop, 3 reverse, 4 stop again. Then samples position and direction.
extern "C" int fn_801FE1C4(Mover* o, float dt)
{
    switch (o->state) {
    case 0:
        o->delay += dt;
        if (o->delay > 0.0f) o->state = 1;
        break;
    case 1:
        o->Accelerate(dt);
        o->t += o->speed * dt;
        if (o->t > fn_8026BB1C(o->curve) - 0.5f) {
            if (fn_8026BB24(o->curve)) {
                o->t -= fn_8026BB1C(o->curve);
                o->wrapped = 1;
            } else {
                o->state = 2;
            }
        }
        break;
    case 2:
        o->Stop(dt);
        o->t += o->speed * dt;
        if (o->speed == 0.0f) o->state = 3;
        break;
    case 3:
        o->Reverse(dt);
        o->t += o->speed * dt;
        if (o->t < 0.5f) o->state = 4;
        break;
    case 4:
        o->Stop(dt);
        o->t += o->speed * dt;
        if (o->speed == 0.0f) o->state = 1;
        break;
    }
    if (o->constant) {
        o->pos = fn_8026CE50(o->curve, o->t);
        if (o->speed < 0.0f) o->dir = Neg(fn_8026CF70(o->curve, o->t));
        else o->dir = fn_8026CF70(o->curve, o->t);
    } else {
        o->pos = o->curve->Pos(o->t);
        if (o->speed < 0.0f) o->dir = Neg(o->curve->Dir(o->t));
        else o->dir = o->curve->Dir(o->t);
    }
    o->Update();
    return 1;
}
