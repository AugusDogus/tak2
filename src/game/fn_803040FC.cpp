// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_FEWVALS=3
#include "port/types.h"
struct V3 {
    F32 x, y, z;
    void Set(float a, float b, float c) { x = a; y = b; z = c; }
    void Zero() { x = 0.0f; y = 0.0f; z = 0.0f; }
};
struct M4 {
    F32 m[16];
    void SetIdentity() {
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f; m[3] = 0.0f;
        m[4] = 0.0f; m[5] = 1.0f; m[6] = 0.0f; m[7] = 0.0f;
        m[8] = 0.0f; m[9] = 0.0f; m[10] = 1.0f; m[11] = 0.0f;
        m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f; m[15] = 1.0f;
    }
};
struct Ripple {
    M4 mat;
    S32 pad40;
    U16 type;
    U16 pad46;
    F32 life;
    S32 age;
    V3 pos, scale;              // +0x50, +0x5c
    F32 angle, turn;            // +0x68
    F32 sizeT0, sizeT1, size, sizeRate0, sizeRate1;         // +0x70
    F32 alphaT0, alphaT1, alpha, alphaRate0, alphaRate1;    // +0x84
    U32 owner;                  // +0x98
    void Reset() {
        mat.SetIdentity();
        pos.Zero();
        scale.Zero();
        angle = 0.0f;
        sizeRate1 = 0.0f;
        alphaT0 = 0.0f;
        alphaT1 = 0.0f;
        alphaRate0 = 0.0f;
        alphaRate1 = 0.0f;
    }
};
extern "C" {
extern S32 lbl_80405F88;                 // random seed
extern F32 lbl_80406F88;                 // degrees -> radians
float fn_801CDFCC(S32* seed, float lo, float hi);   // random float in a range
}
// Initialises a water ripple: size and alpha each go through three stages (start, rate until T0, rate until T1);
// the later stage values are cleared again by the reset, as in the original.
extern "C" Ripple* fn_803040FC(Ripple* o, int type, V3* pos, float life, float angle, float angleVar,
                               float turn, float turnVar, float in, float out, float size0, U32 owner, float size1, float size2,
                               float alphaIn, float alphaOut, float alpha0, float alpha1, float alpha2)
{
    o->type = type;
    o->owner = owner;
    o->life = life;
    o->age = 0;
    o->sizeT0 = life - in;
    o->sizeT1 = life - (out + in);
    o->size = size0;
    o->sizeRate0 = (size1 - size0) / in;
    o->sizeRate1 = (size2 - size1) / o->sizeT1;
    o->alphaT0 = life - alphaIn;
    o->alphaT1 = life - (alphaOut + alphaIn);
    o->alpha = alpha0;
    o->alphaRate0 = (alpha1 - alpha0) / alphaIn;
    o->alphaRate1 = (alpha2 - alpha1) / o->alphaT1;
    o->Reset();
    o->pos = *pos;
    o->scale.Set(0.5f, 0.5f, 0.5f);
    o->angle = angle + fn_801CDFCC(&lbl_80405F88, -angleVar, angleVar);
    o->turn = turn + fn_801CDFCC(&lbl_80405F88, -turnVar, turnVar);
    o->angle *= lbl_80406F88;
    o->turn *= lbl_80406F88;
    return o;
}
