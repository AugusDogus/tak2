#include "port/types.h"
#include "math/vec.h"
extern "C" {
void DebugPrintf(const char*, ...);                          // debug print
void fn_8021428C(Vec3f*, Vec3f*, Vec3f*, void*);       // look-at
float CPath_GetLength(void*);                                    // path length
int fn_8026BB24(void*);                                      // path is closed
void* GetPathMgr(void);
struct PathObj* PathManager__FindPath(void*, const char*, int);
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
        c->path = PathManager__FindPath(GetPathMgr(), "camera_fly", -1);
        if (!c->path) {
            DebugPrintf("SidePathCamera::ComputeMatrix() : No path to follow!\n");
            return;
        }
        c->t = 0.0f;
    }
    if (!(c->t < CPath_GetLength(c->path))) {
        if (fn_8026BB24(c->path)) c->t = fn_8026DCDC(c->path, c->t);
        else c->t = CPath_GetLength(c->path);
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
