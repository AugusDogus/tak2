// Views (projection, viewport, fog, clearing), the drawing of a model's batches, and the lines, spheres and capsules for debugging.
#define OWNS_802B3FBC
#include "game/functions.h"
#include "math/geom.h"
#include "game/camera.h"
#include "game/gfx.h"
#include "game/light.h"
#include "game/model.h"
#include "game/offset.h"
#include "game/texture.h"

extern "C" {
extern const F32 lbl_80406F70;              // pi / 2
extern Mtx44 lbl_803DA554;                  // from the view to the environment map
extern Mtx44 lbl_803DA5E4;                  // model to view, of the model that is drawn
extern Vec3f lbl_803DA624[12];              // points of the unit circle in the xy plane
extern Color lbl_804058B8;                  // material colour of the models
extern TevMaterial* lbl_804058C0;           // setup of the debug lines, made when they are drawn first
extern Color lbl_804058C4;                  // material colour of the debug lines

void DCFlushRange(void* data, unsigned size);
void DCFlushRangeNoSync(void* data, unsigned size);
void GXSetArray_stride(int array, void* data, int stride) asm("GXSetArray");
void BindWrap(int texture, int wrapS, int wrapT, int force) asm("TexBind__SetWrap");
void BindFilter(int texture, int filter, int force) asm("TexBind__SetFilter");
void CopyToDisplay(int flags, Color* clearColor, Vec4f* viewport) asm("Gfx__Clear");

float View__GetDisplayAspect(View* self);
void Model__DrawShadowBatches(Model* model, Mtx44* mtx);
void DebugDraw__QueueLine(const Vec3f* from, const Vec3f* to, const Color* color);
void View__UpdateFrustum(View* self);
void View__SetClearColorEnable(View* self, int clear);
void View__SetViewportRect(View* self, float x, float y, float width, float height);
Mtx44* View__ApplyProjection(View* self);
}

// Model::flags
enum {
    kModelDepthWrite = 0x8,                 // the batches choose whether they write depth
    kModelColors = 0x10,
    kModelSkinned = 0x40,
    kModelLit = 0x100,
    kModelColors32 = 0x400,                 // vertex colours of 4 bytes instead of 2
    kModelEnvironmentMap = 0x2000,
    kModelShadow = 0x4000                   // has batches that cast a shadow
};

// ModelBatch::flags
enum {
    kBatchTwoSided = 0x2,
    kBatchShadow = 0x20,
    kBatchNoDepthWrite = 0x40
};

// GX vertex attributes and matrix arrays.
enum {
    kGXPosition = 9,
    kGXNormal = 10,
    kGXColor0 = 11,
    kGXTexCoord0 = 13,
    kGXPositionMatrices = 21,
    kGXNormalMatrices = 22,
    kGXTextureMatrices = 23
};

struct GXMtx { F32 m[3][4]; };
struct GXNormalMtx { F32 m[3][3]; };

// FrameBlock with its constructor.
struct NewFrameBlock : FrameBlock {
    NewFrameBlock(unsigned n)
    {
        data = (char*)MemAlloc(n, 0x20);
        MemDebugStub(data);
        size = n;
        used = 0;
    }
};

static inline char* BlockAlloc(FrameBlock* b, unsigned n)
{
    if (b->size - b->used >= n) {
        char* p = b->data + b->used;
        b->used += n;
        return p;
    }
    return 0;
}

// Memory that stays valid until the GPU has drawn the frame. Large requests get a block of their own.
static inline char* FrameAlloc(FrameMemory* memory, unsigned n)
{
    n = (n + 0x1F) & ~0x1F;
    FrameBlock* b = memory->blocks.head;
    char* p = 0;
    if (n > 0x8000) {
        b = new NewFrameBlock(n);
        MemDebugStub(b);
        p = BlockAlloc(b, n);
        memory->blocks.AddTail(b);
    }
    while (b && !p) {
        p = BlockAlloc(b, n);
        if (!p) b = b->next;
    }
    if (!p) {
        b = new NewFrameBlock(0x8000);
        MemDebugStub(b);
        p = BlockAlloc(b, n);
        memory->blocks.AddHead(b);
    }
    return p;
}

inline void CGfxContext::Load(TevMaterial* t)
{
    if (!tevLocked && current != t) {
        GXCallDisplayList(t, t->listSize);
        current = t;
    }
}

