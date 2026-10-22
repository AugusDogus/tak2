#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
extern "C" {
void fn_8010744C(Vec3f*, char*, int, Vec3f*, char*, float);   // out a1=3 in a4=3
}
#define V(o) F(Vec3f, p, o)
#define STEP(stage, flag) fn_8010744C(&ret, p, stage, &in, flag, dt)

// Advance the three-point rope solver of p one step of dt: stage evaluations (fn_8010744C) of the
// positions at +0x28/+0x34/+0x40/+0x4c with intermediate results at +0x58/+0x64/+0x70, then settle.
extern "C" void fn_80106E6C(char* p, float dt) {
    float zero = 0.0f;
    PORT_TEMP0(Vec3f, in);    // in/ret/a are passed by address to fn_8010744C (through STEP): guest memory on the host
    PORT_TEMP0(Vec3f, ret);
    in.x = zero; in.y = zero; in.z = zero;
    STEP(0, p + 0x10);
    V(0x28) = ret;
    V(0x8c) = V(0x34);
    PORT_TEMP(Vec3f, a)(V(0x28));
    fn_8010744C(&ret, p, 1, &a, 0, dt);
    V(0x58) = ret;
    float up = 1.0f;
    Vec3f u = Vec3f(zero, zero, up);
    V(0x8c) = V(0x40);
    in = V(0x28) - u;
    STEP(2, 0);
    V(0x64) = ret;
    V(0x8c) = V(0x64);
    in = V(0x64);
    STEP(4, 0);
    V(0x64) = ret;
    in.x = zero; in.y = up; in.z = zero;
    V(0x8c) = V(0x4c);
    STEP(3, 0);
    V(0x70) = ret;
    if (F(S32, p, 0x7c) != 0) {
        V(0x34) = V(0x58);
        V(0x40) = V(0x64);
        V(0x4c) = V(0x70);
        F(S32, p, 0x7c) = 0;
    } else {
        V(0x8c) = V(0x34);
        V(0x80) = V(0x58);
        in = V(0x58);
        STEP(5, 0);
        V(0x34) = ret;
        V(0x8c) = V(0x40);
        V(0x80) = V(0x64);
        in = V(0x64);
        STEP(6, 0);
        V(0x40) = ret;
        V(0x8c) = V(0x4c);
        V(0x80) = V(0x70);
        in = V(0x70);
        STEP(7, 0);
        V(0x4c) = ret;
    }
    V(0x8c) = V(0x40);
    in = V(0x40);
    STEP(8, 0);
    V(0x40) = ret;
    V(0x8c) = V(0x40);
    in = V(0x40);
    STEP(9, 0);
    V(0x40) = ret;
    V(0x8c) = V(0x40);
    in = V(0x40);
    STEP(10, 0);
    V(0x40) = ret;
}
