// ppcdiff-run: PPC_CMPVALS=1
#include "port/types.h"
#include "math/vec.h"
struct Rope;
extern "C" Vec3f fn_8010744C(Rope*, int, Vec3f, float, Vec3f*);
struct Rope {
    char pad[0x10];
    Vec3f v10; char p1c[0xc];
    Vec3f v28, v34, v40, v4c, v58, v64, v70;
    S32 reset;
    Vec3f v80, v8c;
};
#define STEP(stage, in, flag) fn_8010744C(p, stage, in, dt, flag)
// Advance the three-point rope solver of p one step of dt: stage evaluations (fn_8010744C) of the
// positions at +0x28/+0x34/+0x40/+0x4c with intermediate results at +0x58/+0x64/+0x70, then settle.
extern "C" void fn_80106E6C(Rope* p, float dt)
{
    p->v28 = STEP(0, Vec3f(0.0f, 0.0f, 0.0f), &p->v10);
    p->v8c = p->v34;
    p->v58 = STEP(1, p->v28, 0);
    p->v8c = p->v40;
    p->v64 = STEP(2, p->v28 - Vec3f(0.0f, 0.0f, 1.0f), 0);
    p->v8c = p->v64;
    p->v64 = STEP(4, p->v64, 0);
    p->v8c = p->v4c;
    p->v70 = STEP(3, Vec3f(0.0f, 1.0f, 0.0f), 0);
    if (p->reset) {
        p->v34 = p->v58;
        p->v40 = p->v64;
        p->v4c = p->v70;
        p->reset = 0;
    } else {
        p->v8c = p->v34;
        p->v80 = p->v58;
        p->v34 = STEP(5, p->v58, 0);
        p->v8c = p->v40;
        p->v80 = p->v64;
        p->v40 = STEP(6, p->v64, 0);
        p->v8c = p->v4c;
        p->v80 = p->v70;
        p->v4c = STEP(7, p->v70, 0);
    }
    p->v8c = p->v40;
    p->v40 = STEP(8, p->v40, 0);
    p->v8c = p->v40;
    p->v40 = STEP(9, p->v40, 0);
    p->v8c = p->v40;
    p->v40 = STEP(10, p->v40, 0);
}
