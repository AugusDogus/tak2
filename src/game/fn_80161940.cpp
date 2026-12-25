// ppcdiff: vfill=3 vstk=0
// ppcdiff_c: vsret=3
// ppcdiff-run: --sane PPC_RET=fn_8026C4B0=0
// ppcdiff-run: --sane PPC_RET=fn_8026C4B0=1,fn_8026C52C=0
// ppcdiff-run: --sane PPC_RET=fn_8026C4B0=1,fn_8026C52C=0x92000000
// ppcdiff-run: --sane PPC_RET=fn_8026C4B0=1,fn_8026C52C=0x92000000 PPC_FEWVALS=2
// ppcdiff-run: --sane PPC_RET=fn_8026C4B0=1,fn_8026C52C=0x92000000 PPC_CMPVALS=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/fcmp.h"
#include "game/vtab.h"
extern "C" {
struct Path;
void fn_801BDB48(Vec3f*, int, float);    // in a1=3
void fn_8026BB30(Path*, int);
char* fn_8026C034(void);                 // path manager
int fn_8026C1CC(char*, const char*);     // group id by name
int fn_8026C4B0(char*, char*);           // group exists
Path* fn_8026C52C(char*, Vec3f*, int);   // in a2=3   nearest path of a group
}
struct Path {
    char pad[0x14];
    VS1(a)
    virtual Vec3f At(float t);           // 1
    VS1(b)
    virtual float Nearest(Vec3f* p);     // 3
    VS5(c)
    virtual void SetStep(float step);    // 9
};
// Looks for a rail of group "squirrel" under the owner (*s, position +0x34): the nearest path gets step 0.25 and
// is activated, the owner's parameter on it goes to *t, and when the path point there (debug-marked) is within 1
// of the owner the path is returned in *out (result 1); otherwise *out = 0 and the result is 0.
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
extern "C" int fn_80161940(char* s, GP(Path)* out, F32* t)
{
    if (fn_8026C4B0(fn_8026C034(), "squirrel") != 0) {
        Path* path;
        {
            Vec3f p = F(Vec3f, F(GP(char), s, 0), 0x34);
            char* mgr = fn_8026C034();
            path = fn_8026C52C(mgr, &p, fn_8026C1CC(fn_8026C034(), "squirrel"));
        }
        if (path != 0) {
            path->SetStep(0.25f);
            fn_8026BB30(path, 1);
            {
                Vec3f p = F(Vec3f, F(GP(char), s, 0), 0x34);
                *t = path->Nearest(&p);
            }
            Vec3f p = path->At(*t);
            fn_801BDB48(&p, 6, 0.2f);
            if (!(LenSq(p - F(Vec3f, F(GP(char), s, 0), 0x34)) >= 1.0f)) {
                *out = path;
                return 1;
            }
        }
    }
    *out = 0;
    return 0;
}
