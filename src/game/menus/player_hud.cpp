// The meters of the players on the screen: adrenaline on the board, shot of the catapult, juju, and the guise.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/engine.h"
#include "game/level.h"
#include "game/dinky_hud.h"
#include "game/menu.h"
#include "game/world.h"

static MenuItem* gUnusedHudSprite = 0;      // never made
static S32 gUnusedHudQuad = 0;              // id of a screen quad, never made
#ifdef WHOLE_UNIT
// No code uses these
static S32 lbl_80404EC0 = 0;
static F32 lbl_80404EC4 = 0.75f;
static S32 lbl_80404EC8 = 0;
#endif
static S32 kJujuGaugeImages[2] = { 11, 12 };    // frame, fill

static MenuItem* gUnusedHudSprites[7];      // never made
#ifdef WHOLE_UNIT
static S32 lbl_803C6704[259];           // no code uses it
HudSpriteSet gBoardMeters[2];
HudBar gCatapultBars[2];
#endif
static HudGauge gJujuGauges[2];
static HudExtraGauge gGuiseIcon;

// Sprites of the adrenaline meter.
enum {
    kMeterFrame = 0,
    kMeterFirstFill = 1,        // up to half full
    kMeterSecondFill = 2,       // then this one takes its place
    kMeterLampHalf = 3,         // on from half full
    kMeterLampFull = 4,
    kMeterCap = 5
};

// Values of CGameMgr::guise.
enum {
    kGuiseNone = 0,
    kGuiseCat = 1,
    kGuiseDragon = 2,
    kGuisePiranha = 4,
    kGuiseEagle = 8
};

// Images of the guises in the inventory icons.
enum {
    kImageDragon = 0x15,
    kImageEagle = 0x16,
    kImagePiranha = 0x17,
    kImageCat = 0x18
};

#define SAFE_DELETE(p) if (p) { delete (p); (p) = 0; }

static inline void DrawSet(HudSpriteSet& set) {
    if (set.sprites[0]) {
        set.sprites[0]->Draw();
        set.sprites[1]->Draw();
        set.sprites[2]->Draw();
        set.sprites[3]->Draw();
        set.sprites[4]->Draw();
        set.sprites[5]->Draw();
    }
}

static inline void ShowSet(HudSpriteSet& set) {
    if (set.sprites[0]) {
        set.sprites[0]->ShowSelf();
        set.sprites[1]->ShowSelf();
        set.sprites[2]->ShowSelf();
        set.sprites[3]->ShowSelf();
        set.sprites[4]->ShowSelf();
        set.sprites[5]->ShowSelf();
    }
}

static inline void HideSet(HudSpriteSet& set) {
    if (set.sprites[0]) {
        set.sprites[0]->HideSelf();
        set.sprites[1]->HideSelf();
        set.sprites[2]->HideSelf();
        set.sprites[3]->HideSelf();
        set.sprites[4]->HideSelf();
        set.sprites[5]->HideSelf();
    }
}

static inline void DeleteSet(HudSpriteSet& set) {
    delete set.sprites[0];
    delete set.sprites[1];
    delete set.sprites[2];
    delete set.sprites[3];
    delete set.sprites[4];
    delete set.sprites[5];
    set.sprites[0] = 0;
    set.sprites[1] = 0;
    set.sprites[2] = 0;
    set.sprites[3] = 0;
    set.sprites[4] = 0;
    set.sprites[5] = 0;
}

static inline void DrawBar(HudBar& bar) {
    if (bar.frame) {
        bar.frame->Draw();
        bar.fill->Draw();
    }
}

static inline void ShowBar(HudBar& bar) {
    if (bar.frame) {
        bar.frame->ShowSelf();
        bar.fill->ShowSelf();
    }
}

static inline void HideBar(HudBar& bar) {
    if (bar.frame) {
        bar.frame->HideSelf();
        bar.fill->HideSelf();
    }
}

// Whether the level that runs has two views, one above the other or side by side.
static inline int HasFlag(U32 flags, U32 mask) { return flags & mask; }
static inline int IsSplitLevel(CWorld* world) {
    int split = 0;
    U32 flags = gLevels[world->setup->level].flags;
    if (HasFlag(flags, LEVEL_SPLIT_SCREEN) || HasFlag(flags, LEVEL_SPLIT_SIDE_BY_SIDE)) split = 1;
    return split;
}

