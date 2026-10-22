// ppcdiff: vfill=3 vstk=0
// ppcdiff_c: frange=2 vsret=3 zeroish=fn_8026BB24 nullish=fn_8026C3A4
// ppcdiff-run: --sane PPC_POKE=a1+0x34=0 PPC_RET=fn_8026C3A4=0
// ppcdiff-run: --sane PPC_POKE=a1+0x34=0,a1+0x18=0 PPC_RET=fn_8026C3A4=0x92300000,fn_8026BB24=1 PPC_RETF=fn_8026BB1C=-5.0
// ppcdiff-run: --sane PPC_POKE=a1+0x34=0x92300000,a1+0x18=0,a1+0x14=0x40000000 PPC_RET=fn_8026BB24=0 PPC_RETF=fn_8026BB1C=1.0
// ppcdiff-run: --sane PPC_POKE=a1+0x34=0x92300000,a1+0x18=0x92400000,a1+0x14=0x40000000 PPC_RET=fn_8026BB24=1 PPC_RETF=fn_8026BB1C=1.0
// ppcdiff-run: --sane PPC_POKE=a1+0x34=0x92300000,a1+0x18=0x92400000,a1+0x14=0x40000000 PPC_RETF=fn_8026BB1C=100.0
// ppcdiff-run: --sane PPC_POKE=a1+0x34=0x92300000,a1+0x18=0 PPC_CMPVALS=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_8035EF44[];              // path name
extern char lbl_8035EFD0[];              // error text
void fn_801B77D8(char*, ...);            // debug print
void fn_8021428C(Vec3f*, Vec3f*, Vec3f*, void*);     // in a1=3 a2=3 a3=3   look-at
float fn_8026BB1C(void*);                // path length
int fn_8026BB24(void*);                  // path is closed
void* fn_8026C034(void);
char* fn_8026C3A4(void*, const char*, int);
float fn_8026DCDC(char* h, float f);     // wrap a path parameter
void fn_8026F918(char*, Vec3f*);         // out a2=3
}
struct PathObj {
    char pad[0x14];
    VS1(a)
    virtual Vec3f Point(float t);                // 1
    virtual Vec3f Tangent(float t);              // 2
    VS1(b)
    virtual float Nearest(Vec3f* p, int flag, float step);   // 4
};
// Rail camera update (c): the camera's path (+0x34) is looked up on first use (an error is printed when missing);
// the path parameter +0x14 is wrapped or clamped to the path's length; the eye is the path point raised by +0x10;
// the look-at point is the target object's (+0x18) position, or the eye plus the path tangent; the parameter is
// then moved to the path point nearest the look-at point (step 5), the look-at point kept in +0x24 and the view
// built into `out` with up = +y.
extern "C" void fn_800FFE8C(char* c, void* out)
{
    if (F(GP(char), c, 0x34) == 0) {
        char* p = fn_8026C3A4(fn_8026C034(), lbl_8035EF44, -1);
        F(GP(char), c, 0x34) = p;
        if (p == 0) {
            fn_801B77D8(lbl_8035EFD0);
            return;
        }
        F(F32, c, 0x14) = 0.0f;
    }
    if (!OLt(F(F32, c, 0x14), fn_8026BB1C(F(GP(void), c, 0x34)))) {
        float v;
        if (fn_8026BB24(F(GP(void), c, 0x34)) != 0) v = fn_8026DCDC(F(GP(char), c, 0x34), F(F32, c, 0x14));
        else v = fn_8026BB1C(F(GP(void), c, 0x34));
        F(F32, c, 0x14) = v;
    }
    Vec3f eye = F(GP(PathObj), c, 0x34)->Point(F(F32, c, 0x14));
    eye.y = eye.y + F(F32, c, 0x10);
    PORT_TEMP0(Vec3f, tgt);
    if (F(GP(char), c, 0x18) != 0) {
        fn_8026F918(F(GP(char), c, 0x18), &tgt);
    } else {
        Vec3f d = F(GP(PathObj), c, 0x34)->Tangent(F(F32, c, 0x14));
        tgt.x = eye.x + d.x;
        tgt.y = eye.y + d.y;
        tgt.z = eye.z + d.z;
    }
    PORT_TEMP0(Vec3f, tmp);
    tmp.x = tgt.x; tmp.y = tgt.y; tmp.z = tgt.z;
    F(F32, c, 0x14) = F(GP(PathObj), c, 0x34)->Nearest(&tmp, 1, 5.0f);
    tmp.x = 0.0f; tmp.y = 1.0f; tmp.z = 0.0f;
    F(F32, c, 0x24) = tgt.x;
    F(F32, c, 0x2c) = tgt.z;
    F(F32, c, 0x28) = tgt.y;
    fn_8021428C(&eye, &tgt, &tmp, out);
}
