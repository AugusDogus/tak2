// Drawing of one frame, and the render states of the passes that project a texture on the scene.
#include "game/functions.h"
#include "game/camera.h"
#include "game/engine.h"
#include "game/gfx.h"

extern "C" {
// Draws a frame: shadows, scenes, screen blur, screen distortion and sprites, with the hooks between them.
void Render__DrawFrame() {
    if (!Gfx__BeginFrame()) return;
    RenderStats__BeginFrame();
    EffectHandle__SwapBuffers();
    FrameHook* hooks = gFrameHooks;
    if (hooks[kFrameHook_Begin].enabled) hooks[kFrameHook_Begin].func(hooks[kFrameHook_Begin].arg);
    Fade__UpdateAll();
    Profiler__Start(PROFILE_CREATE_SHADOWS);
    ShadowMgr__RenderTextures();
    Profiler__Stop(PROFILE_CREATE_SHADOWS);
    if (gRenderSettings.clearScreen) Gfx__Clear(gDisplay.clearFlags, &gDisplay.clearColor, 0);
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
    Gfx__EndFrame(0);
}

// Sets the least number of retraces per frame: 1 for 60 frames per second, 2 for 30. A single step of the paused clock is as long.
void RenderSettings__SetFrameRetraces(int count) { gRenderSettings.frameRetraces = count; }

// Starts projecting a texture: everything is drawn with this texture alone, placed by a texture matrix.
// With fromClipSpace the matrix begins with the step from -1..1 to 0..1.
void ProjectedTexture__Begin(int fromClipSpace) {
    gRenderSettings.projectingTexture = 1;
    TextureStageState__SelectStage(0);
    MatrixStack__Select(kMatrixStack_Texture);
    MatrixStack__LoadIdentity();
    if (fromClipSpace) {
        MatrixStack__Translate(0.5f, 0.5f, 0.0f);
        MatrixStack__Scale(0.5f, 0.5f, 1.0f);
    }
    CGfxContext* gfx = gGfxContext;
    TevMaterial* material = gfx->textureMaterial;
    if (!gfx->tevLocked && gfx->current != material) {
        GXCallDisplayList(material, material->listSize);
        gfx->current = material;
    }
    gGfxContext->tevLocked = 1;
    Color white;
    white.r = 255;
    white.g = 255;
    white.b = 255;
    white.a = 255;
    Gfx__SetMaterialChannel(gGfxContext, 0, &white);
    gGfxContext->channelLocked = 1;
}

// Ends what ProjectedTexture__Begin started.
void ProjectedTexture__End() {
    gRenderSettings.projectingTexture = 0;
    TextureStageState__SelectStage(0);
    MatrixStack__Select(kMatrixStack_Texture);
    MatrixStack__LoadIdentity();
    CGfxContext* gfx = gGfxContext;
    gfx->tevLocked = 0;
    gfx->channelLocked = 0;
}

int ProjectedTexture__IsActive() { return gRenderSettings.projectingTexture; }

// Sets and locks the render states for drawing instances again with a projected texture.
void ProjectedTexture__BeginPass(int blendMode) {
    RenderState__Change(kRenderState_BlendMode, blendMode);
    RenderState__Change(kRenderState_Unk25, RenderState__FloatToBits(1.0f));
    RenderState__Change(kRenderState_Lighting, 0);
    RenderState__MarkDirty(kRenderState_Color);
    RenderState__Change(kRenderState_Color, -1);
    if (gRenderSettings.debugShadows) RenderState__Change(kRenderState_Color, 0xFF8080FF);
    RenderState__Change(kRenderState_DepthTest, 1);
    RenderState__Change(kRenderState_DepthWrite, 0);
    RenderState__Lock(kRenderState_BlendMode);
    RenderState__Lock(kRenderState_Unk25);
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
    RenderState__Unlock(kRenderState_Unk25);
    RenderState__Unlock(kRenderState_Lighting);
    RenderState__Unlock(kRenderState_Color);
    RenderState__Unlock(kRenderState_DepthTest);
    RenderState__Unlock(kRenderState_DepthWrite);
    RenderState__Unlock(kRenderState_DepthFunc);
    RenderState__SetDefaults();
}

// Called again and again while files load or are saved. Nothing sets a function, so it does nothing.
void LoadIdleCallback() {
    if (gRenderSettings.loadIdle) gRenderSettings.loadIdle();
}

}