// The global tables are indexed at every use in this file: a local reference to the entry gives other code.

// Updates the adrenaline meter of a player on the board; amount is 0 to 1. At 0.5 the first fill covers the whole meter,
// above that the second fill replaces it. The last two arguments are not used.
extern "C" void BoardMeter__Update(float amount, int player, float glow, float health) {
    CGameMgr* game = gGame;
    float shrink = 1.0f;
    if (game->IsTwoPlayerLevel(gWorld->GetLevel())) shrink = 2.0f;
    float top = 0.0f;
    if (player == 1) top = 240.0f;
    if (gDinkyModalShown || !CAvatar__IsControlEnabled(gWorld->GetPlayer(player))) {
        HideSet(gBoardMeters[player]);
        DrawSet(gBoardMeters[player]);
        return;
    }
    ShowSet(gBoardMeters[player]);
    if (gBoardMeters[player].sprites[0] && gBoardMeters[player].sprites[1] && gBoardMeters[player].sprites[2] &&
        gBoardMeters[player].sprites[3] && gBoardMeters[player].sprites[4] && gBoardMeters[player].sprites[5]) {
        gBoardMeters[player].sprites[kMeterFrame]->SetPos(600.0f, top + 330.0f / shrink);
        gBoardMeters[player].sprites[kMeterCap]->SetPos(599.0f, top + 330.0f / shrink - 135.0f / shrink);
        if (amount > 0.5f) {
            float fill = (amount - 0.5f) * 2.0f;
            gBoardMeters[player].sprites[kMeterFirstFill]->SetColor(1.0f, 1.0f, 1.0f, 1.0f);
            gBoardMeters[player].sprites[kMeterFirstFill]->SetClipRect(0.0f, 0.0f, 1.0f - fill, 1.0f);
            gBoardMeters[player].sprites[kMeterFirstFill]->SetScale(1.6f / shrink, 1.2f / shrink);
            gBoardMeters[player].sprites[kMeterFirstFill]->MultiplyScale(0.906f, 0.781f);
            gBoardMeters[player].sprites[kMeterFirstFill]->SetRotation(90.0f);
            gBoardMeters[player].sprites[kMeterFirstFill]->SetPos(600.0f + 3.0f / shrink, top + 330.0f / shrink + 3.0f / shrink);
            gBoardMeters[player].sprites[kMeterLampHalf]->ShowSelf();
            if (amount >= 1.0f) gBoardMeters[player].sprites[kMeterLampFull]->ShowSelf();
            else gBoardMeters[player].sprites[kMeterLampFull]->HideSelf();
            gBoardMeters[player].sprites[kMeterSecondFill]->SetColor(1.0f, 1.0f, 1.0f, 1.0f);
            gBoardMeters[player].sprites[kMeterSecondFill]->SetClipRect(1.0f - fill, 0.0f, 1.0f, 1.0f);
            gBoardMeters[player].sprites[kMeterSecondFill]->SetScale(1.6f / shrink, 1.2f / shrink);
            gBoardMeters[player].sprites[kMeterSecondFill]->MultiplyScale(0.906f, 0.781f);
            gBoardMeters[player].sprites[kMeterSecondFill]->SetRotation(90.0f);
            gBoardMeters[player].sprites[kMeterSecondFill]->SetPos(600.0f + 3.0f / shrink, top + 330.0f / shrink + 3.0f / shrink);
        } else {
            float fill = amount * 2.0f;
            gBoardMeters[player].sprites[kMeterSecondFill]->SetClipRect(1.0f, 0.0f, 1.0f, 1.0f);
            gBoardMeters[player].sprites[kMeterSecondFill]->SetScale(1.6f / shrink, 1.2f / shrink);
            gBoardMeters[player].sprites[kMeterSecondFill]->MultiplyScale(0.906f, 0.781f);
            gBoardMeters[player].sprites[kMeterSecondFill]->SetRotation(90.0f);
            gBoardMeters[player].sprites[kMeterSecondFill]->SetPos(600.0f + 3.0f / shrink, top + 330.0f / shrink + 3.0f / shrink);
            if (amount == 0.5f) gBoardMeters[player].sprites[kMeterLampHalf]->ShowSelf();
            else gBoardMeters[player].sprites[kMeterLampHalf]->HideSelf();
            gBoardMeters[player].sprites[kMeterLampFull]->HideSelf();
            gBoardMeters[player].sprites[kMeterFirstFill]->SetColor(1.0f, 1.0f, 1.0f, 1.0f);
            gBoardMeters[player].sprites[kMeterFirstFill]->SetClipRect(1.0f - fill, 0.0f, 1.0f, 1.0f);
            gBoardMeters[player].sprites[kMeterFirstFill]->SetScale(1.6f / shrink, 1.2f / shrink);
            gBoardMeters[player].sprites[kMeterFirstFill]->MultiplyScale(0.906f, 0.781f);
            gBoardMeters[player].sprites[kMeterFirstFill]->SetRotation(90.0f);
            gBoardMeters[player].sprites[kMeterFirstFill]->SetPos(600.0f + 3.0f / shrink, top + 330.0f / shrink + 3.0f / shrink);
        }
        DrawSet(gBoardMeters[player]);
    }
}

