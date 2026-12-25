// Views (projection, viewport, fog, clearing), the drawing of a model's batches, and the lines, spheres and capsules for debugging.
#include "game/functions.h"
#include "math/geom.h"
#include "game/camera.h"
#include "game/gfx.h"
#include "game/gx.h"
#include "game/light.h"
#include "game/model.h"
#include "game/scene.h"
#include "game/texture.h"
#include "game/inline/placement_new.h"

Color gModelMaterialColor = { 255, 255, 255, 255 };        // material colour of the models
U32 gDebugLineCount = 0;                       // lines queued
TevMaterial* gDebugLineMaterial = 0;                       // setup of the debug lines, made when they are drawn first
Color gDebugLineMaterialColor = { 255, 255, 255, 255 };    // material colour of the debug lines
Mtx44 gModelToView;                                        // model to view, of the model that is drawn
// Unit circle in the xy plane, in steps of 30 degrees.
Vec3f gUnitCirclePoints[12] = {
    Vec3f(1.0f, 0.0f, 0.0f), Vec3f(0.866f, 0.5f, 0.0f), Vec3f(0.5f, 0.866f, 0.0f),
    Vec3f(0.0f, 1.0f, 0.0f), Vec3f(-0.5f, 0.866f, 0.0f), Vec3f(-0.866f, 0.5f, 0.0f),
    Vec3f(-1.0f, 0.0f, 0.0f), Vec3f(-0.866f, -0.5f, 0.0f), Vec3f(-0.5f, -0.866f, 0.0f),
    Vec3f(-0.0f, -1.0f, 0.0f), Vec3f(0.5f, -0.866f, 0.0f), Vec3f(0.866f, -0.5f, 0.0f)
};
DebugLine gDebugLines[32];

struct GXMtx { F32 m[3][4]; };
struct GXNormalMtx { F32 m[3][3]; };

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

// Lighting is on, or may be switched on: its render state is not locked at 0.
static inline int LightingEnabled()
{
    if (!RenderState__Get(kRenderState_Lighting) && RenderState__IsLocked(kRenderState_Lighting)) return 0;
    return gRenderSettings.lighting;
}

static inline void CountTriangles(const ModelBatch* batch)
{
    if (gSceneMgr.current) {
        gSceneMgr.current->stats.triangles += batch->triangleCount;
        if (gDrawnInstance->state & 4) gSceneMgr.current->stats.clippedTriangles += batch->triangleCount;
        else gSceneMgr.current->stats.unclippedTriangles += batch->triangleCount;
    }
    if (gSceneMgr.current) gSceneMgr.current->stats.polygons += batch->triangleCount;
}

