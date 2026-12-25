// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
#include "port/types.h"
#include "math/vec.h"
struct Body {
    char pad0[0x128];
    char anims[0x26cc];
    S32 moveMode;            // +0x27f4
    F32 speed, yaw;
    char p2800[0x24];
    S32 anim, p2828, set;    // +0x2824
    void SetMove(int m, float s, float a) { moveMode = m; speed = s; yaw = a; }
};
struct State {
    char pad0[0xf0];
    GP(Body) body;
    char padf4[0x68];
    S32 rightOnly, leftOnly; // +0x15c
};
extern "C" float fn_80119DF0(float, float);
extern "C" float fn_80140E24(char*, int, int);
// Walk along one axis: the stick's x is limited to the allowed side, turned into a heading and a speed.
extern "C" void fn_8017CE34(State* p, float x)
{
    if (p->rightOnly) {
        if (!(x >= 0.0f)) x = 0.0f;
    } else if (p->leftOnly) {
        if (!(x <= 0.0f)) x = 0.0f;
    }
    Vec3f v(x, 0.0f, 0.0f);
    float a = fn_80119DF0(v.x, 0.0f);
    float l = v.Length();
    l *= fn_80140E24(p->body->anims, p->body->set, p->body->anim);
    p->body->SetMove(2, l, a);
}