// Makes the sprites of the adrenaline meter of a player that do not exist yet.
extern "C" void BoardMeter__Create(int player) {
    CGameMgr* game = gGame;
    float shrink = 1.0f;
    if (game->IsTwoPlayerLevel(gWorld->GetLevel())) shrink = 2.0f;
    float top = 0.0f;
    if (player == 1) top = 240.0f;
    if (!gBoardMeters[player].sprites[kMeterFrame]) {
        gBoardMeters[player].sprites[kMeterFrame] = new MenuItem;
        gBoardMeters[player].sprites[kMeterFrame]->Init(gMeterTextures, 0, 0, 1, 1);
        gBoardMeters[player].sprites[kMeterFrame]->SetPivot(0.5f, 0.5f);
        gBoardMeters[player].sprites[kMeterFrame]->SetPos(600.0f, 330.0f / shrink);
        gBoardMeters[player].sprites[kMeterFrame]->SetLayer(0x1000);
        gBoardMeters[player].sprites[kMeterFrame]->SetScale(1.6f / shrink, 1.2f / shrink);
        gBoardMeters[player].sprites[kMeterFrame]->SetRotation(90.0f);
        gBoardMeters[player].sprites[kMeterFrame]->Draw();
    }
    if (!gBoardMeters[player].sprites[kMeterFirstFill]) {
        gBoardMeters[player].sprites[kMeterFirstFill] = new MenuItem;
        gBoardMeters[player].sprites[kMeterFirstFill]->Init(gMeterTextures, 1, 0, 1, 1);
        gBoardMeters[player].sprites[kMeterFirstFill]->SetPivot(0.5f, 0.5f);
        gBoardMeters[player].sprites[kMeterFirstFill]->SetPos(600.0f, 330.0f / shrink);
        gBoardMeters[player].sprites[kMeterFirstFill]->SetLayer(0xE00);
        gBoardMeters[player].sprites[kMeterFirstFill]->SetClipRect(0.0f, 1.0f, 1.0f, 1.0f);
        gBoardMeters[player].sprites[kMeterFirstFill]->SetScale(1.6f / shrink, 1.2f / shrink);
        gBoardMeters[player].sprites[kMeterFirstFill]->SetRotation(90.0f);
        gBoardMeters[player].sprites[kMeterFirstFill]->Draw();
    }
    if (!gBoardMeters[player].sprites[kMeterSecondFill]) {
        gBoardMeters[player].sprites[kMeterSecondFill] = new MenuItem;
        gBoardMeters[player].sprites[kMeterSecondFill]->Init(gMeterTextures, 2, 0, 1, 1);
        gBoardMeters[player].sprites[kMeterSecondFill]->SetPivot(0.5f, 0.5f);
        gBoardMeters[player].sprites[kMeterSecondFill]->SetPos(600.0f, 330.0f / shrink);
        gBoardMeters[player].sprites[kMeterSecondFill]->SetLayer(0xF00);
        gBoardMeters[player].sprites[kMeterSecondFill]->SetClipRect(0.0f, 1.0f, 1.0f, 1.0f);
        gBoardMeters[player].sprites[kMeterSecondFill]->SetScale(1.6f / shrink, 1.2f / shrink);
        gBoardMeters[player].sprites[kMeterSecondFill]->SetRotation(90.0f);
        gBoardMeters[player].sprites[kMeterSecondFill]->Draw();
    }
    if (!gBoardMeters[player].sprites[kMeterCap]) {
        gBoardMeters[player].sprites[kMeterCap] = new MenuItem;
        gBoardMeters[player].sprites[kMeterCap]->Init(gMeterTextures, 5, 0, 1, 1);
        gBoardMeters[player].sprites[kMeterCap]->SetPivot(0.5f, 0.5f);
        gBoardMeters[player].sprites[kMeterCap]->SetPos(599.0f, 330.0f / shrink - 135.0f / shrink);
        gBoardMeters[player].sprites[kMeterCap]->SetLayer(0x1000);
        gBoardMeters[player].sprites[kMeterCap]->SetScale(1.1f / shrink, 1.1f / shrink);
        gBoardMeters[player].sprites[kMeterCap]->Draw();
    }
    if (!gBoardMeters[player].sprites[kMeterLampHalf]) {
        gBoardMeters[player].sprites[kMeterLampHalf] = new MenuItem;
        gBoardMeters[player].sprites[kMeterLampHalf]->Init(gMeterTextures, 4, 0, 1, 1);
        gBoardMeters[player].sprites[kMeterLampHalf]->SetPivot(0.5f, 0.5f);
        gBoardMeters[player].sprites[kMeterLampHalf]->SetPos(595.0f - 13.0f / shrink, top + 330.0f / shrink - 135.0f / shrink);
        gBoardMeters[player].sprites[kMeterLampHalf]->SetLayer(0xE00);
        gBoardMeters[player].sprites[kMeterLampHalf]->SetClipRect(0.0f, 0.0f, 1.0f, 1.0f);
        gBoardMeters[player].sprites[kMeterLampHalf]->SetScale(0.8f / shrink, 0.80000007f / shrink);
        gBoardMeters[player].sprites[kMeterLampHalf]->Draw();
    }
    if (!gBoardMeters[player].sprites[kMeterLampFull]) {
        gBoardMeters[player].sprites[kMeterLampFull] = new MenuItem;
        gBoardMeters[player].sprites[kMeterLampFull]->Init(gMeterTextures, 4, 0, 1, 1);
        gBoardMeters[player].sprites[kMeterLampFull]->SetPivot(0.5f, 0.5f);
        gBoardMeters[player].sprites[kMeterLampFull]->SetPos(604.0f + 11.0f / shrink, top + 330.0f / shrink - 135.0f / shrink - 1.0f);
        gBoardMeters[player].sprites[kMeterLampFull]->SetLayer(0xF00);
        gBoardMeters[player].sprites[kMeterLampFull]->SetClipRect(0.0f, 0.0f, 1.0f, 1.0f);
        gBoardMeters[player].sprites[kMeterLampFull]->SetScale(0.8f / shrink, 0.80000007f / shrink);
        gBoardMeters[player].sprites[kMeterLampFull]->Draw();
    }
}