// Rotation of a matrix times an affine matrix.
static inline Mtx44 operator*(const Mat33& a, const Mtx44& b)
{
    PORT_TEMP0(Mtx44, t);
    t.m[0][0] = a.m[0] * b.m[0][0] + a.m[1] * b.m[1][0] + a.m[2] * b.m[2][0];
    t.m[0][1] = a.m[0] * b.m[0][1] + a.m[1] * b.m[1][1] + a.m[2] * b.m[2][1];
    t.m[0][2] = a.m[0] * b.m[0][2] + a.m[1] * b.m[1][2] + a.m[2] * b.m[2][2];
    t.m[0][3] = 0.0f;
    t.m[1][0] = a.m[3] * b.m[0][0] + a.m[4] * b.m[1][0] + a.m[5] * b.m[2][0];
    t.m[1][1] = a.m[3] * b.m[0][1] + a.m[4] * b.m[1][1] + a.m[5] * b.m[2][1];
    t.m[1][2] = a.m[3] * b.m[0][2] + a.m[4] * b.m[1][2] + a.m[5] * b.m[2][2];
    t.m[1][3] = 0.0f;
    t.m[2][0] = a.m[6] * b.m[0][0] + a.m[7] * b.m[1][0] + a.m[8] * b.m[2][0];
    t.m[2][1] = a.m[6] * b.m[0][1] + a.m[7] * b.m[1][1] + a.m[8] * b.m[2][1];
    t.m[2][2] = a.m[6] * b.m[0][2] + a.m[7] * b.m[1][2] + a.m[8] * b.m[2][2];
    t.m[2][3] = 0.0f;
    t.m[3][0] = b.m[3][0];
    t.m[3][1] = b.m[3][1];
    t.m[3][2] = b.m[3][2];
    t.m[3][3] = 1.0f;
    return t;
}

// Lighting is on, unless its render state is locked at 0.
static inline int LightingOn()
{
    if (RenderState__Get(kRenderState_Lighting) == 0 && RenderState__IsLocked(kRenderState_Lighting) != 0) return 0;
    return lbl_803D6BE4[0];
}

// Scene with the drawing counters, which SceneStats does not name.
struct CountedScene {
    char unk_000[0x35C];
    S32 triangles, stripTriangles, listTriangles;
    S32 vertices;
    S32 drawnTriangles;
    char unk_370[0x34];
    S32 bones;                              // 0x3A4
};
// The table of scenes; only the scene that is drawn is used here.
struct SceneTable {
    char unk_00[0x3C];
    CountedScene* current;
};
extern "C" SceneTable lbl_803D6A08;

static inline void CountTriangles(const ModelBatch* batch)
{
    if (lbl_803D6A08.current) {
        lbl_803D6A08.current->triangles += batch->triangleCount;
        if (lbl_804057E4->state & 4) lbl_803D6A08.current->stripTriangles += batch->triangleCount;
        else lbl_803D6A08.current->listTriangles += batch->triangleCount;
    }
    if (lbl_803D6A08.current) lbl_803D6A08.current->drawnTriangles += batch->triangleCount;
}

