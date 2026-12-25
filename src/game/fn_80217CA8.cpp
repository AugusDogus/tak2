#include "port/types.h"
#include "math/vec.h"
struct M4 {
    F32 m[4][4];
    void SetIdentity()
    {
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
};
struct Lens {
    char p0[8]; F32 fov; char p1[0x68 - 0xc]; S32 dirty; char p2[0x88 - 0x6c]; S32 changed;
    void SetFov(float f) { if (fov != f) { fov = f; changed = 1; dirty = 1; } }
};
struct View { char p0[0xc]; Lens lens; };
struct Camera { char p0[0x10]; GP(char) obj; };
extern "C" {
extern F32 lbl_80406F68;        // pi
Vec3f CActor_GetBonePos(char*, int);
Vec3f fn_8023BF5C(char*, int);
float atanf(float);
View* SceneMgr__FindSceneByType(int);
View* SceneMgr__FindSceneInListByType(View*, int);
void fn_8021428C(Vec3f*, Vec3f*, Vec3f*, M4*);
}
static inline float Deg(float r) { return r * (360.0f / (lbl_80406F68 + lbl_80406F68)); }
// Frames the object: the view angle follows from the distance between its two points.
extern "C" void fn_80217CA8(Camera* o, M4* out)
{
    if (!o->obj) {
        out->SetIdentity();
        return;
    }
    Vec3f to = CActor_GetBonePos(o->obj, 1);
    Vec3f from = fn_8023BF5C(o->obj, 1);
    float len = (to - from).Length();
    float a = atanf(17.5f / (len * 100.0f));
    float fov = Deg((a + a) * 0.75f);
    for (View* p = SceneMgr__FindSceneByType(0); p; p = SceneMgr__FindSceneInListByType(p, 0)) p->lens.SetFov(fov);
    Vec3f up(0.0f, 1.0f, 0.0f);
    fn_8021428C(&from, &to, &up, out);
}