// Deletes the adrenaline meter of a player.
extern "C" void BoardMeter__Destroy(int player) {
    DeleteSet(gBoardMeters[player]);
}

// Updates the bar that shows how far the catapult of a player is loaded. The bar is full at an amount of 0.5; above that
// it starts again. The last two arguments are not used.
extern "C" void CatapultBar__Update(float amount, int player, float, float) {
    CGameMgr* game = gGame;
    float shrink = 1.0f;
    if (game->IsTwoPlayerLevel(gWorld->GetLevel())) shrink = 2.0f;
    float top = 0.0f;
    if (player == 1) top = 240.0f;
    if (gDinkyModalShown || !CAvatar__IsControlEnabled(gWorld->GetPlayer(player))) {
        HideBar(gCatapultBars[player]);
        DrawBar(gCatapultBars[player]);
        return;
    }
    ShowBar(gCatapultBars[player]);
    if (gCatapultBars[player].frame && gCatapultBars[player].fill) {
        float y = top + 330.0f / shrink;
        gCatapultBars[player].frame->SetPos(580.0f, y);
        if (amount > 0.5f) {
            float fill = (amount - 0.5f) * 2.0f;
            gCatapultBars[player].fill->SetColor(1.0f, 1.0f, 1.0f, 1.0f);
            gCatapultBars[player].fill->SetClipRect(0.0f, 0.0f, fill, 1.0f);
            gCatapultBars[player].fill->SetScale(1.5f, 1.25f);
            gCatapultBars[player].fill->SetPos(3.0f / shrink + 600.0f - 22.0f, y + 3.0f / shrink);
        } else {
            float fill = amount * 2.0f;
            gCatapultBars[player].fill->SetColor(1.0f, 1.0f, 1.0f, 1.0f);
            gCatapultBars[player].fill->SetClipRect(0.0f, 0.0f, fill, 1.0f);
            gCatapultBars[player].fill->SetScale(1.5f, 1.25f);
            gCatapultBars[player].fill->SetPos(3.0f / shrink + 600.0f - 22.0f, y + 3.0f / shrink - 1.0f);
        }
        DrawBar(gCatapultBars[player]);
    }
}

