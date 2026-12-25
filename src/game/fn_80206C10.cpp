#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1 PPC_RET=fn_8020C650=0,fn_80208334=0,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=1,a1+0x218=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_RET=fn_8020C650=0,fn_80208334=0,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=0,a1+0x3b8=0,a1+0x20c=1,a1+0x210=0,a1+0x214=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_RET=fn_8020C650=1,fn_80208334=1,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=1,a1+0x218=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_RET=fn_8020C650=1,fn_80208334=1,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=0,a1+0x3b8=0,a1+0x20c=1,a1+0x210=0,a1+0x214=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_RET=fn_8020C650=0,fn_80208334=0,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=1,a1+0x218=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_RET=fn_8020C650=0,fn_80208334=0,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=0,a1+0x3b8=0,a1+0x20c=1,a1+0x210=0,a1+0x214=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_RET=fn_8020C650=1,fn_80208334=1,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=1,a1+0x218=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_RET=fn_8020C650=1,fn_80208334=1,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=0,a1+0x3b8=0,a1+0x20c=1,a1+0x210=0,a1+0x214=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_RET=fn_8020C650=0,fn_80208334=0,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=1,a1+0x218=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_RET=fn_8020C650=0,fn_80208334=0,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=0,a1+0x3b8=0,a1+0x20c=1,a1+0x210=0,a1+0x214=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_RET=fn_8020C650=1,fn_80208334=1,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=1,a1+0x218=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_RET=fn_8020C650=1,fn_80208334=1,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=0,a1+0x3b8=0,a1+0x20c=1,a1+0x210=0,a1+0x214=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1 PPC_RET=fn_8020C650=0,fn_80208334=0,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=1,a1+0x218=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1 PPC_RET=fn_8020C650=0,fn_80208334=0,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=0,a1+0x3b8=0,a1+0x20c=1,a1+0x210=0,a1+0x214=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1 PPC_RET=fn_8020C650=1,fn_80208334=1,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=1,a1+0x218=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1 PPC_RET=fn_8020C650=1,fn_80208334=1,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=0,a1+0x3b8=0,a1+0x20c=1,a1+0x210=0,a1+0x214=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_RET=fn_8020C650=0,fn_80208334=0,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=1,a1+0x218=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_RET=fn_8020C650=0,fn_80208334=0,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=0,a1+0x3b8=0,a1+0x20c=1,a1+0x210=0,a1+0x214=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_RET=fn_8020C650=1,fn_80208334=1,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=1,a1+0x218=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1 PPC_RET=fn_8020C650=1,fn_80208334=1,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=0,a1+0x3b8=0,a1+0x20c=1,a1+0x210=0,a1+0x214=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RANDDATA=1 PPC_RET=fn_8020C650=0,fn_80208334=0,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=1,a1+0x218=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RANDDATA=1 PPC_RET=fn_8020C650=0,fn_80208334=0,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=0,a1+0x3b8=0,a1+0x20c=1,a1+0x210=0,a1+0x214=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RANDDATA=1 PPC_RET=fn_8020C650=1,fn_80208334=1,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=1,a1+0x218=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RANDDATA=1 PPC_RET=fn_8020C650=1,fn_80208334=1,fn_80250C08=0x91000200 PPC_POKE=a1+0x3a4=0x91000200,a1+0x250=1,a1+0x224=0,a1+0x3b8=0,a1+0x20c=1,a1+0x210=0,a1+0x214=1
#include "game/vtab.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_80406F68;   // pi
extern F32 lbl_80406F6C;   // 2*pi
float fn_8018D424(float);  // sinf
float fn_8018D25C(float);  // cosf
}
struct M33 {
    F32 m[9];
    M33() {}
    M33& operator=(const M33& b)
    {
        m[0] = b.m[0]; m[1] = b.m[1]; m[2] = b.m[2];
        m[3] = b.m[3]; m[4] = b.m[4]; m[5] = b.m[5];
        m[6] = b.m[6]; m[7] = b.m[7]; m[8] = b.m[8];
        return *this;
    }
    void SetRotX(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = c; m[5] = s;
        m[6] = 0.0f; m[7] = -s; m[8] = c;
    }
    void SetRotY(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0] = c; m[1] = 0.0f; m[2] = -s;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = s; m[7] = 0.0f; m[8] = c;
    }
    void SetRotZ(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0] = c; m[1] = s; m[2] = 0.0f;
        m[3] = -s; m[4] = c; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
    }
    // *this = *this * r
    void Mul(const M33& r)
    {
        PORT_TEMP0(M33, t);
        t.m[0] = m[0] * r.m[0] + m[1] * r.m[3] + m[2] * r.m[6];
        t.m[1] = m[0] * r.m[1] + m[1] * r.m[4] + m[2] * r.m[7];
        t.m[2] = m[0] * r.m[2] + m[1] * r.m[5] + m[2] * r.m[8];
        t.m[3] = m[3] * r.m[0] + m[4] * r.m[3] + m[5] * r.m[6];
        t.m[4] = m[3] * r.m[1] + m[4] * r.m[4] + m[5] * r.m[7];
        t.m[5] = m[3] * r.m[2] + m[4] * r.m[5] + m[5] * r.m[8];
        t.m[6] = m[6] * r.m[0] + m[7] * r.m[3] + m[8] * r.m[6];
        t.m[7] = m[6] * r.m[1] + m[7] * r.m[4] + m[8] * r.m[7];
        t.m[8] = m[6] * r.m[2] + m[7] * r.m[5] + m[8] * r.m[8];
        *this = t;
    }
    M33& Ref() { return *this; }
    void RotateY(float a) { M33 t; t.Ref().SetRotY(a); Mul(t); }
    void RotateZ(float a) { M33 t; t.Ref().SetRotZ(a); Mul(t); }
};
struct TypeId { U32 value, mask; };
struct Model { char p0[0x8c]; F32 scale; };
struct ObjBase { U32 type; char p4[0x30 - 4]; VS8(a) VS3(b) virtual void Rescaled(int flat); VS8(c) VS8(d) VS8(e) VS8(f) VS7(g) virtual int IsHeld(); };
struct O : ObjBase {
    Vec3f pos;                      // 0x34
    M33 rot;                        // 0x40
    char p64[0x70 - 0x64];
    Vec3f spin;                     // 0x70
    char p7c[0x80 - 0x7c];
    GP(Model) model;                // 0x80
    char p84[0x208 - 0x84];
    S32 turned;                     // 0x208
    S32 turnX, turnY, turnZ;        // 0x20c
    S32 spinWait;                   // 0x218
    S32 scaled, flat;               // 0x21c
    S32 scaling, scaleWait;         // 0x224
    char p22c[0x250 - 0x22c];
    S32 active;                     // 0x250
    char p254[0x2a0 - 0x254];
    Vec3f ang, angTo;               // 0x2a0, 0x2ac
    Vec3f spinTime;                 // 0x2b8
    Vec3f scale;                    // 0x2c4
    char p2d0[0x2dc - 0x2d0];
    Vec3f scaleTo;                  // 0x2dc
    Vec3f scaleRate, scaleTime;     // 0x2e8, 0x2f4
    F32 sizeTo, sizeRate;           // 0x300
    char p308[0x314 - 0x308];
    M33 oldRot;                     // 0x314
    Vec3f oldAng, oldSpinTime, oldScale, oldScaleTime;  // 0x338
    F32 oldSize;                    // 0x368
    char p36c[0x3a4 - 0x36c];
    GP(O) carrier;                  // 0x3a4
    Vec3f local;                    // 0x3a8
    F32 carrierYaw;                 // 0x3b4
    GP(O) rider;                    // 0x3b8
    char p3bc[0x3d0 - 0x3bc];
    F32 f3d0, f3d4;                 // 0x3d0
    int Reached(float to, float from, float now) asm("fn_8020C650");
    int Passed(float to, float from, float now) asm("fn_80208334");
};
extern "C" {
extern TypeId lbl_803C5D1C[];
O* fn_80250C08(O*);
}
static inline bool IsType(O* o, TypeId* t) { return (o->type & t->mask) == t->value; }
static inline float WrapPi(float a)
{
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void SetZ(Vec3f& v, float z) { v.z = z; }
static inline float Max(float a, float b) { if (!(a <= b)) return a; return b; }
// Advances the scale, the size and the rotation from the values of the last frame.
extern "C" void fn_80206C10(O* o, float dt)
{
    if (!o->active) return;
    o->scale = o->oldScale;
    if (o->scaling) {
        o->scaleTime = o->oldScaleTime;
        if (o->scaleWait) {
            if (!(o->scaleTime.x <= 0.0f)) {
                o->scaleTime.x = o->scaleTime.x - dt;
                if (!(o->scaleTime.x >= 0.0f)) o->scaleTime.x = 0.0f;
            }
            if (!(Y(o->scaleTime) <= 0.0f)) {
                SetY(o->scaleTime, Y(o->scaleTime) - dt);
                if (!(Y(o->scaleTime) >= 0.0f)) SetY(o->scaleTime, 0.0f);
            }
            if (!(Z(o->scaleTime) <= 0.0f)) {
                SetZ(o->scaleTime, Z(o->scaleTime) - dt);
                if (!(Z(o->scaleTime) >= 0.0f)) SetZ(o->scaleTime, 0.0f);
            }
        }
        if (o->scaleRate.x != 0.0f && o->scaleTime.x == 0.0f) {
            o->scale.x += o->scaleRate.x * dt;
            if (o->Reached(o->scaleTo.x, o->oldScale.x, o->scale.x)) o->scale.x = o->scaleTo.x;
        }
        if (Y(o->scaleRate) != 0.0f && Y(o->scaleTime) == 0.0f) {
            SetY(o->scale, Y(o->scaleRate) * dt + Y(o->scale));
            if (o->Reached(Y(o->scaleTo), Y(o->oldScale), Y(o->scale))) SetY(o->scale, Y(o->scaleTo));
        }
        if (Z(o->scaleRate) != 0.0f && Z(o->scaleTime) == 0.0f) {
            SetZ(o->scale, Z(o->scaleRate) * dt + Z(o->scale));
            if (o->Reached(Z(o->scaleTo), Z(o->oldScale), Z(o->scale))) SetZ(o->scale, Z(o->scaleTo));
        }
        int s = 0;
        if (o->scale.x != 1.0f || Y(o->scale) != 1.0f || Z(o->scale) != 1.0f) s = 1;
        o->scaled = s;
        int f = 0;
        if (o->scale.x == 0.0f || Y(o->scale) == 0.0f || Z(o->scale) == 0.0f) f = 1;
        o->flat = f;
        o->Rescaled(f);
    }
    o->model->scale = o->oldSize;
    if (o->sizeRate != 0.0f) {
        o->model->scale += o->sizeRate * dt;
        if ((o->sizeTo <= o->oldSize && o->sizeTo >= o->model->scale) || (o->sizeTo >= o->oldSize && o->sizeTo <= o->model->scale))
            o->model->scale = o->sizeTo;
    }
    int turn = 0;
    if (!o->IsHeld()) turn = o->rider == 0;
    if (turn) {
        turn = 0;
        if (o->spin.x != 0.0f || Y(o->spin) != 0.0f || Z(o->spin) != 0.0f) turn = 1;
        Vec3f v = o->spin;
        o->spinTime = o->oldSpinTime;
        if (turn && o->spinWait) {
            if (!(o->spinTime.x <= 0.0f)) {
                o->spinTime.x = o->spinTime.x - dt;
                if (!(o->spinTime.x >= 0.0f)) o->spinTime.x = 0.0f;
                else v.x = 0.0f;
            }
            if (!(Y(o->spinTime) <= 0.0f)) {
                SetY(o->spinTime, Y(o->spinTime) - dt);
                if (!(Y(o->spinTime) >= 0.0f)) SetY(o->spinTime, 0.0f);
                else SetY(v, 0.0f);
            }
            if (!(Z(o->spinTime) <= 0.0f)) {
                SetZ(o->spinTime, Z(o->spinTime) - dt);
                if (!(Z(o->spinTime) >= 0.0f)) SetZ(o->spinTime, 0.0f);
                else SetZ(v, 0.0f);
            }
            turn = 0;
            if (v.x != 0.0f || Y(v) != 0.0f || Z(v) != 0.0f) turn = 1;
        }
        if (turn) {
            o->ang = o->oldAng + v * dt;
            o->turned = 1;
            float x = WrapPi(o->ang.x);
            float y = WrapPi(Y(o->ang));
            float z = WrapPi(Z(o->ang));
            o->ang.Set(x, y, z);
            if (o->turnX && o->Passed(o->angTo.x, o->oldAng.x, o->ang.x)) o->ang.x = o->angTo.x;
            if (o->turnY && o->Passed(Y(o->angTo), Y(o->oldAng), Y(o->ang))) SetY(o->ang, Y(o->angTo));
            if (o->turnZ && o->Passed(Z(o->angTo), Z(o->oldAng), Z(o->ang))) SetZ(o->ang, Z(o->angTo));
        } else {
            o->ang = o->oldAng;
        }
        if (!o->turnY && o->carrier) {
            O* c = fn_80250C08(o);
            if (c == o->carrier) {
                float d;
                if (IsType(c, lbl_803C5D1C)) d = c->ang.y - o->carrierYaw;
                else d = o->carrierYaw * dt;
                if (d != 0.0f) {
                    SetY(o->ang, WrapPi(Y(o->ang) + d));
                    o->turned = 1;
                }
            }
        }
        if (o->turned) {
            o->rot.SetRotX(o->ang.x);
            o->rot.RotateZ(Z(o->ang));
            o->rot.RotateY(Y(o->ang));
        } else {
            o->rot = o->oldRot;
        }
    }
    if (o->rider && o->f3d4 != 0.0f) {
        o->f3d0 *= Max(1.0f - dt / o->f3d4, 0.0f);
        o->f3d4 -= dt;
        o->f3d4 = Max(o->f3d4, 0.0f);
    }
}
