// The texture shadows (ShadowMgr): every shadow is the picture of an instance as seen from a light, up to four lights
// each. The pictures are made before the scenes are drawn and are then projected onto the instances around it.
#define OWNS_8029BD24
#include "game/functions.h"
#include "game/camera.h"
#include "game/gfx.h"
#include "game/light.h"
#include "game/model.h"
#include "game/particle.h"

// Entry of the frustum pool.
struct PooledFrustum {
    GP(PooledFrustum) next;
    Frustum frustum;
};

struct Mtx34 {
    F32 m[3][4];
};

// The original copies the matrices here word by word, unlike Mtx44::operator=.
struct MtxWords {
    F32 m[16];
};
#define COPY_MTX(to, from) (*(MtxWords*)&(to) = *(const MtxWords*)&(from))

// Video mode of the graphics library, the first members.
struct _GXRenderModeObj {
    S32 viTVmode;
    U16 fbWidth, efbHeight;         // 0x04
};

inline void CGfxContext::Load(TevMaterial* t)
{
    if (!tevLocked && current != t) {
        GXCallDisplayList(t, t->listSize);
        current = t;
    }
}

#define kShadowDistance 25.0f       // from the light's camera to the middle of the instance
#define kShadowFar 29.5f
#define kMinShadowAngle 60.0f       // degrees, light that comes in flatter is turned up to it

extern "C" {
extern F32 lbl_80406F8C;            // 180 / pi
extern Mtx44 lbl_803D6038;          // model to view, of the instance that is drawn
extern Vec3f lbl_803D6148;          // up
extern Vec3f lbl_803D60DC[8];       // scratch for the corners of a frustum in the world
extern Color lbl_80405834[2];       // white, clears the shadow textures
extern Color lbl_80405838[2];       // blue, for debug lines
extern Color4 lbl_803A9074;         // colour of the shadows
extern S32 lbl_803D6C30[];          // draw the frustums of the shadows

int ShadowMgr__AddLight(unsigned id, HwLight* light, float size);
void ShadowMgr__RemoveLight(unsigned id, HwLight* light);
void ShadowMgr__RenderShadowTextures(Shadow* shadow);
Shadow* ShadowMgr__AllocEntry();
void ShadowMgr__ReleaseLightSlot(Shadow* shadow, int slot);

void Gfx_ClearRect(int flags, const Color* color, const F32* rect) asm("Gfx__Clear");
void SceneMgr_RenderBuckets(Scene* scene, const Frustum* frustum, const Instance* skip) asm("SceneMgr__RenderAllBucketsCulled");
int DrawModelBatches(Model* model, const Mtx44* mtx, void* colors, Skeleton* skeleton) asm("Model__DrawBatches");
}

// Allocates the manager and `count` shadows.
extern "C" void ShadowMgr__Initialize(int count)
{
    memset(&lbl_803D6D1C, 0, sizeof(ShadowMgr));
    lbl_803D6D1C.count = count;
    lbl_803D6D1C.records = (Shadow*)MemAlloc(count * sizeof(Shadow), 8);
    SList__Init(&lbl_803D6D1C.free, 0);
    SList__LinkArray(&lbl_803D6D1C.free, lbl_803D6D1C.records, lbl_803D6D1C.count, sizeof(Shadow));
    SList__Init(&lbl_803D6D1C.used, 0);
    for (Shadow* s = lbl_803D6D1C.free.head; s; s = s->next) s->handle.id = 0;
    lbl_803D6D1C.enabled = 1;
}

// Frees all shadows.
extern "C" void ShadowMgr__Reset()
{
    Shadow* s;
    for (s = lbl_803D6D1C.used.head; s; s = s->next)
        for (int i = 0; i < s->count; i++) ShadowMgr__ReleaseLightSlot(s, i);
    SList__Init(&lbl_803D6D1C.free, 0);
    SList__LinkArray(&lbl_803D6D1C.free, lbl_803D6D1C.records, lbl_803D6D1C.count, sizeof(Shadow));
    SList__Init(&lbl_803D6D1C.used, 0);
    for (s = lbl_803D6D1C.free.head; s; s = s->next) s->handle.id = 0;
    lbl_803D6D1C.enabled = 1;
}

extern "C" void ShadowMgr__Shutdown()
{
    for (Shadow* s = lbl_803D6D1C.used.head; s; s = s->next)
        for (int i = 0; i < s->count; i++) ShadowMgr__ReleaseLightSlot(s, i);
    if (lbl_803D6D1C.records) MemFree(lbl_803D6D1C.records);
    memset(&lbl_803D6D1C, 0, sizeof(ShadowMgr));
}