// Makes the sprites of the catapult bar of a player that do not exist yet.
extern "C" void CatapultBar__Create(int player) {
    CGameMgr* game = gGame;
    float shrink = 1.0f;
    if (game->IsTwoPlayerLevel(gWorld->GetLevel())) shrink = 2.0f;
    float top = 0.0f;           // not used
    if (!gCatapultBars[player].frame) {
        gCatapultBars[player].frame = new MenuItem;
        gCatapultBars[player].frame->Init(gMeterTextures, 0, 0, 1, 1);
        gCatapultBars[player].frame->SetPivot(0.5f, 0.5f);
        gCatapultBars[player].frame->SetPos(580.0f, 330.0f / shrink);
        gCatapultBars[player].frame->SetLayer(0x1000);
        gCatapultBars[player].frame->SetScale(1.5f, 1.25f);
        gCatapultBars[player].frame->Rotate(-90.0f);
        gCatapultBars[player].frame->Draw();
    }
    if (!gCatapultBars[player].fill) {
        gCatapultBars[player].fill = new MenuItem;
        gCatapultBars[player].fill->Init(gMeterTextures, 1, 0, 1, 1);
        gCatapultBars[player].fill->SetPivot(0.5f, 0.5f);
        gCatapultBars[player].fill->SetPos(578.0f, 330.0f / shrink);
        gCatapultBars[player].fill->SetLayer(0xE00);
        gCatapultBars[player].fill->SetClipRect(1.0f, 0.0f, 1.0f, 1.0f);
        gCatapultBars[player].fill->SetScale(1.5f, 1.25f);
        gCatapultBars[player].fill->Rotate(-90.0f);
        gCatapultBars[player].fill->Draw();
    }
}

// Deletes the catapult bar of a player.
extern "C" void CatapultBar__Destroy(int player) {
    HudBar& bar = gCatapultBars[player];
    delete bar.frame;
    delete bar.fill;
    bar.frame = 0;
    bar.fill = 0;
}

#ifdef WHOLE_UNIT
// The functions named Dropped are not in retail: its linker dropped what nothing calls, but kept the constants.
// Their code is a guess.
void UnusedHudSprites__Dropped1(MenuItem* item) {
    item->SetScale(1.0f, 1.0f);
    item->SetPivot(0.5f, 0.5f);
    item->SetPos(10.0f, 320.0f);
    item->SetSize(230.0f, 1.6f);
    item->SetRotation(0.0f);
    item->SetPos(640.0f, 480.0f);
}

void UnusedHudSprites__Dropped2(MenuItem* item) {
    item->SetWidth(10.0f);
    item->SetPos(5.0f, 6.0f);
}

void UnusedHudSprites__Dropped3(MenuItem* item) { item->SetPos(5.0f, 6.0f); }

void UnusedHudSprites__Dropped4(MenuItem* item) { item->SetPos(5.0f, 6.0f); }

void UnusedHudSprites__Dropped5(MenuItem* item) {
    item->SetScale(1.5f, 0.25f);
    item->SetWidth(1.1f);
}

void UnusedHudSprites__Dropped6(MenuItem* item) {
    item->SetScale(1.1f, 0.4f);
    item->SetAlpha(0.25f);
    item->SetColor(1.0f, 128.0f / 255.0f, 0.0f, 1.0f);
    item->SetColor(96.0f / 255.0f, 96.0f / 255.0f, 0.2f, 1.0f);
}

