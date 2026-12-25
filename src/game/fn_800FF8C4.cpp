#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Path {
    char p0[0x14];
    VS1(a)
    virtual Vec3f PosAt(float t);
    virtual Vec3f DirAt(float t);
};
struct Node;
struct PathCamera {
    char p0[0x10];
    F32 height, speed, t, chase;
    GP(Node) look;
    GP(Node) target;
    char p28[4];
    S32 ended;
    Vec3f focus;
    S32 caught;
    GP(Path) path;
};
extern "C" {
struct Clock { char p0[0x1c]; F32 dt; };
extern F32 lbl_803D5278[];               // frame time
char* GetPathMgr(void);
GP(Path) PathManager__FindPath(char*, const char*, int);
void DebugPrintf(const char*, ...);
float CPath_GetLength(Path*);
int fn_8026BB24(Path*);
float fn_8026DCDC(Path*, float);
void fn_8026F918(Node*, Vec3f*);   // out a2=3
void fn_8021428C(Vec3f*, Vec3f*, Vec3f*, int);   // in a1=3 a2=3 a3=3
}
static inline bool Same(const Vec3f& a, const Vec3f& b) { return a.x == b.x && a.y == b.y && a.z == b.z; }
static inline void AddY(Vec3f& v, float d) { v.y += d; }
extern "C" void fn_800FF8C4(PathCamera* p, int m) {
    if (!p->path) {
        p->path = PathManager__FindPath(GetPathMgr(), "camera_fly", -1);
        if (!p->path) {
            DebugPrintf("PathCamera::ComputeMatrix() : No path to follow!\n");
            return;
        }
        p->t = 0.0f;
    }
    Vec3f at;
    p->t += p->speed * lbl_803D5278[0];
    if (p->t >= CPath_GetLength(p->path)) {
        if (fn_8026BB24(p->path)) {
            p->t = fn_8026DCDC(p->path, p->t);
            p->ended = 1;
        } else {
            p->ended = 0;
            p->t = CPath_GetLength(p->path);
            if (p->target) {
                Vec3f v;
                fn_8026F918(p->target, &v);
                if (!Same(v, p->focus)) {
                    v = v - p->focus;
                    p->chase = v.Length() * 1.3333334f;
                }
            }
        }
    } else {
        p->ended = 1;
    }
    Vec3f eye = p->path->PosAt(p->t);
    eye.y += p->height;
    if (!p->ended) {
        if (p->target) {
            fn_8026F918(p->target, &at);
            if (!p->caught && !Same(p->focus, at)) {
                Vec3f d;
                d = at - p->focus;
                if (!((d * d).Ref().Sum() >= 0.05f)) p->caught = 1;
                d.Normalize();
                at = p->focus + d * (p->chase * lbl_803D5278[0]);
            }
        } else if (p->look) {
            fn_8026F918(p->look, &at);
        } else {
            at = eye + p->path->DirAt(p->t);
        }
    } else {
        p->caught = 0;
        if (p->look) {
            fn_8026F918(p->look, &at);
        } else {
            at = eye + p->path->DirAt(p->t);
        }
    }
    Vec3f up(0.0f, 1.0f, 0.0f);
    p->focus = at;
    fn_8021428C(&eye, &at, &up, m);
}