extern "C" void ShadowMgr__Enable() { lbl_803D6D1C.enabled = 1; }

extern "C" void ShadowMgr__Disable() { lbl_803D6D1C.enabled = 0; }

extern "C" void ShadowMgr__SetColor(float r, float g, float b, float a) { lbl_803A9074.Set(r, g, b, a); }

// Makes a shadow for an instance, with a first light if there is one. size: see ShadowMgr__AddLight. Returns its handle, 0 if
// there are no more.
extern "C" U32 ShadowMgr__CreateShadow(Instance* instance, HwLight* light, float size)
{
    Shadow* s = ShadowMgr__AllocEntry();
    if (!s) return 0;
    SList__PushFront(&lbl_803D6D1C.used, s);
    s->instance = instance;
    s->count = 0;
    s->enabled = 1;
    if (light) ShadowMgr__AddLight(s->handle.id, light, size);
    return s->handle.id;
}

// Chooses whether ShadowMgr__AddLightToAll applies to the shadow.
extern "C" void ShadowMgr__SetFollowsLight(unsigned id, int follow)
{
    Shadow* s = &lbl_803D6D1C.records[id >> 16];
    if (s->handle.id != id) return;
    s->unk_94 = follow;
}

// Gives the shadows of an instance to another one.
extern "C" void ShadowMgr__ReplaceInstance(Instance* old, Instance* instance)
{
    if (!lbl_803D6D1C.enabled) return;
    for (Shadow* s = lbl_803D6D1C.used.head; s; s = s->next)
        if (s->instance == old) s->instance = instance;
}

// Switches the shadows of an instance on or off.
extern "C" void ShadowMgr__SetInstanceShadowEnabled(Instance* instance, int enabled)
{
    if (!lbl_803D6D1C.enabled) return;
    for (Shadow* s = lbl_803D6D1C.used.head; s; s = s->next)
        if (s->instance == instance) s->enabled = enabled;
}

// Adds a directional light to a shadow: allocates its texture, frustum and matrices and makes the projection.
// size: how much of the instance the picture holds, 1 for its whole sphere. Returns 0 if it cannot.
extern "C" int ShadowMgr__AddLight(unsigned id, HwLight* light, float size)
{
    if (!(light->flags & kHwLight_Directional)) return 0;
    Shadow* s = &lbl_803D6D1C.records[id >> 16];
    if (s->handle.id != id) return 0;
    for (int i = 0; i < s->count; i++)
        if (s->lights[i] == light) return 1;
    if (s->count == 4) return 0;
    s->lights[s->count] = light;
    s->textures[s->count] = 0;
    s->frustums[s->count] = 0;
    s->projections[s->count] = 0;
    s->matrices[s->count] = 0;
    s->textures[s->count] = TextureMgr__AllocRenderTarget(0);
    if (!s->textures[s->count]) {
        ShadowMgr__ReleaseLightSlot(s, s->count);
        return 0;
    }
    s->frustums[s->count] = (PooledFrustum*)FrustumPool__Alloc();
    if (!s->frustums[s->count]) {
        ShadowMgr__ReleaseLightSlot(s, s->count);
        return 0;
    }
    s->projections[s->count] = (PooledMatrix*)MatrixPool__Alloc((int)s);
    if (!s->projections[s->count]) {
        ShadowMgr__ReleaseLightSlot(s, s->count);
        return 0;
    }
    s->matrices[s->count] = (PooledMatrix*)MatrixPool__Alloc((int)s);
    if (!s->matrices[s->count]) {
        ShadowMgr__ReleaseLightSlot(s, s->count);
        return 0;
    }
    float radius = s->instance->radius;
    float nearClip = kShadowDistance - radius;
    float farClip = kShadowFar;
    float fov = atanf((radius + radius) * size * (1.0f / kShadowDistance)) * lbl_80406F8C;
    Frustum__Setup(&s->frustums[s->count]->frustum, nearClip, farClip, 0, 0.0f, 0.0f, fov, 1.0f);
    Vec3f dir = light->pos;
    float flat = LenXZ(dir);
    float angle = Atan2(Y(dir), flat);
    float minAngle = Rad(kMinShadowAngle);
    if (!(angle >= minAngle)) SetY(dir, flat * tanf(minAngle));
    NormFast(dir);
    s->dirs[s->count] = dir * kShadowDistance;
    MatrixStack__Select(kMatrixStack_Projection);
    MatrixStack__Push();
    MatrixStack__LoadIdentity();
    MatrixStack__Perspective(fov, 1.0f, nearClip, farClip);
    PooledMatrix* projection = s->projections[s->count];
    COPY_MTX(projection->mtx, *(Mtx44*)MatrixStack__GetTop(kMatrixStack_Projection));
    MatrixStack__Pop();
    s->count++;
    return 1;
}

