// ppcdiff: vfill=3 vstk=0
// ppcdiff_c: frange=2 vsret=3 zeroish=fn_8026BB24 nullish=fn_8026C3A4
// ppcdiff-run: --sane PPC_POKE=a1+0x34=0 PPC_RET=fn_8026C3A4=0
// ppcdiff-run: --sane PPC_POKE=a1+0x34=0,a1+0x18=0 PPC_RET=fn_8026C3A4=0x92300000,fn_8026BB24=1 PPC_RETF=fn_8026BB1C=-5.0
// ppcdiff-run: --sane PPC_POKE=a1+0x34=0x92300000,a1+0x18=0,a1+0x14=0x40000000 PPC_RET=fn_8026BB24=0 PPC_RETF=fn_8026BB1C=1.0
// ppcdiff-run: --sane PPC_POKE=a1+0x34=0x92300000,a1+0x18=0x92400000,a1+0x14=0x40000000 PPC_RET=fn_8026BB24=1 PPC_RETF=fn_8026BB1C=1.0
// ppcdiff-run: --sane PPC_POKE=a1+0x34=0x92300000,a1+0x18=0x92400000,a1+0x14=0x40000000 PPC_RETF=fn_8026BB1C=100.0
// ppcdiff-run: --sane PPC_POKE=a1+0x34=0x92300000,a1+0x18=0 PPC_CMPVALS=1
#include "port/types.h"
#include "math/vec.h"
extern "C" {
void fn_801B77D8(const char*, ...);                          // debug print
void fn_8021428C(Vec3f*, Vec3f*, Vec3f*, void*);       // look-at
float fn_8026BB1C(void*);                                    // path length
int fn_8026BB24(void*);                                      // path is closed
void* fn_8026C034(void);
struct PathObj* fn_8026C3A4(void*, const char*, int);
float fn_8026DCDC(void* h, float f);                         // wrap a path parameter
void fn_8026F918(void*, Vec3f*);
}
struct PathObj {
    char pad[0x14];
    virtual void V0();
    virtual Vec3f Point(float t);
    virtual Vec3f Tangent(float t);
    virtual void V3();
    virtual float Nearest(Vec3f p, int flag, float step);
};
struct C { char pad[0x10]; F32 height, t; GP(void) target; char p1c[8]; Vec3f look; char p30[4]; GP(PathObj) path; };
// Rail camera update: the path is looked up on first use, the parameter is wrapped or clamped to the
// path's length, the eye is the raised path point, the look-at point is the target or the eye plus the
// tangent; the parameter then moves to the path point nearest the look-at point.
extern "C" void fn_800FFE8C(C* c, void* out)
{
    if (!c->path) {
        c->path = fn_8026C3A4(fn_8026C034(), "camera_fly", -1);
        if (!c->path) {
            fn_801B77D8("SidePathCamera::ComputeMatrix() : No path to follow!\n");
            return;
        }
        c->t = 0.0f;
    }
    if (!(c->t < fn_8026BB1C(c->path))) {
        if (fn_8026BB24(c->path)) c->t = fn_8026DCDC(c->path, c->t);
        else c->t = fn_8026BB1C(c->path);
    }
    Vec3f tgt;
    Vec3f eye = c->path->Point(c->t);
    eye.y += c->height;
    if (c->target) fn_8026F918(c->target, &tgt);
    else tgt = eye + c->path->Tangent(c->t);
    c->t = c->path->Nearest(tgt, 1, 5.0f);
    Vec3f up(0.0f, 1.0f, 0.0f);
    c->look = tgt;
    fn_8021428C(&eye, &tgt, &up, out);
}
