// Drawing of one frame, and the render states of the passes that project a texture on the scene.
#define OWNS_80299188
#include "game/functions.h"
#include "game/camera.h"
#include "game/engine.h"
#include "game/gfx.h"

// Function that the game wants called at a stage of the frame (set by FrameHook__Set, removed by FrameHook__Clear).
struct FrameHook {
    S32 enabled;
    GFN(void, func, (void*));
    GP(void) arg;
};
enum FrameHookStage {
    kFrameHook_Begin = 0,
    // 1 and 2 are called by Scene__Render for every scene, before and after its instances
    kFrameHook_AfterScenes = 3,
    kFrameHook_AfterSprites = 4,
    kFrameHook_End = 5,
    kFrameHook_Count = 6
};

extern "C" {
extern FrameHook lbl_803D6B98[kFrameHook_Count];
extern S32 lbl_803D6C30[];              // debug: tint what the texture is projected on
extern S32 lbl_803D6C3C[];              // a texture is being projected
extern S32 lbl_803D6C44[];              // clear the screen once per frame, also without a scene
extern void (*gLoadIdleCallback[])();

void Fade__UpdateAll();
void SceneMgr__RenderAll();
void RenderStats__BeginFrame();
void RenderStats__EndFrame();
}

extern "C" {

// Draws a frame: shadows, scenes, screen blur, screen distortion and sprites, with the hooks between them.
void Render__DrawFrame() {
    if (!Gfx__BeginFrame()) return;
    RenderStats__BeginFrame();
    EffectHandle__SwapBuffers();
    FrameHook* hooks = lbl_803D6B98;
    if (hooks[kFrameHook_Begin].enabled) hooks[kFrameHook_Begin].func(hooks[kFrameHook_Begin].arg);
    Fade__UpdateAll();
    Profiler__Start(PROFILE_CREATE_SHADOWS);
    ShadowMgr__RenderTextures();
    Profiler__Stop(PROFILE_CREATE_SHADOWS);
    if (lbl_803D6C44[0]) Gfx__Clear(gScreenWidth.flags, (char*)&gScreenWidth.unk_34, 0);
    SceneMgr__RenderAll();
    if (hooks[kFrameHook_AfterScenes].enabled) hooks[kFrameHook_AfterScenes].func(hooks[kFrameHook_AfterScenes].arg);
    Gfx__DrawBlur();
    ScreenRipples__Update();
    ScreenRipples__Draw();
    Profiler__Start(PROFILE_SPRITE_RENDER);
    EffectHandle__DrawAll();
    Profiler__Stop(PROFILE_SPRITE_RENDER);
    if (hooks[kFrameHook_AfterSprites].enabled) hooks[kFrameHook_AfterSprites].func(hooks[kFrameHook_AfterSprites].arg);
    if (hooks[kFrameHook_End].enabled) hooks[kFrameHook_End].func(hooks[kFrameHook_End].arg);
    RenderStats__EndFrame();
    gfxFifoHangCheck(0);
}

// Sets how far the paused game clock goes in a single step, in 1/60 s.
void Clock__SetSingleStepLength(int length) { lbl_803D6C40[0] = length; }

// Starts projecting a texture: everything is drawn with the plain colour material and a texture matrix.
// With fromClipSpace the matrix begins with the step from -1..1 to 0..1.
void ProjectedTexture__Begin(int fromClipSpace) {
    lbl_803D6C3C[0] = 1;
    TextureStageState__SelectStage(0);
    MatrixStack__Select(kMatrixStack_Texture);
    MatrixStack__LoadIdentity();
    if (fromClipSpace) {
        MatrixStack__Translate(0.5f, 0.5f, 0.0f);
        MatrixStack__Scale(0.5f, 0.5f, 1.0f);
    }
    CGfxContext* gfx = gGfxContext;
    TevMaterial* material = gfx->colorMaterial;
    if (!gfx->tevLocked && gfx->current != material) {
        GXCallDisplayList(material, material->listSize);
        gfx->current = material;
    }
    gGfxContext->tevLocked = 1;
    Color white;
    white.r = -1;
    white.g = -1;
    white.b = -1;
    white.a = -1;
    Gfx__SetMaterialChannel(gGfxContext, 0, &white);
    gGfxContext->channelLocked = 1;
}

// Ends what ProjectedTexture__Begin started.
void ProjectedTexture__End() {
    lbl_803D6C3C[0] = 0;
    TextureStageState__SelectStage(0);
    MatrixStack__Select(kMatrixStack_Texture);
    MatrixStack__LoadIdentity();
    CGfxContext* gfx = gGfxContext;
    gfx->tevLocked = 0;
    gfx->channelLocked = 0;
}

int ProjectedTexture__IsActive() { return lbl_803D6C3C[0]; }

// Sets and locks the render states for drawing instances again with a projected texture.
void ProjectedTexture__BeginPass(int blendMode) {
    RenderState__Change(kRenderState_BlendMode, blendMode);
    RenderState__Change(25, RenderState__FloatToBits(1.0f));
    RenderState__Change(kRenderState_Lighting, 0);
    RenderState__MarkDirty(kRenderState_Color);
    RenderState__Change(kRenderState_Color, -1);
    if (lbl_803D6C30[0]) RenderState__Change(kRenderState_Color, 0xFF8080FF);
    RenderState__Change(kRenderState_DepthTest, 1);
    RenderState__Change(kRenderState_DepthWrite, 0);
    RenderState__Lock(kRenderState_BlendMode);
    RenderState__Lock(25);
    RenderState__Lock(kRenderState_Lighting);
    RenderState__Lock(kRenderState_Color);
    RenderState__Lock(kRenderState_DepthTest);
    RenderState__Lock(kRenderState_DepthWrite);
    RenderState__Lock(kRenderState_DepthFunc);
    TextureStageState__ResetAll();
    VertexStream__Enable(kVertexStream_Position);
    VertexStream__Disable(kVertexStream_Normal);
    VertexStream__Disable(kVertexStream_Color);
    VertexStream__SelectTexCoord(1);
    VertexStream__Disable(kVertexStream_TexCoord);
    VertexStream__SelectTexCoord(0);
    VertexStream__Enable(kVertexStream_TexCoord);
}

// Unlocks the states of ProjectedTexture__BeginPass and goes back to the defaults.
void ProjectedTexture__EndPass() {
    RenderState__Unlock(kRenderState_BlendMode);
    RenderState__Unlock(25);
    RenderState__Unlock(kRenderState_Lighting);
    RenderState__Unlock(kRenderState_Color);
    RenderState__Unlock(kRenderState_DepthTest);
    RenderState__Unlock(kRenderState_DepthWrite);
    RenderState__Unlock(kRenderState_DepthFunc);
    RenderState__SetDefaults();
}

// Called again and again while files load.
void LoadIdleCallback() {
    if (gLoadIdleCallback[0]) gLoadIdleCallback[0]();
}

}