extern "C" {

// Sets the default view of the display: the whole screen.
void View__Init(View* self)
{
    memset(self, 0, sizeof(View));
    DisplayInfo* display = &gScreenWidth;
    self->SetNearClip(display->nearZ);
    self->SetFarClip(display->farZ);
    self->SetFov(display->fov);
    self->SetFogStart(display->fogStart);
    self->SetFogEnd(display->fogEnd);
    self->SetFogOn(display->fog);
    self->fogColor = display->fogColor;
    self->fogMode = display->fogMode;
    self->fogDensity = display->fogDensity;
    self->clearColor = OFF(Color, display, 0x34);
    View__SetClearColorEnable(self, display->flags & 1);
    View__SetViewportRect(self, 0.0f, 0.0f, 1.0f, 1.0f);
}

// Width of the display divided by its height.
float View__GetDisplayAspect(View* self)
{
    return 4.0f / 3.0f;
}

void fn_802B4108() {}

// Draws the batches of a model. A skinned model gets a position, normal and environment matrix for each bone of the
// skeleton. While shadows are rendered, only the batches that cast one are drawn.
void Model__DrawBatches(Model* model, Mtx44* mtx, void* colors, Skeleton* skeleton)
{
    int flags = model->flags;
    int shadow = lbl_803D6D1C.active;
    int channel = 0;
    lbl_803DA5E4 = *mtx * lbl_803D5FB8;
    if (shadow) {
        if (flags & kModelSkinned) return;
        if (flags & kModelShadow) Model__DrawShadowBatches(model, &lbl_803DA5E4);
        return;
    }
    Profiler__Start(3);
    if ((flags & kModelLit) && !(lbl_804057E4->flags & 0x80)) {
        if (LightingOn()) channel |= 2;
    }
    if (flags & kModelColors) {
        if (!colors && model->colorSetCount == 1) colors = model->colorSets[0];
        channel |= 1;
    }
    Gfx__SetMaterialChannel(gGfxContext, channel, &lbl_804058B8);
    if (flags & kModelSkinned) {
        Bone* bone = skeleton->bones;
        GXMtx* positions = (GXMtx*)FrameAlloc(lbl_8040586C, skeleton->boneCount * sizeof(GXMtx));
        GXNormalMtx* normals = (GXNormalMtx*)FrameAlloc(lbl_8040586C, skeleton->boneCount * sizeof(GXNormalMtx));
        GXMtx* environment;
        if (flags & kModelEnvironmentMap) environment = (GXMtx*)FrameAlloc(lbl_8040586C, skeleton->boneCount * sizeof(GXMtx));
        for (U16 i = 0; i < skeleton->boneCount; i++) {
            PORT_TEMP0(Mtx44, world);
            PORT_TEMP0(GXMtx, inverse);
            world.Mul(bone->world, lbl_803DA5E4);
            Matrix__ToGXMtxThunk(&world, &positions[i]);
            PSMTXInvXpose(&positions[i], &inverse);
            for (int r = 0; r < 3; r++)
                for (int c = 0; c < 3; c++) normals[i].m[r][c] = inverse.m[r][c];
            if (flags & kModelEnvironmentMap) {
                Mat33 rot(world);
                PORT_TEMP0(Mtx44, env);
                env = rot * lbl_803DA554;
                Matrix__ToGXMtxThunk(&env, &environment[i]);
            }
            bone++;
        }
        DCFlushRangeNoSync(positions, skeleton->boneCount * sizeof(GXMtx));
        DCFlushRange(normals, skeleton->boneCount * sizeof(GXNormalMtx));
        GXSetArray_stride(kGXPositionMatrices, positions, sizeof(GXMtx));
        GXSetArray_stride(kGXNormalMatrices, normals, sizeof(GXNormalMtx));
        if (flags & kModelEnvironmentMap) {
            DCFlushRange(environment, skeleton->boneCount * sizeof(GXMtx));
            GXSetArray_stride(kGXTextureMatrices, environment, sizeof(GXMtx));
        }
    } else {
        MatrixStack__Select(kMatrixStack_Model);
        MatrixStack__Load(&lbl_803DA5E4);
        if (flags & kModelEnvironmentMap) {
            Mat33 rot(lbl_803DA5E4);
            PORT_TEMP0(Mtx44, env);
            env = rot * lbl_803DA554;
            GXMtx* environment = (GXMtx*)FrameAlloc(lbl_8040586C, 0x40);
            Matrix__ToGXMtxThunk(&env, environment);
            DCFlushRange(environment, sizeof(GXMtx));
            GXSetArray_stride(kGXTextureMatrices, environment, sizeof(GXMtx));
        }
    }
    GXSetArray_stride(kGXPosition, model->positions, 12);
    GXSetArray_stride(kGXNormal, model->normals, 3);
    GXSetArray_stride(kGXTexCoord0, model->texCoords, 8);
    GXSetArray_stride(kGXTexCoord0 + 1, model->texCoords, 8);
    GXSetArray_stride(kGXTexCoord0 + 2, model->texCoords, 8);
    GXSetArray_stride(kGXTexCoord0 + 3, model->texCoords, 8);
    GXSetArray_stride(kGXTexCoord0 + 4, model->texCoords, 8);
    GXSetArray_stride(kGXTexCoord0 + 5, model->texCoords, 8);
    GXSetArray_stride(kGXTexCoord0 + 6, model->texCoords, 8);
    GXSetArray_stride(kGXTexCoord0 + 7, model->texCoords, 8);
    GXSetArray_stride(kGXColor0, colors, flags & kModelColors32 ? 4 : 2);
    GXFlush();
    int noDepthWrite = RenderState__Get(kRenderState_DepthWrite) == 0;
    for (ModelBatch* batch = model->batches; batch; batch = batch->next) {
        Material* material = batch->material;
        int batchFlags = batch->flags;
        int count = material->count;
        MaterialStage* stage = material->stages;
        RenderState__Change(kRenderState_CullMode, batchFlags & kBatchTwoSided ? 2 : 1);
        RenderState__Change(kRenderState_BlendMode, stage->blendMode);
        if (!noDepthWrite && (flags & kModelDepthWrite))
            RenderState__Change(kRenderState_DepthWrite, !(batchFlags & kBatchNoDepthWrite));
        RenderState__Change(kRenderState_AlphaRef, stage->flags & 0x40 ? 0x60 : 0);
        int unit = 0;
        for (int i = 0; i < count; i++, stage++) {
            BindWrap(stage->texture, stage->wrapS, stage->wrapT, 0);
            BindFilter(stage->texture, stage->filter, 0);
            unit = TexBind__Bind(stage->texture, unit, i);
        }
        gGfxContext->Load(batch->tev);
        GXCallDisplayList(batch->displayList, batch->size);
        CountTriangles(batch);
    }
    if (lbl_803D6A08.current) lbl_803D6A08.current->vertices += model->vertexCount;
    if (skeleton && lbl_803D6A08.current) lbl_803D6A08.current->bones += skeleton->boneCount;
    Profiler__Stop(3);
}

// Draws the batches of a model that cast a shadow. `mtx` is the matrix from the model to the view.
void Model__DrawShadowBatches(Model* model, Mtx44* mtx)
{
    MatrixStack__Select(kMatrixStack_Model);
    MatrixStack__Load(mtx);
    GXSetArray_stride(kGXPosition, model->positions, 12);
    GXSetArray_stride(kGXTexCoord0, model->texCoords, 8);
    GXFlush();
    for (ModelBatch* batch = model->batches; batch; batch = batch->next) {
        if (batch->flags & kBatchShadow) {
            RenderState__Change(kRenderState_CullMode, batch->flags & kBatchTwoSided ? 2 : 1);
            GXCallDisplayList(batch->displayList, batch->size);
            CountTriangles(batch);
        }
    }
    if (lbl_803D6A08.current) lbl_803D6A08.current->vertices += model->vertexCount;
}

}

