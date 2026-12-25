#include "port/types.h"
#include "math/vec.h"
struct M4 {
    F32 m[16];
    M4& operator=(const M4& o)
    {
        m[0] = o.m[0]; m[1] = o.m[1]; m[2] = o.m[2]; m[3] = o.m[3];
        m[4] = o.m[4]; m[5] = o.m[5]; m[6] = o.m[6]; m[7] = o.m[7];
        m[8] = o.m[8]; m[9] = o.m[9]; m[10] = o.m[10]; m[11] = o.m[11];
        m[12] = o.m[12]; m[13] = o.m[13]; m[14] = o.m[14]; m[15] = o.m[15];
        return *this;
    }
    Vec3f Pos() const { return Vec3f(m[12], m[13], m[14]); }
};
struct Lst { GP(void) head; S32 a, b, c; };
struct Fade { S32 on; F32 light; F32 fog; F32 in; F32 out; F32 length; F32 time; };
struct Mgr {
    char pad0[0x20]; Lst lists[20]; char pad160[0x474 - 0x160]; S32 f474; S32 f478; S32 f47c; S32 slot[20];
    char pad4d0[0x568 - 0x4d0]; Fade fade; char pad584[0x59c - 0x584];
    M4 view; Vec3f eye; F32 depth; F32 scale; S32 fogOn; F32 nearZ; F32 farZ; F32 invRange; };
struct Proj { S32 f0; F32 f4; char pad8[8]; F32 nearZ; F32 farZ; };
struct Cam { char pad0[0xc]; Proj proj; };
extern "C" {
extern Mgr gParticleSystem;
extern S32 lbl_803D6BE8[];
extern S32 lbl_803D681C[];
extern S32 gGfxContext;
extern char lbl_803D5FB8[];
extern char lbl_80405824[1];
int fn_802B1C34(int);
Cam* SceneMgr__FindSceneByType(int);
Cam* SceneMgr__FindSceneInListByType(Cam*, int);
Vec3f* fn_8028AC10(void);
void SceneLights__ApplyAmbient(Vec3f, float);
void fn_802BA2C4(int);
void MatrixStack__LoadIdentity(void);
void RenderState__Change(int, int);
void MatrixStack__Load(void*);
void fn_802B1CE8(void);
void RenderState__SetDefaults(void);
void TevMaterial__Bind(int, int);
void fn_802B23A0(int);
void MatrixStack__Push(void);
M4* fn_802BA2CC(int);
int fn_80297F04(S32*);
void GXClearVtxDesc(void);
void GXSetVtxDesc(int, int);
void Gfx__SetMaterialChannel(int, int, void*);
int fn_8028E4C4(int, int, S32*);
void MatrixStack__Pop(void);
int ParticleMgr__FlushVertexBuffers(void);
int fn_802B1C0C(int);
void fn_8028AC74(void);
}
static inline float Min(float a, float b) { if (!(a >= b)) return a; return b; }
extern "C" void fn_8028E024(Cam* cam)
{
    int i;
    for (i = 0; i < 20; i++)
        if (gParticleSystem.slot[i] && gParticleSystem.lists[i].head) break;
    if (i == 20) return;
    gParticleSystem.fogOn = fn_802B1C34(9) && lbl_803D6BE8[0];
    Proj* p = &cam->proj;
    gParticleSystem.nearZ = p->nearZ;
    gParticleSystem.farZ = p->farZ;
    gParticleSystem.invRange = 1.0f / (gParticleSystem.farZ - gParticleSystem.nearZ);
    gParticleSystem.scale = 100.0f / p->f4;
    int idx = 0;
    Cam* c = SceneMgr__FindSceneByType(0);
    while (c && c != cam) {
        idx++;
        c = SceneMgr__FindSceneInListByType(c, 0);
    }
    if (gParticleSystem.fade.on) {
        float f = 1.0f;
        if (!(gParticleSystem.fade.time >= gParticleSystem.fade.in)) f = gParticleSystem.fade.time / gParticleSystem.fade.in;
        else if (!(gParticleSystem.fade.time <= gParticleSystem.fade.out))
            f -= (gParticleSystem.fade.time - gParticleSystem.fade.out) / (gParticleSystem.fade.length - gParticleSystem.fade.out);
        float light = (gParticleSystem.fade.light - 1.0f) * f + 1.0f;
        float fog = (gParticleSystem.fade.fog - 1.0f) * f + 1.0f;
        Vec3f v;
        v.x = fn_8028AC10()->x * light;
        v.y = fn_8028AC10()->y * light;
        v.z = fn_8028AC10()->z * light;
        v.x = Min(v.x, 1.0f);
        v.y = Min(v.y, 1.0f);
        v.z = Min(v.z, 1.0f);
        SceneLights__ApplyAmbient(v, fog);
    }
    fn_802BA2C4(1);
    MatrixStack__LoadIdentity();
    RenderState__Change(0x18, 1);
    fn_802BA2C4(1);
    MatrixStack__Load(lbl_803D5FB8);
    fn_802B1CE8();
    RenderState__SetDefaults();
    TevMaterial__Bind(gGfxContext, 0xf);
    fn_802B23A0(0);
    fn_802BA2C4(2);
    MatrixStack__Push();
    MatrixStack__LoadIdentity();
    RenderState__Change(0x15, 0xa);
    RenderState__Change(2, 2);
    fn_802BA2C4(0);
    MatrixStack__Push();
    gParticleSystem.view = *fn_802BA2CC(0);
    gParticleSystem.eye = gParticleSystem.view.Pos();
    gParticleSystem.depth = gParticleSystem.eye.Ref().z;
    S32 count = 0;
    gParticleSystem.f474 = 0;
    gParticleSystem.f47c = 0;
    fn_80297F04(&count);
    RenderState__Change(2, 2);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 3);
    GXSetVtxDesc(0xb, 3);
    GXSetVtxDesc(0xd, 2);
    Gfx__SetMaterialChannel(gGfxContext, 1, lbl_80405824);
    for (int j = 0; j < 20; j++)
        if (gParticleSystem.slot[j]) fn_8028E4C4(j, idx, &count);
    fn_802BA2C4(0);
    MatrixStack__Pop();
    fn_802B23A0(0);
    fn_802BA2C4(2);
    MatrixStack__Pop();
    ParticleMgr__FlushVertexBuffers();
    fn_802B1C0C(0x16);
    RenderState__Change(6, 1);
    if (lbl_803D681C[0]) fn_8028AC74();
}
