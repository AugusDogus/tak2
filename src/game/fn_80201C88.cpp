#include "port/types.h"
#include "math/vec.h"
struct Mtx9 {
    F32 m[9];
    void SetIdentity()
    {
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f; m[3] = 0.0f; m[4] = 1.0f;
        m[5] = 0.0f; m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
    }
};
struct Flag { S32 bits; };
struct O {
    char pad[0x24]; S32 f24, f28; char pad2c[4]; GP(void) v30; char pad34[0xc];
    Mtx9 rot; char pad64[0x98 - 0x64]; GP(void) f98; char pad9c[0x128 - 0x9c]; S32 f128; char pad12c[0x190 - 0x12c];
    GP(void) v190; char s194[0x18]; GP(void) v1ac; S32 f1b0, f1b4; char f1b8, pad1b9[0x1f]; char f1d8, pad1d9[0x1f];
    S32 f1f8; char pad1fc[8]; S32 f204; char pad208[0x48]; S32 f250; S32 f254; S32 f258; char pad25c[8]; S32 f264;
    char pad268[0x20]; Vec3f f288; char pad294[0x30]; Vec3f f2c4, f2d0; char pad2dc[0x2c]; Vec3f f308; char pad314[0x68];
    S32 f37c; char pad380[0x38]; S32 f3b8; char pad3bc[0x1c]; S32 f3d8; Vec3f f3dc; char pad3e8[0x10];
    S32 f3f8, f3fc, f400, f404, f408;
};
extern "C" {
extern char kClass_Simple[];
extern char lbl_80373600[];
extern char lbl_8037E8D8[];
extern char lbl_8037E8B8[];
extern char CSimple__vtable[];
extern Flag kLayer1FBFFFFF;
extern const Flag lbl_80407070;
int fn_802500A0(O*, char*);
int EventListener__Construct(char*);
}

extern "C" char lbl_803A8040[];
extern "C" O* CSimple__ctor(O* o)
{
    fn_802500A0(o, kClass_Simple);
    void* sub = &o->v190;
    o->v190 = lbl_80373600;
    EventListener__Construct(o->s194);
    o->v190 = lbl_8037E8D8;
    o->v1ac = lbl_8037E8B8;
    o->v30 = CSimple__vtable;
    int z = 0;
    o->f37c = z;
    o->f264 = z;
    o->f1b0 = z;
    o->f1b4 = z;
    o->f1b8 = z;
    o->f1d8 = z;
    lbl_803A8040[0] = z;
    o->f37c = kLayer1FBFFFFF.bits;
    o->f1f8 = -1;
    o->f204 = -1;
    o->f98 = sub;
    o->rot.SetIdentity();
    o->f2c4.Set(1.0f, 1.0f, 1.0f);
    o->f2d0.Set(1.0f, 1.0f, 1.0f);
    o->f308.Set(0.0f, 0.0f, 0.0f);
    o->f288.Set(0.0f, 0.0f, 0.0f);
    o->f128 = lbl_80407070.bits;
    o->f24 = 0;
    o->f28 = 0;
    o->f250 = 1;
    o->f3b8 = 0;
    o->f3d8 = 0;
    o->f3dc.Set(0.0f, 0.0f, 0.0f);
    o->f3f8 = 1;
    o->f3fc = 1;
    o->f404 = 0;
    o->f400 = 1;
    o->f408 = -2;
    o->f258 = 0;
    return o;
}