// The write-gather pipe of the graphics processor, by its address.
union GXPipe {
    U8 u8;
    F32 f32;
};
extern "C" volatile GXPipe GXWGFifo[] asm("0xCC008000");
#define GX_PIPE GXWGFifo[0]
static inline void SendPosition(F32 x, F32 y, F32 z) { GX_PIPE.f32 = x; GX_PIPE.f32 = y; GX_PIPE.f32 = z; }
static inline void SendColor(U8 r, U8 g, U8 b, U8 a) { GX_PIPE.u8 = r; GX_PIPE.u8 = g; GX_PIPE.u8 = b; GX_PIPE.u8 = a; }

extern "C" {

// Draws the queued debug lines and empties the queue.
int DebugDraw__Flush()
{
    if (lbl_804058BC) {
        if (!lbl_804058C0) {
            Material material;
            material.count = 0;
            lbl_804058C0 = (TevMaterial*)TevMaterialCache__Get(gGfxContext, &material, 0, 0);
        }
        RenderState__Change(kRenderState_CullMode, 2);
        RenderState__Change(kRenderState_KonstAlpha0, RenderState__FloatToBits(1.0f));
        gGfxContext->Load(lbl_804058C0);
        Gfx__SetMaterialChannel(gGfxContext, 1, &lbl_804058C4);
        GXSetLineWidth(12, 0);
        GXClearVtxDesc();
        GXSetVtxDesc(kGXPosition, 1);
        GXSetVtxDesc(kGXColor0, 1);
        GXBegin(0xA8, 0, lbl_804058BC * 2);         // lines
        for (U32 i = 0; i < lbl_804058BC; i++) {
            DebugLine* l = &lbl_803DA6B4[i];
            SendPosition(l->from.x, l->from.y, l->from.z);
            SendColor(l->color.r, l->color.g, l->color.b, l->color.a);
            SendPosition(l->to.x, l->to.y, l->to.z);
            SendColor(l->color.r, l->color.g, l->color.b, l->color.a);
        }
        RenderState__SetDefaults();
        lbl_804058BC = 0;
    }
}

// Lines beyond the 32nd of a frame are dropped.
void DebugDraw__QueueLine(const Vec3f* from, const Vec3f* to, const Color* color)
{
    if (lbl_804058BC > 31) return;
    DebugLine* l = &lbl_803DA6B4[lbl_804058BC++];
    l->from = *from;
    l->to = *to;
    l->color = *color;
}

// Would draw a point.
void DebugDraw__Point_802B58C0(const Vec3f* pos, float size, const Color* color) {}

// Wireframe sphere: six vertical circles and the equator.
void DebugDraw__Sphere_802B58C4(const Vec3f* center, float radius, const Color* color)
{
    PORT_TEMP0(Mtx44, ring);
    Vec3f points[12];
    for (int i = 0; i <= 6; i++) {
        switch (i) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            ring.Ref().SetRotY(lbl_80406F68 * (float)i / 6.0f);
            break;
        case 6:
            ring.Ref().SetRotX(lbl_80406F70);
            break;
        }
        ring.PostScale(radius);
        ring.m[3][0] = center->x;
        ring.m[3][1] = center->y;
        ring.m[3][2] = center->z;
        Matrix__TransformPoints(&ring, lbl_803DA624, points, 12);
        unsigned j;
        for (j = 0; j <= 10; j++) DebugDraw__QueueLine(&points[j], &points[j + 1], color);
        DebugDraw__QueueLine(&points[j], &points[0], color);
    }
}

