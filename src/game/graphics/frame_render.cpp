// Drawing of one frame, and the render states of the passes that project a texture on the scene.
#define OWNS_80299188
#include "game/functions.h"
#include "game/camera.h"
#include "game/engine.h"
#include "game/gfx.h"

// Function that the game wants called at a stage of the frame (set by fn_80299138, removed by fn_80299160).
struct FrameHook {
    S32 enabled;
    GFN(void, func, (void*));
    GP(void) arg;
};
enum FrameHookStage {
    kFrameHook_Begin = 0,
    // 1 and 2 are called by fn_8029C0F8 for every scene, before and after its instances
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

void fn_80299ED0();
void SceneMgr__RenderAll();
void fn_8029BAB8();
void fn_8029BAC8();
}

extern "C" {

// Draws a frame: shadows, scenes, screen blur, screen distortion and sprites, with the hooks between them.
void fn_80299188() {
    if (!fn_802B3250()) return;
    fn_8029BAB8();
    fn_8029EBC0();
    FrameHook* hooks = lbl_803D6B98;
    if (hooks[kFrameHook_Begin].enabled) hooks[kFrameHook_Begin].func(hooks[kFrameHook_Begin].arg);
    fn_80299ED0();
    Profiler_Start(PROFILE_CREATE_SHADOWS);
    fn_8029DC84();
    Profiler_Stop(PROFILE_CREATE_SHADOWS);
    if (lbl_803D6C44[0]) fn_802B39F8(gScreenWidth.flags, (char*)&gScreenWidth.unk_34, 0);
    SceneMgr__RenderAll();
    if (hooks[kFrameHook_AfterScenes].enabled) hooks[kFrameHook_AfterScenes].func(hooks[kFrameHook_AfterScenes].arg);
    fn_802B3734();
    fn_802F9D98();
    fn_802F9CF4();
    Profiler_Start(PROFILE_SPRITE_RENDER);
    fn_8029EBE8();
    Profiler_Stop(PROFILE_SPRITE_RENDER);
    if (hooks[kFrameHook_AfterSprites].enabled) hooks[kFrameHook_AfterSprites].func(hooks[kFrameHook_AfterSprites].arg);
    if (hooks[kFrameHook_End].enabled) hooks[kFrameHook_End].func(hooks[kFrameHook_End].arg);
    fn_8029BAC8();
    gfxFifoHangCheck(0);
}

// Sets how far the paused game clock goes in a single step, in 1/60 s.
void fn_802992A8(int length) { lbl_803D6C40[0] = length; }

// Starts projecting a texture: everything is drawn with the plain colour material and a texture matrix.
// With fromClipSpace the matrix begins with the step from -1..1 to 0..1.
void fn_802992B4(int fromClipSpace) {
    lbl_803D6C3C[0] = 1;
    fn_802B23A0(0);
    fn_802BA2C4(kMatrixStack_Texture);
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

// Ends what fn_802992B4 started.
void fn_8029939C() {
    lbl_803D6C3C[0] = 0;
    fn_802B23A0(0);
    fn_802BA2C4(kMatrixStack_Texture);
    MatrixStack__LoadIdentity();
    CGfxContext* gfx = gGfxContext;
    gfx->tevLocked = 0;
    gfx->channelLocked = 0;
}

int fn_802993EC() { return lbl_803D6C3C[0]; }

// Sets and locks the render states for drawing instances again with a projected texture.
void ProjectedTexture__BeginPass(int blendMode) {
    RenderState__Change(kRenderState_BlendMode, blendMode);
    RenderState__Change(25, fn_802B1F64(1.0f));
    RenderState__Change(kRenderState_Lighting, 0);
    fn_802B1C0C(kRenderState_Color);
    RenderState__Change(kRenderState_Color, -1);
    if (lbl_803D6C30[0]) RenderState__Change(kRenderState_Color, 0xFF8080FF);
    RenderState__Change(kRenderState_DepthTest, 1);
    RenderState__Change(kRenderState_DepthWrite, 0);
    fn_802B1D28(kRenderState_BlendMode);
    fn_802B1D28(25);
    fn_802B1D28(kRenderState_Lighting);
    fn_802B1D28(kRenderState_Color);
    fn_802B1D28(kRenderState_DepthTest);
    fn_802B1D28(kRenderState_DepthWrite);
    fn_802B1D28(kRenderState_DepthFunc);
    TextureStageState__ResetAll();
    VertexStream__Enable(kVertexStream_Position);
    VertexStream__Disable(kVertexStream_Normal);
    VertexStream__Disable(kVertexStream_Color);
    fn_802B8E64(1);
    VertexStream__Disable(kVertexStream_TexCoord);
    fn_802B8E64(0);
    VertexStream__Enable(kVertexStream_TexCoord);
}

// Unlocks the states of ProjectedTexture__BeginPass and goes back to the defaults.
void fn_80299504() {
    fn_802B1D44(kRenderState_BlendMode);
    fn_802B1D44(25);
    fn_802B1D44(kRenderState_Lighting);
    fn_802B1D44(kRenderState_Color);
    fn_802B1D44(kRenderState_DepthTest);
    fn_802B1D44(kRenderState_DepthWrite);
    fn_802B1D44(kRenderState_DepthFunc);
    RenderState__SetDefaults();
}

// Called again and again while files load.
void LoadIdleCallback() {
    if (gLoadIdleCallback[0]) gLoadIdleCallback[0]();
}

}
