#include "port/types.h"
#include "math/vec.h"
struct M34 { F32 m[12]; };
struct M4 {
    F32 m[16];
    void SetAffine(const M34& s)
    {
        float a = s.m[0], b = s.m[1], c = s.m[2], d = s.m[3];
        float e = s.m[4], f = s.m[5], g = s.m[6], h = s.m[7];
        float i = s.m[8], j = s.m[9], k = s.m[10], l = s.m[11];
        m[0] = a; m[4] = b; m[8] = c; m[12] = d;
        m[1] = e; m[5] = f; m[9] = g; m[13] = h;
        m[2] = i; m[6] = j; m[10] = k; m[14] = l;
        m[3] = 0.0f; m[7] = 0.0f; m[11] = 0.0f; m[15] = 1.0f;
    }
};
static inline Vec3f Point(const Vec3f& v, const M4& M)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[4] + v.z * M.m[8] + M.m[12],
                 v.x * M.m[1] + v.y * M.m[5] + v.z * M.m[9] + M.m[13],
                 v.x * M.m[2] + v.y * M.m[6] + v.z * M.m[10] + M.m[14]);
}
struct Draw { U8 b0, state; U16 flags; char pad4[0x5c - 4]; F32 radius; };
struct Frustum { S32 x0; char body[0x100]; Vec3f corners[8]; };
struct Light { char pad[0xc]; M4 mtx; };
struct Rec {
    GP(Rec) next;
    GP(Draw) draw;
    S32 keys[4];
    S32 count;
    GP(Frustum) frustum[16];
    S32 x5c[4];
    GP(Light) light[4];
    S32 tex[4];
};
struct Mgr {
    char pad[0x10];
    GP(Rec) head;
    char pad14[0x10];
    S32 ready;
    S32 active;
    S32 x2c;
    S32 x30;
};
extern "C" {
extern Mgr lbl_803D6D1C;
extern Vec3f lbl_803D60DC[8];             // frustum corners in light space
extern S32 lbl_803D6C30[];                // debug draw flag
extern char lbl_80405838[8];              // debug line colour
extern F32 lbl_80406F8C;                  // radians to degrees
int fn_8028B3F8(void);
int fn_802B1C34(int);
void fn_802B1D44(int);
void RenderState__Change(int, int);
void fn_802B1D28(int);
void fn_802992B4(int);
void ProjectedTexture__BeginPass(int);
void TextureMgr__GetRenderTargetSecondaryBinds(int, int, U16*, int, int, int);
void TextureStageState__SetupStage(int, int, int, int, int, int, int);
void fn_802B2524(int, int);
void fn_802B23A0(int);
void fn_802BA2C4(int);
void MatrixStack__Push(void);
void fn_802BFDA8(int, int, int, int);
void fn_802BFEB4(int, int, int);
int fn_802C00C0(int, int, int);
void fn_802C00A0(int);
float atanf(float);
void C_MTXLightPerspective(M34* m, float fov, float aspect, float ss, float st, float ts, float tt);   // C_MTXLightPerspective
void MatrixStack__MultMatrix(M4*);
int fn_8020E6CC(M4*, M4*);
void fn_80270A7C(char*, M4*);
void DebugDraw__QueueLine(Vec3f*, Vec3f*, void*);
void SceneMgr__RenderAllBucketsCulled(int, char*, Draw*);
void fn_80299504(void);
void fn_8029939C(void);
void fn_802B256C(void);
void MatrixStack__Pop(void);
void fn_802C00B0(int);
}
// Light-view pass: for every shadow record and each of its lights load the projected texture
// matrix and render the objects inside the light frustum.
extern "C" void fn_8029E374(int arg)
{
    if (!lbl_803D6D1C.ready) return;
    if (!lbl_803D6D1C.head) return;
    if (!lbl_803D6D1C.x30) return;
    if (!fn_8028B3F8()) return;
    lbl_803D6D1C.active = 1;
    int saved = fn_802B1C34(9);
    fn_802B1D44(9);
    RenderState__Change(9, 0);
    fn_802B1D28(9);
    RenderState__Change(0x17, 0);
    fn_802B1D28(0x17);
    fn_802992B4(0);
    ProjectedTexture__BeginPass(2);
    Rec* n = lbl_803D6D1C.head;
    while (n) {
        Rec* r = n;
        n = n->next;
        if (r->draw->flags & 1) continue;
        for (int i = 0; i < r->count; i++) {
            U16 id;
            TextureMgr__GetRenderTargetSecondaryBinds(0, r->tex[i], &id, 0, 0, 0);
            TextureStageState__SetupStage(0, 1, id, 3, 0, 0, 1);
            fn_802B2524(0, 0);
            fn_802B2524(0, 1);
            fn_802B2524(0, 2);
            fn_802B2524(0, 3);
            fn_802B2524(0, 4);
            fn_802B2524(0, 5);
            fn_802B23A0(0);
            fn_802BA2C4(2);
            MatrixStack__Push();
            fn_802BFDA8(id, 0, 0, 0);
            fn_802BFEB4(id, 1, 0);
            fn_802C00C0(id, 0, 0);
            fn_802C00A0(-1);
            M4 P;
            M34 L;
            float t = atanf(r->draw->radius * 2.0f * 0.04f);
            float fov = t * lbl_80406F8C;
            float aspect = 1.0f;
            C_MTXLightPerspective(&L, fov, aspect, 0.5f, -0.5f, 0.5f, 0.5f);
            P.SetAffine(L);
            MatrixStack__MultMatrix(&P);
            MatrixStack__MultMatrix(&r->light[i]->mtx);
            M4 V;
            fn_8020E6CC(&r->light[i]->mtx, &V);
            fn_80270A7C(r->frustum[i]->body, &V);
            if (lbl_803D6C30[0]) {
                for (int j = 0; j < 8; j++) lbl_803D60DC[j] = Point(r->frustum[i]->corners[j], V);
                DebugDraw__QueueLine(&lbl_803D60DC[0], &lbl_803D60DC[1], lbl_80405838);
                DebugDraw__QueueLine(&lbl_803D60DC[1], &lbl_803D60DC[2], lbl_80405838);
                DebugDraw__QueueLine(&lbl_803D60DC[2], &lbl_803D60DC[3], lbl_80405838);
                DebugDraw__QueueLine(&lbl_803D60DC[3], &lbl_803D60DC[0], lbl_80405838);
                DebugDraw__QueueLine(&lbl_803D60DC[4], &lbl_803D60DC[5], lbl_80405838);
                DebugDraw__QueueLine(&lbl_803D60DC[5], &lbl_803D60DC[6], lbl_80405838);
                DebugDraw__QueueLine(&lbl_803D60DC[6], &lbl_803D60DC[7], lbl_80405838);
                DebugDraw__QueueLine(&lbl_803D60DC[7], &lbl_803D60DC[4], lbl_80405838);
                DebugDraw__QueueLine(&lbl_803D60DC[0], &lbl_803D60DC[4], lbl_80405838);
                DebugDraw__QueueLine(&lbl_803D60DC[1], &lbl_803D60DC[5], lbl_80405838);
                DebugDraw__QueueLine(&lbl_803D60DC[2], &lbl_803D60DC[6], lbl_80405838);
                DebugDraw__QueueLine(&lbl_803D60DC[3], &lbl_803D60DC[7], lbl_80405838);
            }
            SceneMgr__RenderAllBucketsCulled(arg, r->frustum[i]->body, r->draw);
            fn_802B23A0(0);
            fn_802BA2C4(2);
            MatrixStack__Pop();
            fn_802B256C();
            fn_802C00B0(-1);
        }
    }
    fn_8029939C();
    fn_80299504();
    fn_802B1D44(9);
    RenderState__Change(9, saved);
    lbl_803D6D1C.active = 0;
}
