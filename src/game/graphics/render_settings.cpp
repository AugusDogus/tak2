// Settings of the renderer and the callbacks at the stages of a frame.
#include "game/functions.h"
#include "game/gfx.h"

RenderDefaults gRenderDefaults = {
    {
        0, 1, 1, 1, 0,
        { 0, 0, 0 },
        1, 1,
        1, 0,                       // lods, forcedLod
        { 0, 0 },
        1,
        0, 0,                       // useAlphaRef, alphaRef
        { 0 },
        0,
        { 0 },
        0,
        { 0 },
        0, 2                        // projectingTexture, frameRetraces
    },
    {
        { 0, 0.5f, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 0, 0.0f, 0.0f },
        { kFadeFromTop, 2.0f, { 0, 255, 0, 0 }, { 255, 255, 255, 0 }, 1, 0.0f, 0.0f },
        { kScreenFade_Opaque, 0.1f, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, 0, 0.0f, 0.0f }
    }
};

// Sets the defaults and removes all fades and hooks.
extern "C" void RenderSettings__SetDefaults()
{
    gRenderSettings = gRenderDefaults.settings;
    gRenderSettings.fadeCount = 1;
    memset(gRenderSettings.fades, 0, sizeof(gRenderSettings.fades));
    memset(gFrameHooks, 0, sizeof(gFrameHooks));
}

// The same, but the colour that the screen was faded to stays.
extern "C" void RenderSettings__Reset()
{
    Color color = gRenderSettings.fades[0].to;
    RenderSettings__SetDefaults();
    gRenderSettings.fades[0].to = color;
    RenderSettings__OnReset();
}

// Shutdown; the function it calls is empty.
extern "C" void RenderSettings__Shutdown() { RenderSettings__OnReset(); }

// Whether the screen is cleared once per frame, also without a scene.
extern "C" void RenderSettings__SetClearScreen(int clear) { gRenderSettings.clearScreen = clear; }

extern "C" void RenderSettings__SetDatabase(void* database) { gRenderSettings.database = database; }

// Sets and removes the function that is called at a FrameHookStage.
extern "C" void FrameHook__Set(int stage, void (*func)(void*), void* arg)
{
    gFrameHooks[stage].enabled = 1;
    gFrameHooks[stage].func = func;
    gFrameHooks[stage].arg = arg;
}

extern "C" void FrameHook__Clear(int stage)
{
    gFrameHooks[stage].enabled = 0;
    gFrameHooks[stage].func = 0;
    gFrameHooks[stage].arg = 0;
}
