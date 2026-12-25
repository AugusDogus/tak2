// Settings of the renderer and the callbacks at the stages of a frame.
#define OWNS_80294C84
#include "game/functions.h"
#include "game/gfx.h"

// The settings, 0x803D6BE0.
struct RenderSettings {
    void* database;             // level database
    char unk_04[0x60];
    S32 clearScreen;            // 0x64, clear the screen before the scenes are drawn
    char unk_68[8];
    S32 fadeCount;              // 0x70
    ScreenFade fades[5];        // 0x74, the first one covers the whole screen
};
SIZE_CHECK(RenderSettings, 0x13C);
OFFSET_CHECK(RenderSettings, clearScreen, 0x64);
OFFSET_CHECK(RenderSettings, fades, 0x74);

// Function that the game wants called at a stage of the frame.
struct FrameHook {
    S32 enabled;
    S32 func;                   // void (*)(void*)
    GP(char) arg;
};
enum FrameHookStage {
    kFrameHook_Begin = 0,
    kFrameHook_BeforeScene = 1, // for every scene, before its instances
    kFrameHook_AfterScene = 2,  // for every scene, after its instances and before its particles
    kFrameHook_AfterScenes = 3,
    kFrameHook_AfterSprites = 4,
    kFrameHook_End = 5,
    kFrameHook_Count = 6
};

extern "C" {
extern RenderSettings lbl_803D6BE0;
extern const RenderSettings lbl_803A8D54;       // defaults
extern FrameHook lbl_803D6B98[kFrameHook_Count];
// Members of lbl_803D6BE0 that the code reaches by their own address
extern S32 lbl_803D6C44[];                      // clearScreen
extern S32 lbl_803D6C68[];                      // fades[0].to
}

// Sets the defaults and removes all fades and hooks.
extern "C" int RenderSettings__SetDefaults()
{
    lbl_803D6BE0 = lbl_803A8D54;
    lbl_803D6BE0.fadeCount = 1;
    memset(lbl_803D6BE0.fades, 0, sizeof(lbl_803D6BE0.fades));
    return (int)memset(lbl_803D6B98, 0, sizeof(lbl_803D6B98));
}

// The same, but the colour that the screen was faded to stays.
extern "C" void RenderSettings__Reset()
{
    int color = lbl_803D6C68[0];
    RenderSettings__SetDefaults();
    lbl_803D6C68[0] = color;
    fn_802B4108();
}

// Shutdown; the function it calls is empty.
extern "C" void fn_80299100() { fn_802B4108(); }

// Whether the screen is cleared once per frame, also without a scene.
extern "C" void RenderSettings__SetClearScreen(int clear) { lbl_803D6C44[0] = clear; }

extern "C" void RenderSettings__SetDatabase(void* database) { lbl_803D6BE0.database = database; }

// Sets and removes the function that is called at a FrameHookStage.
extern "C" void FrameHook__Set(int stage, int func, char* arg)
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
