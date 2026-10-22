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
extern char lbl_80351D98[];              // path group name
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
// Looks for a rail of group lbl_80351D98 under the owner (*s, position +0x34): the nearest path gets step 0.25 and
// is activated, the owner's parameter on it goes to *t, and when the path point there (debug-marked) is within 1
// of the owner the path is returned in *out (result 1); otherwise *out = 0 and the result is 0.
extern "C" int fn_80161940(char* s, GP(Path)* out, F32* t)
{
    if (fn_8026C4B0(fn_8026C034(), lbl_80351D98) != 0) {
        Vec3f p = F(Vec3f, F(GP(char), s, 0), 0x34);
        char* mgr = fn_8026C034();
        Path* path = fn_8026C52C(mgr, &p, fn_8026C1CC(fn_8026C034(), lbl_80351D98));
        if (path != 0) {
            path->SetStep(0.25f);
            fn_8026BB30(path, 1);
            p = F(Vec3f, F(GP(char), s, 0), 0x34);
            float u = path->Nearest(&p);
            *t = u;
            p = path->At(u);
            fn_801BDB48(&p, 6, 0.2f);
            F32* o = (F32*)(F(GP(char), s, 0) + 0x34);
            float dx = p.x - o[0], dy = p.y - o[1], dz = p.z - o[2];
            if (!OGe(dx * dx + dy * dy + dz * dz, 1.0f)) {
                *out = path;
                return 1;
            }
        }
    }
    *out = 0;
    return 0;
}