void UnusedHudSprites__Dropped7(MenuItem* item) {
    item->SetPos(0.0f, 600.0f);
    item->SetOffset(15.0f, 4.0f);
}

// One color for each player
void UnusedHudSprites__Dropped8(MenuItem* item, int player) {
    static const Color colors[4] = { { 0xFF, 0x20, 0x20, 0xFF }, { 0x20, 0xFF, 0x20, 0xFF }, { 0x20, 0x20, 0xFF, 0xFF }, { 0xFF, 0xFF, 0x20, 0xFF } };
    item->SetColorPacked(colors[player].Word());
    item->SetPivot(0.0f, 0.5f);
    item->SetPos(15.0f, 110.0f);
    item->SetOffset(30.0f, 140.0f);
    item->SetSize(80.0f, 0.75f);
    item->SetScale(1.1f, 32.0f);
    item->SetAlpha(1.0f);
    item->SetPos(150.0f, 400.0f);
    item->SetOffset(330.0f, 0.25f);
    item->SetWidth(230.0f);
}

void UnusedHudSprites__Dropped9(MenuItem* item) {
    item->SetScale(0.0f, 1.0f);
    item->SetPos(300.0f, 0.5f);
    item->SetPos(580.0f, 340.0f);
    item->SetRotation(-90.0f);
}

void UnusedHudSprites__Dropped10(MenuItem* item) {
    item->SetPivot(0.0f, 1.0f);
    item->SetAlpha(0.3f);
    item->SetPos(15.0f, 140.0f);
    item->SetPos(256.0f, 30.0f);
    item->SetPos(20.0f, 170.0f);
    item->SetPos(210.0f, 230.0f);
    item->SetPos(2.0f, 232.0f);
    item->SetPos(98.0f, 330.0f);
    item->SetPos(332.0f, 68.0f);
}
#endif

// Deletes sprites that nothing makes any more.
extern "C" void UnusedHudSprites__Destroy() {
    delete gUnusedHudSprite;
    for (int i = 0; i < 7; i++) SAFE_DELETE(gUnusedHudSprites[i]);
    gUnusedHudSprite = 0;
    if (gUnusedHudQuad) {
        EffectHandle__Release((int)gUnusedHudQuad);
        gUnusedHudQuad = 0;
    }
}

// Makes the juju gauge of a player. Without enable, and in the Vine Climb, there is none.
extern "C" void JujuGauge__Create(int player, int enable) {
    if (enable && gWorld->setup->level != LEVEL_D_VINE) {
        for (int i = 0; i < 2; i++) {
            gJujuGauges[player].sprites[i] = new MenuItem;
            gJujuGauges[player].sprites[i]->Init(gItemIconTextures, kJujuGaugeImages[i], 0, 1, 1);
            gJujuGauges[player].sprites[i]->SetPivot(0.5f, 0.5f);
            gJujuGauges[player].sprites[i]->SetColor(1.0f, 1.0f, 1.0f, 0.7f);
            gJujuGauges[player].sprites[i]->SetScale(0.7f, 0.7f);
            gJujuGauges[player].sprites[i]->EnableShadow();
            gJujuGauges[player].sprites[i]->SetLayer(0x1100 + i * 0x100);
            float x, y;
            if (player == 0) {
                x = 58.0f;
                y = 80.0f;
                if (gGame->IsTwoPlayerLevel(gWorld->GetLevel()) && IsSplitLevel(gWorld) &&
                    !(gLevels[gWorld->setup->level].flags & LEVEL_SPLIT_SIDE_BY_SIDE))
                    y += 5.0f;
            } else if (IsSplitLevel(gWorld) && !(gLevels[gWorld->setup->level].flags & LEVEL_SPLIT_SIDE_BY_SIDE)) {
                x = 58.0f;
                y = 320.0f;
            } else {
                x = 582.0f;
                y = 85.0f;
            }
            if (gLevels[gWorld->setup->level].flags & LEVEL_DINKY_GAME) y += 30.0f;
            gJujuGauges[player].sprites[i]->SetPos(x, y);
            gJujuGauges[player].sprites[i]->Draw();
            gJujuGauges[player].height = gJujuGauges[player].sprites[i]->GetHeight();
        }
        gJujuGauges[player].used = 1;
        gJujuGauges[player].on = 1;
        gJujuGauges[player].blinkTime = 0.0f;
        gJujuGauges[player].visible = 1;
        if (gLoadingScreenOn) {
            gJujuGauges[player].hiddenForLoading = 1;
            JujuGauge__SetHidden(player, 1);
        }
    } else {
        gJujuGauges[player].used = 0;
        gJujuGauges[player].on = 0;
    }
}