// Takes a light away from a shadow. The original moves only the list of lights: the textures, frustums and matrices of
// the lights behind it stay where they were.
extern "C" void ShadowMgr__RemoveLight(unsigned id, HwLight* light)
{
    Shadow* s = &lbl_803D6D1C.records[id >> 16];
    if (s->handle.id != id) return;
    int i;
    for (i = 0; i < s->count; i++)
        if (s->lights[i] == light) break;
    if (i == s->count) return;
    ShadowMgr__ReleaseLightSlot(s, i);
    if (i < s->count - 1) {
        int next = i + 1;
        memcpy(&s->lights[i], &s->lights[i + 1], (s->count - next) * 4);
    }
    s->count--;
}

extern "C" void ShadowMgr__RemoveLightFromAll(HwLight* light)
{
    for (Shadow* s = lbl_803D6D1C.used.head; s; s = s->next) ShadowMgr__RemoveLight(s->handle.id, light);
}

extern "C" void ShadowMgr__AddLightToAll(HwLight* light)
{
    for (Shadow* s = lbl_803D6D1C.used.head; s; s = s->next)
        if (s->unk_94) ShadowMgr__AddLight(s->handle.id, light, 1.0f);
}

// Makes the textures of all shadows. The instances are drawn in the colour of the shadows, without depth test, light and
// textures; the render states are locked so that the materials do not change them.
extern "C" void ShadowMgr__RenderTextures()
{
    if (!lbl_803D6D1C.enabled) return;
    if (!SceneLights__GetShadowLight()) return;
    lbl_803D6D1C.drawn = 0;
    if (!lbl_803D6D1C.used.head) return;
    MatrixStack__Select(kMatrixStack_Projection);
    MatrixStack__Push();
    RenderState__Change(kRenderState_DepthTest, 0);
    RenderState__Lock(kRenderState_DepthTest);
    RenderState__Change(kRenderState_DepthWrite, 0);
    RenderState__Lock(kRenderState_DepthWrite);
    RenderState__Change(kRenderState_Lighting, 0);
    RenderState__Lock(kRenderState_Lighting);
    for (int i = TextureStageState__GetStageCount() - 1; i >= 0; i--) {
        TextureStageState__Change(i, kTextureStage_Enabled, 0);
        TextureStageState__Lock(i, kTextureStage_Enabled);
        TextureStageState__Change(i, kTextureStage_TevMode, 0);
        TextureStageState__Lock(i, kTextureStage_TevMode);
    }
    F32 color[4];
    color[0] = lbl_803A9074.r;
    color[1] = lbl_803A9074.g;
    color[2] = lbl_803A9074.b;
    color[3] = lbl_803A9074.a;
    RenderState__Change(kRenderState_Color, Gfx__PackColorFromFloats(color));
    RenderState__Lock(kRenderState_Color);
    RenderState__Change(kRenderState_BlendMode, kBlend_Alpha);
    RenderState__Lock(kRenderState_BlendMode);
    Color unpacked;
    Gfx__UnpackColor(&unpacked, RenderState__Get(kRenderState_Color));
    Color tevColor;
    tevColor.r = unpacked.r;
    tevColor.g = unpacked.g;
    tevColor.b = unpacked.b;
    tevColor.a = unpacked.a;
    GXSetTevColor(3, tevColor);
    gGfxContext->Load(gGfxContext->textureMaterial);
    gGfxContext->tevLocked = 1;
    TexBind__Lock(-1);
    for (Shadow* s = lbl_803D6D1C.used.head; s; s = s->next) ShadowMgr__RenderShadowTextures(s);
    MatrixStack__Select(kMatrixStack_Projection);
    MatrixStack__Pop();
    Gfx__SetFullViewport();
    RenderState__Unlock(kRenderState_DepthTest);
    RenderState__Unlock(kRenderState_DepthWrite);
    RenderState__Unlock(kRenderState_Lighting);
    RenderState__Unlock(kRenderState_Color);
    RenderState__Unlock(kRenderState_BlendMode);
    TextureStageState__UnlockAll();
    gGfxContext->tevLocked = 0;
    TexBind__Unlock(-1);
}