extern "C" {
// Sets the default view of the display: the whole screen.
void View__Init(View* self)
{
    memset(self, 0, sizeof(View));
    DisplayInfo* display = &gDisplay;
    self->SetNearClip(display->nearZ);
    self->SetFarClip(display->farZ);
    self->SetFov(display->fov);
    self->SetFogStart(display->fogStart);
    self->SetFogEnd(display->fogEnd);
    self->SetFogOn(display->fog);
    self->fogColor = display->fogColor;
    self->fogMode = display->fogMode;
    self->fogDensity = display->fogDensity;
    self->clearColor = display->clearColor;
    View__SetClearColorEnable(self, display->clearFlags & kClear_Color);
    View__SetViewportRect(self, 0.0f, 0.0f, 1.0f, 1.0f);
}

// Width of the display divided by its height.
float View__GetDisplayAspect(View* self)
{
    return 4.0f / 3.0f;
}

// Width of a pixel divided by its height. Lost in the link, because nothing calls it: the constant is retail's, the code is a guess.
float View__Dropped1(View* self)
{
    return 1.0f;
}

// Called when the render settings are reset and at the shutdown; does nothing.
void RenderSettings__OnReset() {}

// Draws the batches of a model. A skinned model gets a position, normal and environment matrix for each bone of the
// skeleton. While shadows are rendered, only the batches that cast one are drawn.
void Model__DrawBatches(Model* model, Mtx44* mtx, void* colors, Skeleton* skeleton)
{
    int flags = model->flags;
    int shadow = gShadowMgr.active;
    int channel = 0;
    gModelToView = *mtx * gViewMatrix;
    if (shadow) {
        if (flags & kModelSkinned) return;
        if (flags & kModelShadow) Model__DrawShadowBatches(model, &gModelToView);
        return;
    }
    Profiler__Start(PROFILE_RENDER_IMMEDIATE);
    if ((flags & kModelLit) && !(gDrawnInstance->flags & kInstanceUnlit)) {
        if (LightingEnabled()) channel |= kChannel_Lit;
    }
    if (flags & kModelColors) {
        if (!colors && model->colorSetCount == 1) colors = model->colorSets[0];
        channel |= kChannel_VertexColors;
    }
    Gfx__SetMaterialChannel(gGfxContext, channel, &gModelMaterialColor);
    if (flags & kModelSkinned) {
        Bone* bone = skeleton->bones;
        GXMtx* positions = (GXMtx*)gFrameMemory->Alloc(skeleton->boneCount * sizeof(GXMtx));
        GXNormalMtx* normals = (GXNormalMtx*)gFrameMemory->Alloc(skeleton->boneCount * sizeof(GXNormalMtx));
        GXMtx* environment;
        if (flags & kModelEnvironmentMap) environment = (GXMtx*)gFrameMemory->Alloc(skeleton->boneCount * sizeof(GXMtx));
        for (U16 i = 0; i < skeleton->boneCount; i++) {
            PORT_TEMP0(Mtx44, world);
            PORT_TEMP0(GXMtx, inverse);
            world.Mul(bone->world, gModelToView);
            Matrix__ToGXMtxThunk(&world, positions[i].m);
            PSMTXInvXpose(&positions[i], &inverse);
            for (int r = 0; r < 3; r++)
                for (int c = 0; c < 3; c++) normals[i].m[r][c] = inverse.m[r][c];
            if (flags & kModelEnvironmentMap) {
                Mat33 rot(world);
                PORT_TEMP0(Mtx44, env);
                env = rot * gEnvironmentMatrix;
                Matrix__ToGXMtxThunk(&env, environment[i].m);
            }
            bone++;
        }
        DCFlushRangeNoSync(positions, skeleton->boneCount * sizeof(GXMtx));
        DCFlushRange(normals, skeleton->boneCount * sizeof(GXNormalMtx));
        GXSetArray(GX_POS_MTX_ARRAY, positions, sizeof(GXMtx));
        GXSetArray(GX_NRM_MTX_ARRAY, normals, sizeof(GXNormalMtx));
        if (flags & kModelEnvironmentMap) {
            DCFlushRange(environment, skeleton->boneCount * sizeof(GXMtx));
            GXSetArray(GX_TEX_MTX_ARRAY, environment, sizeof(GXMtx));
        }
    } else {
        MatrixStack__Select(kMatrixStack_Model);
        MatrixStack__Load(&gModelToView);
        if (flags & kModelEnvironmentMap) {
            Mat33 rot(gModelToView);
            PORT_TEMP0(Mtx44, env);
            env = rot * gEnvironmentMatrix;
            GXMtx* environment = (GXMtx*)gFrameMemory->Alloc(0x40);
            Matrix__ToGXMtxThunk(&env, environment->m);
            DCFlushRange(environment, sizeof(GXMtx));
            GXSetArray(GX_TEX_MTX_ARRAY, environment, sizeof(GXMtx));
        }
    }
    GXSetArray(GX_VA_POS, model->positions, sizeof(Vec3f));
    GXSetArray(GX_VA_NRM, model->normals, 3);
    GXSetArray(GX_VA_TEX0, model->texCoords, sizeof(Vec2f));
    GXSetArray(GX_VA_TEX0 + 1, model->texCoords, sizeof(Vec2f));
    GXSetArray(GX_VA_TEX0 + 2, model->texCoords, sizeof(Vec2f));
    GXSetArray(GX_VA_TEX0 + 3, model->texCoords, sizeof(Vec2f));
    GXSetArray(GX_VA_TEX0 + 4, model->texCoords, sizeof(Vec2f));
    GXSetArray(GX_VA_TEX0 + 5, model->texCoords, sizeof(Vec2f));
    GXSetArray(GX_VA_TEX0 + 6, model->texCoords, sizeof(Vec2f));
    GXSetArray(GX_VA_TEX0 + 7, model->texCoords, sizeof(Vec2f));
    GXSetArray(GX_VA_CLR0, colors, flags & kModelColors32 ? 4 : 2);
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
        RenderState__Change(kRenderState_AlphaRef, stage->flags & kMaterialStage_AlphaTest ? 0x60 : 0);
        int unit = 0;
        for (int i = 0; i < count; i++, stage++) {
            TexBind__SetWrap(stage->texture, stage->wrapS, stage->wrapT, 0);
            TexBind__SetFilter(stage->texture, stage->filter, 0);
            unit = TexBind__Bind(stage->texture, unit, i);
        }
        gGfxContext->Load(batch->tev);
        GXCallDisplayList(batch->displayList, batch->size);
        CountTriangles(batch);
    }
    if (gSceneMgr.current) gSceneMgr.current->stats.vertices += model->vertexCount;
    if (skeleton && gSceneMgr.current) gSceneMgr.current->stats.bonesRendered += skeleton->boneCount;
    Profiler__Stop(PROFILE_RENDER_IMMEDIATE);
}

// Draws the batches of a model that cast a shadow. `mtx` is the matrix from the model to the view.
void Model__DrawShadowBatches(Model* model, Mtx44* mtx)
{
    MatrixStack__Select(kMatrixStack_Model);
    MatrixStack__Load(mtx);
    GXSetArray(GX_VA_POS, model->positions, sizeof(Vec3f));
    GXSetArray(GX_VA_TEX0, model->texCoords, sizeof(Vec2f));
    GXFlush();
    for (ModelBatch* batch = model->batches; batch; batch = batch->next) {
        if (batch->flags & kBatchShadow) {
            RenderState__Change(kRenderState_CullMode, batch->flags & kBatchTwoSided ? 2 : 1);
            GXCallDisplayList(batch->displayList, batch->size);
            CountTriangles(batch);
        }
    }
    if (gSceneMgr.current) gSceneMgr.current->stats.vertices += model->vertexCount;
}

}