// Wireframe capsule between two points: six lengthwise outlines, each a circle split at the middle, and the circles at both ends.
void DebugDraw__Capsule(const Vec3f* from, const Vec3f* to, float radius, const Color* color)
{
    PORT_TEMP(Vec3f, mid)((*from + *to) * 0.5f);
    Vec3f dir = *to - *from;
    if (!Normalize(dir)) {
        DebugDraw__Sphere_802B58C4(&mid, radius, color);
        return;
    }
    // A side axis from the two larger components of the direction.
    Vec3f side;
    Vec3f d = Abs(dir);
    if (d.x < d.y) {
        if (d.x < d.z) side.Set(0.0f, dir.z, -dir.y);
        else side.Set(dir.y, -dir.x, 0.0f);
    } else {
        if (d.y < d.z) side.Set(-dir.z, 0.0f, dir.x);
        else side.Set(dir.y, -dir.x, 0.0f);
    }
    NormFast(side);
    Mtx44 frame;
    frame.SetTranslate(mid);
    frame.SetRow(0, side);
    frame.SetRow(1, dir);
    frame.SetRow(2, Cross(side, dir));
    PORT_TEMP0(Mtx44, ring);
    Vec3f points[12];
    Vec3f half = *to - mid;
    Vec3f full = half * 2.0f;
    PORT_TEMP0(Vec3f, last);
    unsigned j;
    for (int i = 0; i <= 5; i++) {
        ring.SetRotY(lbl_80406F68 * (float)i / 6.0f);
        ring.PostScale(radius);
        ring = ring * frame;
        Matrix__TransformPoints(&ring, lbl_803DA624, points, 12);
        points[0] += half;
        for (j = 0; j <= 5; j++) {
            points[j + 1] += half;
            DebugDraw__QueueLine(&points[j], &points[j + 1], color);
        }
        last = points[6];
        points[6] -= full;
        DebugDraw__QueueLine(&last, &points[6], color);
        for (j = 6; j <= 10; j++) {
            points[j + 1] -= half;
            DebugDraw__QueueLine(&points[j], &points[j + 1], color);
        }
        last = points[0] - full;
        DebugDraw__QueueLine(&points[j], &last, color);
        DebugDraw__QueueLine(&last, &points[0], color);
    }
    ring.SetRotX(lbl_80406F70);
    ring.PostScale(radius);
    ring = ring * frame;
    Matrix__TransformPoints(&ring, lbl_803DA624, points, 12);
    points[0] += half;
    for (j = 0; j <= 10; j++) {
        points[j + 1] += half;
        DebugDraw__QueueLine(&points[j], &points[j + 1], color);
    }
    DebugDraw__QueueLine(&points[j], &points[0], color);
    points[0] -= full;
    for (j = 0; j <= 10; j++) {
        points[j + 1] -= full;
        DebugDraw__QueueLine(&points[j], &points[j + 1], color);
    }
    DebugDraw__QueueLine(&points[j], &points[0], color);
}