// Draws the instance of a shadow into the texture of each of its lights.
extern "C" void ShadowMgr__RenderShadowTextures(Shadow* s)
{
    if (!s->count || !s->enabled || (s->instance->flags & kInstanceHidden)) return;
    lbl_804057E4 = s->instance;
    lbl_803D6D1C.drawing = 1;
    int lod = 0;
    Model* model;
    if (s->instance->flags & kInstanceLods) model = s->instance->lods->models[lod];
    else model = s->instance->model;
    for (int i = 0; i < s->count; i++) {
        HwLight* light = s->lights[i];   // not used, but the registers need it
        Vec3f eye;
        eye = s->instance->center + s->dirs[i];
        Matrix__LookAt(&eye, &s->instance->center, &lbl_803D6148, (char*)&lbl_803D5FB8);
        COPY_MTX(s->matrices[i]->mtx, lbl_803D5FB8);
        lbl_803D6038.Mul(s->instance->mtx, lbl_803D5FB8);
        MatrixStack__Select(kMatrixStack_Projection);
        MatrixStack__Load(&s->projections[i]->mtx);
        TextureMgr__BindRenderTarget(0, s->textures[i], 1);
        U16 width, height;
        TextureMgr__GetRenderTargetBinds(0, s->textures[i], 0, &width, &height, 0);
        F32 rect[4];
        rect[0] = 0.0f;
        rect[1] = 0.0f;
        rect[2] = (float)width / (float)gScreenWidth.mode->fbWidth;
        rect[3] = (float)height / (float)gScreenWidth.mode->efbHeight;
        Gfx_ClearRect(1, lbl_80405834, rect);
        Gfx__SetViewport(1, 1, width - 2, height - 2);   // the border stays white
        RenderState__Change(kRenderState_CullWinding, (lbl_804057E4->flags & 2) == 0);
        // The first has no result and the second no parameter, but the registers need this form.
        TexBind__CopyFramebuffer(DrawModelBatches(model, &s->instance->mtx, s->instance->colors[lod], s->instance->skeleton));
    }
    lbl_803D6D1C.drawn = 1;
    lbl_803D6D1C.drawing = 0;
}

// Sets a 4x4 matrix, for row vectors, from a 3x4 matrix of the graphics library, for column vectors.
static inline void SetFromMtx34(Mtx44& d, const Mtx34& s)
{
    float a = s.m[0][0], b = s.m[0][1], c = s.m[0][2], x = s.m[0][3];
    float e = s.m[1][0], f = s.m[1][1], g = s.m[1][2], y = s.m[1][3];
    float i = s.m[2][0], j = s.m[2][1], k = s.m[2][2], z = s.m[2][3];
    d.m[0][0] = a; d.m[1][0] = b; d.m[2][0] = c; d.m[3][0] = x;
    d.m[0][1] = e; d.m[1][1] = f; d.m[2][1] = g; d.m[3][1] = y;
    d.m[0][2] = i; d.m[1][2] = j; d.m[2][2] = k; d.m[3][2] = z;
    d.m[0][3] = 0.0f; d.m[1][3] = 0.0f; d.m[2][3] = 0.0f; d.m[3][3] = 1.0f;
}

#define DRAW_EDGE(a, b) DebugDraw__QueueLine(&lbl_803D60DC[a], &lbl_803D60DC[b], lbl_80405838)