// The write-gather pipe as a symbol, not as a constant pointer: the address is loaded in another way.
extern "C" volatile GxPipe GXWGFifo[];
__asm__(".set GXWGFifo,0xCC008000");
static inline void SendPosition(F32 x, F32 y, F32 z) { GXWGFifo[0].f32 = x; GXWGFifo[0].f32 = y; GXWGFifo[0].f32 = z; }
static inline void SendColor(U8 r, U8 g, U8 b, U8 a) { GXWGFifo[0].u8 = r; GXWGFifo[0].u8 = g; GXWGFifo[0].u8 = b; GXWGFifo[0].u8 = a; }

extern "C" {
// Draws the queued debug lines and empties the queue.
void DebugDraw__Flush()
{
    if (gDebugLineCount) {
        if (!gDebugLineMaterial) {
            Material material;
            material.count = 0;
            gDebugLineMaterial = TevMaterialCache__Get(gGfxContext, &material, 0, 0);
        }
        RenderState__Change(kRenderState_CullMode, 2);
        RenderState__Change(kRenderState_KonstAlpha0, RenderState__FloatToBits(1.0f));
        gGfxContext->Load(gDebugLineMaterial);
        Gfx__SetMaterialChannel(gGfxContext, kChannel_VertexColors, &gDebugLineMaterialColor);
        GXSetLineWidth(12, 0);
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
        GXBegin(GX_LINES, GX_VTXFMT0, gDebugLineCount * 2);
        for (U32 i = 0; i < gDebugLineCount; i++) {
            DebugLine* l = &gDebugLines[i];
            SendPosition(l->from.x, l->from.y, l->from.z);
            SendColor(l->color.r, l->color.g, l->color.b, l->color.a);
            SendPosition(l->to.x, l->to.y, l->to.z);
            SendColor(l->color.r, l->color.g, l->color.b, l->color.a);
        }
        RenderState__SetDefaults();
        gDebugLineCount = 0;
    }
}

// Lines beyond the 32nd of a frame are dropped.
void DebugDraw__QueueLine(const Vec3f* from, const Vec3f* to, const Color* color)
{
    if (gDebugLineCount > 31) return;
    DebugLine* l = &gDebugLines[gDebugLineCount++];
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
            ring.Ref().SetRotY(kPI * (float)i / 6.0f);
            break;
        case 6:
            ring.Ref().SetRotX(kHalfPI);
            break;
        }
        ring.PostScale(radius);
        ring.m[3][0] = center->x;
        ring.m[3][1] = center->y;
        ring.m[3][2] = center->z;
        Matrix__TransformPoints(&ring, gUnitCirclePoints, points, 12);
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
        ring.SetRotY(kPI * (float)i / 6.0f);
        ring.PostScale(radius);
        ring = ring * frame;
        Matrix__TransformPoints(&ring, gUnitCirclePoints, points, 12);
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
    ring.SetRotX(kHalfPI);
    ring.PostScale(radius);
    ring = ring * frame;
    Matrix__TransformPoints(&ring, gUnitCirclePoints, points, 12);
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

// Draws a mark on the screen, and another one with a text. Lost in the link, because nothing calls them: the constants are retail's,
// the code is a guess.
void DebugDraw__Dropped1(const Vec3f* pos, const Color* color)
{
    Vec3f to = *pos;
    to.x += 0.75f;
    to.y += 0.2f;
    to.z += 1.0f;
    DebugDraw__QueueLine(pos, &to, color);
}

void DebugDraw__Dropped2(const char* text, const Color* color)
{
    if (strcmp(text, "1000")) return;
    Vec3f from(2.0f, -2.0f, 1.0f);
    Vec3f to(-0.5f, 0.0f, 1.0f);
    DebugDraw__QueueLine(&from, &to, color);
}

// Constructs a view with values of its own instead of those of the display.
View* View__InitOffscreen(View* self)
{
    new (&self->frustum) Frustum;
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
void View__Apply(View* self)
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
    if (self->useViewport) Gfx__SetViewportShares(&self->viewport);
    self->applying = 0;
}

// Copies the finished picture of the view to the display and clears for the next one.
void View__CopyToDisplay(View* self)
{
    Gfx__Clear(self->clearFlags, &self->clearColor, &self->viewport.x);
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
    if (clear) self->clearFlags = kClear_Color | kClear_Depth;
    else self->clearFlags = kClear_Depth;
}

// Sets the viewport in shares of the screen, and the aspect ratio that goes with it.
void View__SetViewportRect(View* self, float x, float y, float width, float height)
{
    self->viewport.z = width;
    self->viewport.x = x;
    self->viewport.y = y;
    self->viewport.w = height;
    self->width = (int)((float)gDisplay.width * width);
    self->height = (int)((float)gDisplay.height * height);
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
        self->projection = *MatrixStack__GetTop(kMatrixStack_Projection);
        MatrixStack__Pop();
        self->projectionDirty = 0;
    }
    return &self->projection;
}

}
