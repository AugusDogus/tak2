// Settings of the renderer and the callbacks at the stages of a frame.
#include "game/functions.h"
#include "game/gfx.h"

// Sets the defaults and removes all fades and hooks.
extern "C" void RenderSettings__SetDefaults()
{
    lbl_803D6BE0 = lbl_803A8D54.settings;
    lbl_803D6BE0.fadeCount = 1;
    memset(lbl_803D6BE0.fades, 0, sizeof(lbl_803D6BE0.fades));
    memset(lbl_803D6B98, 0, sizeof(lbl_803D6B98));
}

// The same, but the colour that the screen was faded to stays.
extern "C" void RenderSettings__Reset()
{
    Color color = lbl_803D6BE0.fades[0].to;
    RenderSettings__SetDefaults();
    lbl_803D6BE0.fades[0].to = color;
    fn_802B4108();
}

// Shutdown; the function it calls is empty.
extern "C" void fn_80299100() { fn_802B4108(); }

// Whether the screen is cleared once per frame, also without a scene.
extern "C" void RenderSettings__SetClearScreen(int clear) { lbl_803D6BE0.clearScreen = clear; }

extern "C" void RenderSettings__SetDatabase(void* database) { lbl_803D6BE0.database = database; }

// Sets and removes the function that is called at a FrameHookStage.
extern "C" void FrameHook__Set(int stage, void (*func)(void*), void* arg)
{
    lbl_803D6B98[stage].enabled = 1;
    lbl_803D6B98[stage].func = func;
    lbl_803D6B98[stage].arg = arg;
}

extern "C" void FrameHook__Clear(int stage)
{
    lbl_803D6B98[stage].enabled = 0;
    lbl_803D6B98[stage].func = 0;
    lbl_803D6B98[stage].arg = 0;
}