// Deletes the juju gauge of a player.
extern "C" void JujuGauge__Destroy(int player) {
    if (gJujuGauges[player].used) {
        for (int i = 0; i < 2; i++) SAFE_DELETE(gJujuGauges[player].sprites[i]);
        gJujuGauges[player].used = 0;
        gJujuGauges[player].on = 0;
    }
}

// Switches the juju gauge of a player on or off. While it is off, JujuGauge__SetHidden leaves it alone.
extern "C" void JujuGauge__SetEnabled(int player, int on) {
    if (gJujuGauges[player].used) {
        gJujuGauges[player].on = 1;
        JujuGauge__SetHidden(player, on == 0);
        gJujuGauges[player].on = on;
    }
}

// Updates the juju gauge of a player; amount is 0 to 1. Below a quarter it blinks with a sound if warn is set, faster
// the less is left.
extern "C" void JujuGauge__Update(int player, int warn, float amount) {
    if (!gJujuGauges[player].on) return;
    if (gJujuGauges[player].hiddenForLoading) {
        int loading = gLoadingScreenOn;
        if (!loading) {
            JujuGauge__SetHidden(player, 0);
            gJujuGauges[player].hiddenForLoading = loading;
        }
    }
    if (gGame->cutscenePlayer->bits.running) {
        JujuGauge__SetHidden(player, 1);
        return;
    }
    if (amount == 0.0f) {
        gJujuGauges[player].sprites[0]->SetImage(kJujuGaugeImages[0], 0, 1, 1);
        gJujuGauges[player].sprites[1]->SetClipRect(0.0f, 1.0f, 1.0f, 1.0f);
    } else {
        gJujuGauges[player].sprites[0]->SetImage(kJujuGaugeImages[0], 0, 1, 1);
        gJujuGauges[player].sprites[1]->SetClipRect(0.0f, 1.0f - amount, 1.0f, 1.0f);
        gJujuGauges[player].sprites[1]->Draw();
    }
    if (gJujuGauges[player].hiddenForLoading) return;
    gJujuGauges[player].blinkTime += gTime.dt;
    if (amount < 0.25f && warn) {
        if (gJujuGauges[player].blinkTime > Max(amount * 5.0f, 0.1f)) {
            JujuGauge__SetHidden(player, gJujuGauges[player].visible);
            gJujuGauges[player].blinkTime = 0.0f;
            if (gJujuGauges[player].visible) Sfx__Play2D("low_mana_warning_on", 1.0f, 0, 0.0f);
            else Sfx__Play2D("low_mana_warning_off", 1.0f, 0, 0.0f);
        }
    } else {
        JujuGauge__SetHidden(player, 0);
    }
}

// Does nothing. The debug overlay calls it when it is switched on (0, 1) and off (0, 0).
extern "C" void fn_80052418(int, int) {}

// Hides or shows the juju gauge of a player.
extern "C" void JujuGauge__SetHidden(int player, int hide) {
    if (!gJujuGauges[player].on) return;
    for (int i = 0; i < 2; i++) {
        if (hide) {
            gJujuGauges[player].sprites[i]->HideSelf();
            gJujuGauges[player].sprites[i]->SetScale(0.0f, 0.0f);
            gJujuGauges[player].visible = 0;
        } else {
            gJujuGauges[player].sprites[i]->ShowSelf();
            gJujuGauges[player].sprites[i]->SetScale(1.0f, 1.0f);
            gJujuGauges[player].visible = 1;
        }
        gJujuGauges[player].sprites[i]->Draw();
    }
}

