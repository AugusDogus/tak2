// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=0
// ppcdiff-run: PPC_ARGS=a2=0
#include "math/vec.h"
struct TypeId { U32 value, mask; };
struct M33 {
    F32 m[3][3];
    Vec3f Dir() const { return Vec3f(m[2][0], m[2][1], m[2][2]); }
};
struct O {
    U32 type; char pad4[0x40 - 4]; M33 rot; char pad64[0x2a0 - 0x64]; Vec3f ang; char pad2ac[0x3b8 - 0x2ac];
    GP(O) carrier; char flag; char pad3bd[3]; F32 f3c0; char pad3c4[0xc]; F32 f3d0, f3d4; char pad3d8[0x3f4 - 0x3d8];
    S32 f3f4;
    Vec3f& Ang() { return ang; }
};
extern "C" {
extern F32 lbl_80406F68;   // pi
extern F32 lbl_80406F6C;   // 2*pi
extern TypeId lbl_803C5D1C[];
extern S32 lbl_8040594C;
float fn_8018C24C(float, float);
int fn_80250BD4(O*, O*);
int fn_802E8418(int, int, float, float);
int fn_8020D0D8(M33*, Vec3f*);  // out a2=3
void fn_8020B34C(O*);
}
static inline bool IsType(O* o, TypeId* t) { return (o->type & t->mask) == t->value; }
static inline float Atan2(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (x > 0.0f) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(x, z);
}
static inline float Yaw(const Vec3f& v) { return Atan2(v.x, v.z); }
static inline float WrapPi(float a)
{
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
extern "C" void fn_80208F18(O* o, O* tgt, char flag, float f)
{
    if (tgt) {
        o->flag = flag;
        o->f3c0 = f;
        o->carrier = tgt;
        Vec3f a;
        a = tgt->rot.Dir();
        float a1 = Yaw(a);
        Vec3f b;
        b = o->rot.Dir();
        float a2 = Yaw(b);
        o->f3d0 = WrapPi(a2 - a1);
        o->f3d4 = 0.0f;
        fn_80250BD4(o, tgt);
        if (o->f3f4) fn_802E8418(lbl_8040594C, o->f3f4, 0.0f, 1.0f);
    } else {
        if (o->carrier && !IsType(o->carrier, lbl_803C5D1C)) {
            fn_8020D0D8(&o->rot, &o->ang);
            float x = WrapPi(o->Ang().x);
            float y = WrapPi(o->Ang().y);
            float z = WrapPi(o->Ang().z);
            o->Ang().Set(x, y, z);
        }
        o->carrier = 0;
        fn_80250BD4(o, 0);
        if (o->f3f4) fn_802E8418(lbl_8040594C, o->f3f4, 1.0f, 0.5f);
    }
    fn_8020B34C(o);
}