// Constructs a view with values of its own instead of those of the display.
View* View__InitOffscreen(View* self)
{
    Frustum__ctor((char*)&self->frustum);
    memset(self, 0, sizeof(View));
    self->SetAspect(4.0f / 3.0f);
    self->SetFov(65.0f);
    self->SetNearClip(1.0f);
    self->SetFarClip(190.0f);
    self->SetFogStart(50.0f);
    self->SetFogEnd(90.0f);
    View__SetClearColorEnable(self, 1);
    return self;
}

// Makes the view current: loads its projection, fog and viewport. The fog state is locked while the fog is off.
int View__Apply(View* self)
{
    self->applying = 1;
    if (self->frustumDirty) {
        View__UpdateFrustum(self);
        self->savedFogOn = self->fogOn;
        self->savedFogCulls = self->frustum.fogCulls;
        self->savedFrustumFogOn = self->frustum.fogOn;
    }
    MatrixStack__Select(kMatrixStack_Projection);
    MatrixStack__Load(View__ApplyProjection(self));
    RenderState__Unlock(kRenderState_Fog);
    RenderState__Change(kRenderState_Fog, self->fogOn);
    if (self->fogOn) {
        RenderState__Change(kRenderState_FogStart, RenderState__FloatToBits(self->fogStart));
        RenderState__Change(kRenderState_FogEnd, RenderState__FloatToBits(self->fogEnd));
        RenderState__Change(kRenderState_FogColor, Gfx__PackColor(&self->fogColor));
        RenderState__Change(kRenderState_FogMode, self->fogMode);
        RenderState__Change(kRenderState_FogDensity, RenderState__FloatToBits(self->fogDensity));
    } else {
        RenderState__Lock(kRenderState_Fog);
    }
    if (self->useViewport) Gfx__SetViewportShares(&self->viewport.x);
    self->applying = 0;
}

// Copies the finished picture of the view to the display and clears for the next one.
int View__CopyToDisplay(View* self)
{
    CopyToDisplay(self->clearFlags, &self->clearColor, &self->viewport);
}

void View__UpdateFrustum(View* self)
{
    self->frustumDirty = 0;
    Frustum__Setup(&self->frustum, self->nearClip, self->farClip, self->fogOn, self->fogStart, self->fogEnd, self->fov, self->aspect);
}

// Turns the fog of the culling tests off, or back to what the view was applied with.
void View__ApplyFogEnable(View* self, int on)
{
    if (on) {
        self->frustum.fogCulls = self->savedFogCulls;
        self->frustum.fogOn = self->savedFrustumFogOn;
    } else {
        self->frustum.fogCulls = on;
        self->frustum.fogOn = on;
    }
}

// Chooses whether the colours are cleared when the picture is copied to the display. The depth is always cleared.
void View__SetClearColorEnable(View* self, int clear)
{
    if (clear) self->clearFlags = 3;
    else self->clearFlags = 2;
}

// Sets the viewport in shares of the screen, and the aspect ratio that goes with it.
void View__SetViewportRect(View* self, float x, float y, float width, float height)
{
    self->viewport.z = width;
    self->viewport.x = x;
    self->viewport.y = y;
    self->viewport.w = height;
    self->width = (int)((float)gScreenWidth.width * width);
    self->height = (int)((float)gScreenWidth.height * height);
    float ratio = View__GetDisplayAspect(self);
    self->projectionDirty = 1;
    self->useViewport = 1;
    self->frustumDirty = 1;
    self->aspect = ratio * (width / height);
}

// Sets a size in pixels for a view that does not draw to the screen.
void View__SetPixelSize(View* self, int width, int height)
{
    self->width = width;
    self->height = height;
    self->useViewport = 0;
}

// The projection matrix, computed again if the view has changed.
Mtx44* View__ApplyProjection(View* self)
{
    if (self->projectionDirty) {
        MatrixStack__Select(kMatrixStack_Projection);
        MatrixStack__Push();
        MatrixStack__LoadIdentity();
        MatrixStack__Perspective(self->fov, self->aspect, self->nearClip, self->farClip);
        self->projection = *(Mtx44*)MatrixStack__GetTop(kMatrixStack_Projection);
        MatrixStack__Pop();
        self->projectionDirty = 0;
    }
    return &self->projection;
}

}