// Projects the shadows: draws the instances of a scene that are in the frustum of a shadow once more, with its texture.
extern "C" void ShadowMgr__ProjectShadows(Scene* scene)
{
    if (!lbl_803D6D1C.enabled) return;
    if (!lbl_803D6D1C.used.head) return;
    if (!lbl_803D6D1C.drawn) return;
    if (!SceneLights__GetShadowLight()) return;
    lbl_803D6D1C.active = 1;
    int fog = RenderState__Get(kRenderState_Fog);
    RenderState__Unlock(kRenderState_Fog);
    RenderState__Change(kRenderState_Fog, 0);
    RenderState__Lock(kRenderState_Fog);
    RenderState__Change(kRenderState_Lighting, 0);
    RenderState__Lock(kRenderState_Lighting);
    ProjectedTexture__Begin(0);
    ProjectedTexture__BeginPass(2);
    Shadow* next = lbl_803D6D1C.used.head;
    while (next) {
        Shadow* s = next;
        next = next->next;
        if (s->instance->flags & kInstanceHidden) continue;
        for (int i = 0; i < s->count; i++) {
            U16 texture;
            TextureMgr__GetRenderTargetSecondaryBinds(0, s->textures[i], &texture, 0, 0, 0);
            TextureStageState__SetupStage(0, 1, texture, 3, 0, 0, 1);
            TextureStageState__Lock(0, kTextureStage_Enabled);
            TextureStageState__Lock(0, kTextureStage_Texture);
            TextureStageState__Lock(0, kTextureStage_TevMode);
            TextureStageState__Lock(0, kTextureStage_WrapS);
            TextureStageState__Lock(0, kTextureStage_WrapT);
            TextureStageState__Lock(0, kTextureStage_Filter);
            TextureStageState__SelectStage(0);
            MatrixStack__Select(kMatrixStack_Texture);
            MatrixStack__Push();
            TexBind__SetWrap(texture, 0, 0, 0);
            TexBind__SetFilter(texture, 1, 0);
            TexBind__Bind(texture, 0, 0);
            TexBind__Lock(-1);
            Mtx44 projection;
            Mtx34 lightProjection;
            float angle = atanf(s->instance->radius * 2.0f * (1.0f / kShadowDistance));
            float fov = angle * lbl_80406F8C;
            float aspect = 1.0f;
            C_MTXLightPerspective(&lightProjection, fov, aspect, 0.5f, -0.5f, 0.5f, 0.5f);
            SetFromMtx34(projection, lightProjection);
            MatrixStack__MultMatrix(&projection);
            MatrixStack__MultMatrix(&s->matrices[i]->mtx);
            Mtx44 lightToWorld;
            Matrix__InvertAffine(&s->matrices[i]->mtx, &lightToWorld);
            Frustum__TransformToWorld(&s->frustums[i]->frustum, &lightToWorld);
            if (lbl_803D6C30[0]) {
                for (int j = 0; j < 8; j++) lbl_803D60DC[j] = lightToWorld.Transform(s->frustums[i]->frustum.corners[j]);
                DRAW_EDGE(0, 1);
                DRAW_EDGE(1, 2);
                DRAW_EDGE(2, 3);
                DRAW_EDGE(3, 0);
                DRAW_EDGE(4, 5);
                DRAW_EDGE(5, 6);
                DRAW_EDGE(6, 7);
                DRAW_EDGE(7, 4);
                DRAW_EDGE(0, 4);
                DRAW_EDGE(1, 5);
                DRAW_EDGE(2, 6);
                DRAW_EDGE(3, 7);
            }
            SceneMgr_RenderBuckets(scene, &s->frustums[i]->frustum, s->instance);
            TextureStageState__SelectStage(0);
            MatrixStack__Select(kMatrixStack_Texture);
            MatrixStack__Pop();
            TextureStageState__UnlockAll();
            TexBind__Unlock(-1);
        }
    }
    ProjectedTexture__End();
    ProjectedTexture__EndPass();
    RenderState__Unlock(kRenderState_Fog);
    RenderState__Change(kRenderState_Fog, fog);
    lbl_803D6D1C.active = 0;
}

// Takes a shadow off the free list and gives it a handle: its index and a serial number, together never 0.
extern "C" Shadow* ShadowMgr__AllocEntry()
{
    Shadow* s = (Shadow*)SList__PopFront(&lbl_803D6D1C.free);
    if (!s) return 0;
    s->handle.part.index = s - lbl_803D6D1C.records;
    s->handle.part.serial = lbl_803D6D1C.serial++;
    if (s->handle.id == 0) s->handle.part.serial = lbl_803D6D1C.serial++;
    s->instance = 0;
    s->count = 0;
    s->unk_94 = 0;
    return s;
}

// Frees the texture, the frustum and the matrices that a shadow has for a light.
extern "C" void ShadowMgr__ReleaseLightSlot(Shadow* s, int slot)
{
    if (s->textures[slot]) {
        TextureMgr__FreeRenderTarget(0, s->textures[slot]);
        s->textures[slot] = 0;
    }
    if (s->frustums[slot]) {
        FrustumPool__Free(s->frustums[slot]);
        s->frustums[slot] = 0;
    }
    if (s->projections[slot]) {
        MatrixPool__Free(s->projections[slot]);
        s->projections[slot] = 0;
    }
    if (s->matrices[slot]) {
        MatrixPool__Free(s->matrices[slot]);
        s->matrices[slot] = 0;
    }
}
