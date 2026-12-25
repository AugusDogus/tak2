#include "port/types.h"
#include "math/vec.h"
struct M4 {
    F32 m[4][4];
    Vec3f Transform(const Vec3f& v) const
    {
        return Vec3f(v.x * m[0][0] + v.y * m[1][0] + v.z * m[2][0] + m[3][0],
                     v.x * m[0][1] + v.y * m[1][1] + v.z * m[2][1] + m[3][1],
                     v.x * m[0][2] + v.y * m[1][2] + v.z * m[2][2] + m[3][2]);
    }
};
struct Cam { char pad[0xc]; M4 m; char pad4c[0x104 - 0x4c]; Vec3f corner[8]; };
struct View { char pad[0x3c]; GP(Cam) cam; GP(Cam) proj; GP(Cam) view; GP(Cam) world; S32 target; };
extern "C" {
extern Vec3f lbl_803D60DC[8];
extern S32 lbl_8040581C;
void fn_802992B4(int);
void ProjectedTexture__BeginPass(int);
void TextureStageState__SetupStage(int, int, int, int, int, int, int);
void fn_802B2524(int, int);
void fn_802B23A0(int);
void fn_802BA2C4(int);
void MatrixStack__Push(void);
void MatrixStack__MultMatrix(M4*);
void DebugDraw__QueueLine(Vec3f*, Vec3f*, S32*);
void SceneMgr__RenderAllBucketsCulled(void*, int, int);
void MatrixStack__Pop(void);
void fn_802B256C(void);
void fn_8029939C(void);
void fn_80299504(void);
}
extern "C" void fn_8028B568(View* o, void* arg)
{
    fn_802992B4(0);
    ProjectedTexture__BeginPass(2);
    TextureStageState__SetupStage(0, 1, o->target, 2, 0, 0, 1);
    fn_802B2524(0, 0);
    fn_802B2524(0, 1);
    fn_802B2524(0, 2);
    fn_802B2524(0, 3);
    fn_802B2524(0, 4);
    fn_802B2524(0, 5);
    fn_802B23A0(0);
    fn_802BA2C4(2);
    MatrixStack__Push();
    MatrixStack__MultMatrix(&o->proj->m);
    MatrixStack__MultMatrix(&o->view->m);
    for (int k = 0; k < 8; k++) lbl_803D60DC[k] = o->world->m.Transform(o->cam->corner[k]);
    DebugDraw__QueueLine(&lbl_803D60DC[0], &lbl_803D60DC[1], &lbl_8040581C);
    DebugDraw__QueueLine(&lbl_803D60DC[1], &lbl_803D60DC[2], &lbl_8040581C);
    DebugDraw__QueueLine(&lbl_803D60DC[2], &lbl_803D60DC[3], &lbl_8040581C);
    DebugDraw__QueueLine(&lbl_803D60DC[3], &lbl_803D60DC[0], &lbl_8040581C);
    DebugDraw__QueueLine(&lbl_803D60DC[4], &lbl_803D60DC[5], &lbl_8040581C);
    DebugDraw__QueueLine(&lbl_803D60DC[5], &lbl_803D60DC[6], &lbl_8040581C);
    DebugDraw__QueueLine(&lbl_803D60DC[6], &lbl_803D60DC[7], &lbl_8040581C);
    DebugDraw__QueueLine(&lbl_803D60DC[7], &lbl_803D60DC[4], &lbl_8040581C);
    DebugDraw__QueueLine(&lbl_803D60DC[0], &lbl_803D60DC[4], &lbl_8040581C);
    DebugDraw__QueueLine(&lbl_803D60DC[1], &lbl_803D60DC[5], &lbl_8040581C);
    DebugDraw__QueueLine(&lbl_803D60DC[2], &lbl_803D60DC[6], &lbl_8040581C);
    DebugDraw__QueueLine(&lbl_803D60DC[3], &lbl_803D60DC[7], &lbl_8040581C);
    SceneMgr__RenderAllBucketsCulled(arg, 0, 0);
    fn_802B23A0(0);
    fn_802BA2C4(2);
    MatrixStack__Pop();
    fn_802B256C();
    fn_8029939C();
    fn_80299504();
}