// Makes the icon of the animal guise, which is shown while there is enough juju for its attack.
extern "C" void GuiseIcon__Create(int create, CAvatar* avatar) {
    if (create) {
        HudExtraGauge* gauge = &gGuiseIcon;
        gauge->sprite = new MenuItem;
        switch (gGame->guise) {
        default:
            gGuiseIcon.sprite->Init(gItemIconTextures, kImageEagle, 0, 1, 1);
            gGuiseIcon.cost = avatar->tuning.SpiritEagleAttackCost;
            break;
        case kGuiseCat:
            gGuiseIcon.sprite->Init(gItemIconTextures, kImageCat, 0, 1, 1);
            gauge->cost = avatar->tuning.SpiritJaguarAttackCost;
            break;
        case kGuiseDragon:
            gGuiseIcon.sprite->Init(gItemIconTextures, kImageDragon, 0, 1, 1);
            gauge->cost = 600.0f;
            break;
        case kGuisePiranha:
            gGuiseIcon.sprite->Init(gItemIconTextures, kImagePiranha, 0, 1, 1);
            gauge->cost = 600.0f;
            break;
        }
        gGuiseIcon.sprite->SetPivot(0.5f, 0.5f);
        gGuiseIcon.sprite->SetColor(1.0f, 1.0f, 1.0f, 0.7f);
        gGuiseIcon.sprite->SetScale(1.0f, 1.0f);
        gGuiseIcon.sprite->EnableShadow();
        gGuiseIcon.sprite->SetLayer(0x1E00);
        gGuiseIcon.sprite->SetPos(GetScreenWidthF() * 0.156f, GetScreenHeightF() * 0.12f);
        gGuiseIcon.sprite->Draw();
        float height = gGuiseIcon.sprite->GetHeight();
        gGuiseIcon.used = 1;
        gGuiseIcon.height = height;
        gGuiseIcon.visible = 1;
        if (gLoadingScreenOn && gGame->guise) GuiseIcon__SetHidden(1);
    } else {
        gGuiseIcon.used = create;
    }
}

// Deletes the icon of the guise.
extern "C" void GuiseIcon__Destroy() {
    if (gGuiseIcon.used && gGuiseIcon.sprite) {
        delete gGuiseIcon.sprite;
        gGuiseIcon.sprite = 0;
    }
    gGuiseIcon.used = 0;
}

// Updates the icon of the guise for an amount of juju.
extern "C" void GuiseIcon__Update(float juju) {
    HudExtraGauge* gauge = &gGuiseIcon;
    if (!gauge->used) return;
    if (gGame->guise) GuiseIcon__SetHidden(0);
    if ((gGame->cutscenePlayer->bits.running) || gLoadingScreenOn) {
        if (gGame->guise) {
            gauge->unk_0C = 0;
            GuiseIcon__SetHidden(1);
        }
        return;
    }
    if (!(gauge->cost > juju)) {
        switch (gGame->guise) {
        default: gGuiseIcon.sprite->SetImage(kImageEagle, 0, 1, 1); break;
        case kGuiseCat: gGuiseIcon.sprite->SetImage(kImageCat, 0, 1, 1); break;
        case kGuiseDragon: gGuiseIcon.sprite->SetImage(kImageDragon, 0, 1, 1); break;
        case kGuisePiranha: gGuiseIcon.sprite->SetImage(kImagePiranha, 0, 1, 1); break;
        }
        if (gGame->guise) gGuiseIcon.sprite->Show();
    } else {
        if (gGame->guise) gGuiseIcon.sprite->Hide();
    }
    gGuiseIcon.sprite->Draw();
}

// Hides or shows the icon of the guise.
extern "C" void GuiseIcon__SetHidden(int hide) {
    HudExtraGauge* gauge = &gGuiseIcon;
    if (!gauge->used) return;
    if (hide) {
        gGuiseIcon.sprite->HideSelf();
        gGuiseIcon.sprite->SetScale(0.0f, 0.0f);
        gauge->visible = 0;
    } else {
        gGuiseIcon.sprite->ShowSelf();
        gGuiseIcon.sprite->SetScale(1.0f, 1.0f);
        gauge->visible = 1;
    }
    gGuiseIcon.sprite->Draw();
}

#ifdef WHOLE_UNIT
// See UnusedHudSprites__Dropped1. An alpha that comes and goes within half a second would fit the constants.
void GuiseIcon__Dropped1(F32* alpha) {
    float dt = (float)gTime.delta * 0.001f;
    *alpha += dt * 510.0f;
}

void GuiseIcon__Dropped2(F32* alpha) {
    float dt = (float)gTime.delta * 0.001f;
    *alpha -= dt * 510.0f;
}
#endif
