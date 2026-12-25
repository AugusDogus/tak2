// The meters of the players on the screen: adrenaline on the board, shot of the catapult, juju, and the guise.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/engine.h"
#include "game/level.h"
#include "game/menu.h"
#include "game/world.h"

extern "C" {
extern GP(void) lbl_80404EA0;           // texture database fluff\inventoryicons_gcn.dbl
extern GP(void) lbl_80404EA4;           // that of the board or the catapult: snowsprites_GCN.dbl, catapultsprites.dbl
extern GP(MenuItem) lbl_80404EB8;       // never made
extern GP(MenuItem) lbl_803C66E8[7];    // never made
extern S32 lbl_80404EBC;                // id of a screen quad, never made
extern S32 lbl_80404ECC[2];             // images of the juju gauge: frame, fill
extern S32 lbl_80404F00;                // the loading screen is up
}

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
    if (lbl_804050E8 || !CAvatar__IsControlEnabled((char*)gWorld->GetPlayer(player))) {
        HideSet(lbl_803BF7B8[player]);
        DrawSet(lbl_803BF7B8[player]);
        return;
    }
    ShowSet(lbl_803BF7B8[player]);
    if (lbl_803BF7B8[player].sprites[0] && lbl_803BF7B8[player].sprites[1] && lbl_803BF7B8[player].sprites[2] &&
        lbl_803BF7B8[player].sprites[3] && lbl_803BF7B8[player].sprites[4] && lbl_803BF7B8[player].sprites[5]) {
        lbl_803BF7B8[player].sprites[kMeterFrame]->SetPos(600.0f, top + 330.0f / shrink);
        lbl_803BF7B8[player].sprites[kMeterCap]->SetPos(599.0f, top + 330.0f / shrink - 135.0f / shrink);
        if (amount > 0.5f) {
            float fill = (amount - 0.5f) * 2.0f;
            lbl_803BF7B8[player].sprites[kMeterFirstFill]->SetColor(1.0f, 1.0f, 1.0f, 1.0f);
            lbl_803BF7B8[player].sprites[kMeterFirstFill]->SetClipRect(0.0f, 0.0f, 1.0f - fill, 1.0f);
            lbl_803BF7B8[player].sprites[kMeterFirstFill]->SetScale(1.6f / shrink, 1.2f / shrink);
            lbl_803BF7B8[player].sprites[kMeterFirstFill]->MultiplyScale(0.906f, 0.781f);
            lbl_803BF7B8[player].sprites[kMeterFirstFill]->SetRotation(90.0f);
            lbl_803BF7B8[player].sprites[kMeterFirstFill]->SetPos(600.0f + 3.0f / shrink, top + 330.0f / shrink + 3.0f / shrink);
            lbl_803BF7B8[player].sprites[kMeterLampHalf]->ShowSelf();
            if (amount >= 1.0f) lbl_803BF7B8[player].sprites[kMeterLampFull]->ShowSelf();
            else lbl_803BF7B8[player].sprites[kMeterLampFull]->HideSelf();
            lbl_803BF7B8[player].sprites[kMeterSecondFill]->SetColor(1.0f, 1.0f, 1.0f, 1.0f);
            lbl_803BF7B8[player].sprites[kMeterSecondFill]->SetClipRect(1.0f - fill, 0.0f, 1.0f, 1.0f);
            lbl_803BF7B8[player].sprites[kMeterSecondFill]->SetScale(1.6f / shrink, 1.2f / shrink);
            lbl_803BF7B8[player].sprites[kMeterSecondFill]->MultiplyScale(0.906f, 0.781f);
            lbl_803BF7B8[player].sprites[kMeterSecondFill]->SetRotation(90.0f);
            lbl_803BF7B8[player].sprites[kMeterSecondFill]->SetPos(600.0f + 3.0f / shrink, top + 330.0f / shrink + 3.0f / shrink);
        } else {
            float fill = amount * 2.0f;
            lbl_803BF7B8[player].sprites[kMeterSecondFill]->SetClipRect(1.0f, 0.0f, 1.0f, 1.0f);
            lbl_803BF7B8[player].sprites[kMeterSecondFill]->SetScale(1.6f / shrink, 1.2f / shrink);
            lbl_803BF7B8[player].sprites[kMeterSecondFill]->MultiplyScale(0.906f, 0.781f);
            lbl_803BF7B8[player].sprites[kMeterSecondFill]->SetRotation(90.0f);
            lbl_803BF7B8[player].sprites[kMeterSecondFill]->SetPos(600.0f + 3.0f / shrink, top + 330.0f / shrink + 3.0f / shrink);
            if (amount == 0.5f) lbl_803BF7B8[player].sprites[kMeterLampHalf]->ShowSelf();
            else lbl_803BF7B8[player].sprites[kMeterLampHalf]->HideSelf();
            lbl_803BF7B8[player].sprites[kMeterLampFull]->HideSelf();
            lbl_803BF7B8[player].sprites[kMeterFirstFill]->SetColor(1.0f, 1.0f, 1.0f, 1.0f);
            lbl_803BF7B8[player].sprites[kMeterFirstFill]->SetClipRect(1.0f - fill, 0.0f, 1.0f, 1.0f);
            lbl_803BF7B8[player].sprites[kMeterFirstFill]->SetScale(1.6f / shrink, 1.2f / shrink);
            lbl_803BF7B8[player].sprites[kMeterFirstFill]->MultiplyScale(0.906f, 0.781f);
            lbl_803BF7B8[player].sprites[kMeterFirstFill]->SetRotation(90.0f);
            lbl_803BF7B8[player].sprites[kMeterFirstFill]->SetPos(600.0f + 3.0f / shrink, top + 330.0f / shrink + 3.0f / shrink);
        }
        DrawSet(lbl_803BF7B8[player]);
    }
}

// Makes the sprites of the adrenaline meter of a player that do not exist yet.
extern "C" void BoardMeter__Create(int player) {
    CGameMgr* game = gGame;
    float shrink = 1.0f;
    if (game->IsTwoPlayerLevel(gWorld->GetLevel())) shrink = 2.0f;
    float top = 0.0f;
    if (player == 1) top = 240.0f;
    if (!lbl_803BF7B8[player].sprites[kMeterFrame]) {
        lbl_803BF7B8[player].sprites[kMeterFrame] = new MenuItem;
        lbl_803BF7B8[player].sprites[kMeterFrame]->Init(lbl_80404EA4, 0, 0, 1, 1);
        lbl_803BF7B8[player].sprites[kMeterFrame]->SetPivot(0.5f, 0.5f);
        lbl_803BF7B8[player].sprites[kMeterFrame]->SetPos(600.0f, 330.0f / shrink);
        lbl_803BF7B8[player].sprites[kMeterFrame]->SetLayer(0x1000);
        lbl_803BF7B8[player].sprites[kMeterFrame]->SetScale(1.6f / shrink, 1.2f / shrink);
        lbl_803BF7B8[player].sprites[kMeterFrame]->SetRotation(90.0f);
        lbl_803BF7B8[player].sprites[kMeterFrame]->Draw();
    }
    if (!lbl_803BF7B8[player].sprites[kMeterFirstFill]) {
        lbl_803BF7B8[player].sprites[kMeterFirstFill] = new MenuItem;
        lbl_803BF7B8[player].sprites[kMeterFirstFill]->Init(lbl_80404EA4, 1, 0, 1, 1);
        lbl_803BF7B8[player].sprites[kMeterFirstFill]->SetPivot(0.5f, 0.5f);
        lbl_803BF7B8[player].sprites[kMeterFirstFill]->SetPos(600.0f, 330.0f / shrink);
        lbl_803BF7B8[player].sprites[kMeterFirstFill]->SetLayer(0xE00);
        lbl_803BF7B8[player].sprites[kMeterFirstFill]->SetClipRect(0.0f, 1.0f, 1.0f, 1.0f);
        lbl_803BF7B8[player].sprites[kMeterFirstFill]->SetScale(1.6f / shrink, 1.2f / shrink);
        lbl_803BF7B8[player].sprites[kMeterFirstFill]->SetRotation(90.0f);
        lbl_803BF7B8[player].sprites[kMeterFirstFill]->Draw();
    }
    if (!lbl_803BF7B8[player].sprites[kMeterSecondFill]) {
        lbl_803BF7B8[player].sprites[kMeterSecondFill] = new MenuItem;
        lbl_803BF7B8[player].sprites[kMeterSecondFill]->Init(lbl_80404EA4, 2, 0, 1, 1);
        lbl_803BF7B8[player].sprites[kMeterSecondFill]->SetPivot(0.5f, 0.5f);
        lbl_803BF7B8[player].sprites[kMeterSecondFill]->SetPos(600.0f, 330.0f / shrink);
        lbl_803BF7B8[player].sprites[kMeterSecondFill]->SetLayer(0xF00);
        lbl_803BF7B8[player].sprites[kMeterSecondFill]->SetClipRect(0.0f, 1.0f, 1.0f, 1.0f);
        lbl_803BF7B8[player].sprites[kMeterSecondFill]->SetScale(1.6f / shrink, 1.2f / shrink);
        lbl_803BF7B8[player].sprites[kMeterSecondFill]->SetRotation(90.0f);
        lbl_803BF7B8[player].sprites[kMeterSecondFill]->Draw();
    }
    if (!lbl_803BF7B8[player].sprites[kMeterCap]) {
        lbl_803BF7B8[player].sprites[kMeterCap] = new MenuItem;
        lbl_803BF7B8[player].sprites[kMeterCap]->Init(lbl_80404EA4, 5, 0, 1, 1);
        lbl_803BF7B8[player].sprites[kMeterCap]->SetPivot(0.5f, 0.5f);
        lbl_803BF7B8[player].sprites[kMeterCap]->SetPos(599.0f, 330.0f / shrink - 135.0f / shrink);
        lbl_803BF7B8[player].sprites[kMeterCap]->SetLayer(0x1000);
        lbl_803BF7B8[player].sprites[kMeterCap]->SetScale(1.1f / shrink, 1.1f / shrink);
        lbl_803BF7B8[player].sprites[kMeterCap]->Draw();
    }
    if (!lbl_803BF7B8[player].sprites[kMeterLampHalf]) {
        lbl_803BF7B8[player].sprites[kMeterLampHalf] = new MenuItem;
        lbl_803BF7B8[player].sprites[kMeterLampHalf]->Init(lbl_80404EA4, 4, 0, 1, 1);
        lbl_803BF7B8[player].sprites[kMeterLampHalf]->SetPivot(0.5f, 0.5f);
        lbl_803BF7B8[player].sprites[kMeterLampHalf]->SetPos(595.0f - 13.0f / shrink, top + 330.0f / shrink - 135.0f / shrink);
        lbl_803BF7B8[player].sprites[kMeterLampHalf]->SetLayer(0xE00);
        lbl_803BF7B8[player].sprites[kMeterLampHalf]->SetClipRect(0.0f, 0.0f, 1.0f, 1.0f);
        lbl_803BF7B8[player].sprites[kMeterLampHalf]->SetScale(0.8f / shrink, 0.80000007f / shrink);
        lbl_803BF7B8[player].sprites[kMeterLampHalf]->Draw();
    }
    if (!lbl_803BF7B8[player].sprites[kMeterLampFull]) {
        lbl_803BF7B8[player].sprites[kMeterLampFull] = new MenuItem;
        lbl_803BF7B8[player].sprites[kMeterLampFull]->Init(lbl_80404EA4, 4, 0, 1, 1);
        lbl_803BF7B8[player].sprites[kMeterLampFull]->SetPivot(0.5f, 0.5f);
        lbl_803BF7B8[player].sprites[kMeterLampFull]->SetPos(604.0f + 11.0f / shrink, top + 330.0f / shrink - 135.0f / shrink - 1.0f);
        lbl_803BF7B8[player].sprites[kMeterLampFull]->SetLayer(0xF00);
        lbl_803BF7B8[player].sprites[kMeterLampFull]->SetClipRect(0.0f, 0.0f, 1.0f, 1.0f);
        lbl_803BF7B8[player].sprites[kMeterLampFull]->SetScale(0.8f / shrink, 0.80000007f / shrink);
        lbl_803BF7B8[player].sprites[kMeterLampFull]->Draw();
    }
}

// Deletes the adrenaline meter of a player.
extern "C" void BoardMeter__Destroy(int player) {
    DeleteSet(lbl_803BF7B8[player]);
}

// Updates the bar that shows how far the catapult of a player is loaded. The bar is full at an amount of 0.5; above that
// it starts again. The last two arguments are not used.
extern "C" void CatapultBar__Update(float amount, int player, float, float) {
    CGameMgr* game = gGame;
    float shrink = 1.0f;
    if (game->IsTwoPlayerLevel(gWorld->GetLevel())) shrink = 2.0f;
    float top = 0.0f;
    if (player == 1) top = 240.0f;
    if (lbl_804050E8 || !CAvatar__IsControlEnabled((char*)gWorld->GetPlayer(player))) {
        HideBar(lbl_803BF7E8[player]);
        DrawBar(lbl_803BF7E8[player]);
        return;
    }
    ShowBar(lbl_803BF7E8[player]);
    if (lbl_803BF7E8[player].frame && lbl_803BF7E8[player].fill) {
        float y = top + 330.0f / shrink;
        lbl_803BF7E8[player].frame->SetPos(580.0f, y);
        if (amount > 0.5f) {
            float fill = (amount - 0.5f) * 2.0f;
            lbl_803BF7E8[player].fill->SetColor(1.0f, 1.0f, 1.0f, 1.0f);
            lbl_803BF7E8[player].fill->SetClipRect(0.0f, 0.0f, fill, 1.0f);
            lbl_803BF7E8[player].fill->SetScale(1.5f, 1.25f);
            lbl_803BF7E8[player].fill->SetPos(3.0f / shrink + 600.0f - 22.0f, y + 3.0f / shrink);
        } else {
            float fill = amount * 2.0f;
            lbl_803BF7E8[player].fill->SetColor(1.0f, 1.0f, 1.0f, 1.0f);
            lbl_803BF7E8[player].fill->SetClipRect(0.0f, 0.0f, fill, 1.0f);
            lbl_803BF7E8[player].fill->SetScale(1.5f, 1.25f);
            lbl_803BF7E8[player].fill->SetPos(3.0f / shrink + 600.0f - 22.0f, y + 3.0f / shrink - 1.0f);
        }
        DrawBar(lbl_803BF7E8[player]);
    }
}

// Makes the sprites of the catapult bar of a player that do not exist yet.
extern "C" void CatapultBar__Create(int player) {
    CGameMgr* game = gGame;
    float shrink = 1.0f;
    if (game->IsTwoPlayerLevel(gWorld->GetLevel())) shrink = 2.0f;
    float top = 0.0f;           // not used
    if (!lbl_803BF7E8[player].frame) {
        lbl_803BF7E8[player].frame = new MenuItem;
        lbl_803BF7E8[player].frame->Init(lbl_80404EA4, 0, 0, 1, 1);
        lbl_803BF7E8[player].frame->SetPivot(0.5f, 0.5f);
        lbl_803BF7E8[player].frame->SetPos(580.0f, 330.0f / shrink);
        lbl_803BF7E8[player].frame->SetLayer(0x1000);
        lbl_803BF7E8[player].frame->SetScale(1.5f, 1.25f);
        lbl_803BF7E8[player].frame->Rotate(-90.0f);
        lbl_803BF7E8[player].frame->Draw();
    }
    if (!lbl_803BF7E8[player].fill) {
        lbl_803BF7E8[player].fill = new MenuItem;
        lbl_803BF7E8[player].fill->Init(lbl_80404EA4, 1, 0, 1, 1);
        lbl_803BF7E8[player].fill->SetPivot(0.5f, 0.5f);
        lbl_803BF7E8[player].fill->SetPos(578.0f, 330.0f / shrink);
        lbl_803BF7E8[player].fill->SetLayer(0xE00);
        lbl_803BF7E8[player].fill->SetClipRect(1.0f, 0.0f, 1.0f, 1.0f);
        lbl_803BF7E8[player].fill->SetScale(1.5f, 1.25f);
        lbl_803BF7E8[player].fill->Rotate(-90.0f);
        lbl_803BF7E8[player].fill->Draw();
    }
}

// Deletes the catapult bar of a player.
extern "C" void CatapultBar__Destroy(int player) {
    HudBar& bar = lbl_803BF7E8[player];
    delete bar.frame;
    delete bar.fill;
    bar.frame = 0;
    bar.fill = 0;
}

// Deletes sprites that nothing makes any more.
extern "C" void fn_80051C00() {
    delete lbl_80404EB8;
    for (int i = 0; i < 7; i++) SAFE_DELETE(lbl_803C66E8[i]);
    lbl_80404EB8 = 0;
    if (lbl_80404EBC) {
        EffectHandle__Release(lbl_80404EBC);
        lbl_80404EBC = 0;
    }
}

// Makes the juju gauge of a player. Without enable, and in the Vine Climb, there is none.
extern "C" void JujuGauge__Create(int player, int enable) {
    if (enable && gWorld->setup->level != LEVEL_D_VINE) {
        for (int i = 0; i < 2; i++) {
            lbl_803C6B10[player].sprites[i] = new MenuItem;
            lbl_803C6B10[player].sprites[i]->Init(lbl_80404EA0, lbl_80404ECC[i], 0, 1, 1);
            lbl_803C6B10[player].sprites[i]->SetPivot(0.5f, 0.5f);
            lbl_803C6B10[player].sprites[i]->SetColor(1.0f, 1.0f, 1.0f, 0.7f);
            lbl_803C6B10[player].sprites[i]->SetScale(0.7f, 0.7f);
            lbl_803C6B10[player].sprites[i]->EnableShadow();
            lbl_803C6B10[player].sprites[i]->SetLayer(0x1100 + i * 0x100);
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
            lbl_803C6B10[player].sprites[i]->SetPos(x, y);
            lbl_803C6B10[player].sprites[i]->Draw();
            lbl_803C6B10[player].width = lbl_803C6B10[player].sprites[i]->GetHeight();
        }
        lbl_803C6B10[player].used = 1;
        lbl_803C6B10[player].on = 1;
        lbl_803C6B10[player].blinkTime = 0.0f;
        lbl_803C6B10[player].hidden = 1;
        if (lbl_80404F00) {
            lbl_803C6B10[player].active = 1;
            JujuGauge__SetHidden(player, 1);
        }
    } else {
        lbl_803C6B10[player].used = 0;
        lbl_803C6B10[player].on = 0;
    }
}

// Deletes the juju gauge of a player.
extern "C" void JujuGauge__Destroy(int player) {
    if (lbl_803C6B10[player].used) {
        for (int i = 0; i < 2; i++) SAFE_DELETE(lbl_803C6B10[player].sprites[i]);
        lbl_803C6B10[player].used = 0;
        lbl_803C6B10[player].on = 0;
    }
}

// Switches the juju gauge of a player on or off. While it is off, JujuGauge__SetHidden leaves it alone.
extern "C" void JujuGauge__SetEnabled(int player, int on) {
    if (lbl_803C6B10[player].used) {
        lbl_803C6B10[player].on = 1;
        JujuGauge__SetHidden(player, on == 0);
        lbl_803C6B10[player].on = on;
    }
}

// Updates the juju gauge of a player; amount is 0 to 1. Below a quarter it blinks with a sound if warn is set, faster
// the less is left.
extern "C" void JujuGauge__Update(int player, int warn, float amount) {
    if (!lbl_803C6B10[player].on) return;
    if (lbl_803C6B10[player].active) {
        int loading = lbl_80404F00;
        if (!loading) {
            JujuGauge__SetHidden(player, 0);
            lbl_803C6B10[player].active = loading;
        }
    }
    if (gGame->cutscenePlayer->bits.running) {
        JujuGauge__SetHidden(player, 1);
        return;
    }
    if (amount == 0.0f) {
        lbl_803C6B10[player].sprites[0]->SetImage(lbl_80404ECC[0], 0, 1, 1);
        lbl_803C6B10[player].sprites[1]->SetClipRect(0.0f, 1.0f, 1.0f, 1.0f);
    } else {
        lbl_803C6B10[player].sprites[0]->SetImage(lbl_80404ECC[0], 0, 1, 1);
        lbl_803C6B10[player].sprites[1]->SetClipRect(0.0f, 1.0f - amount, 1.0f, 1.0f);
        lbl_803C6B10[player].sprites[1]->Draw();
    }
    if (lbl_803C6B10[player].active) return;
    lbl_803C6B10[player].blinkTime += gTime.dt;
    if (amount < 0.25f && warn) {
        if (lbl_803C6B10[player].blinkTime > Max(amount * 5.0f, 0.1f)) {
            JujuGauge__SetHidden(player, lbl_803C6B10[player].hidden);
            lbl_803C6B10[player].blinkTime = 0.0f;
            if (lbl_803C6B10[player].hidden) Sfx__Play2D("low_mana_warning_on", 1.0f, 0, 0.0f);
            else Sfx__Play2D("low_mana_warning_off", 1.0f, 0, 0.0f);
        }
    } else {
        JujuGauge__SetHidden(player, 0);
    }
}

// Does nothing. The debug overlay calls it when it is switched on (0, 1) and off (0, 0).
extern "C" void fn_80052418(int, int) {}

// Hides or shows the juju gauge of a player. HudGauge::hidden is the other way round: 1 while it can be seen.
extern "C" void JujuGauge__SetHidden(int player, int hide) {
    if (!lbl_803C6B10[player].on) return;
    for (int i = 0; i < 2; i++) {
        if (hide) {
            lbl_803C6B10[player].sprites[i]->HideSelf();
            lbl_803C6B10[player].sprites[i]->SetScale(0.0f, 0.0f);
            lbl_803C6B10[player].hidden = 0;
        } else {
            lbl_803C6B10[player].sprites[i]->ShowSelf();
            lbl_803C6B10[player].sprites[i]->SetScale(1.0f, 1.0f);
            lbl_803C6B10[player].hidden = 1;
        }
        lbl_803C6B10[player].sprites[i]->Draw();
    }
}

// Makes the icon of the animal guise, which is shown while there is enough juju for its attack.
extern "C" void GuiseIcon__Create(int create, CAvatar* avatar) {
    if (create) {
        HudExtraGauge* gauge = &lbl_803C6B58;
        gauge->sprite = new MenuItem;
        switch (gGame->guise) {
        default:
            lbl_803C6B58.sprite->Init(lbl_80404EA0, kImageEagle, 0, 1, 1);
            lbl_803C6B58.maxValue = avatar->tuning.SpiritEagleAttackCost;
            break;
        case kGuiseCat:
            lbl_803C6B58.sprite->Init(lbl_80404EA0, kImageCat, 0, 1, 1);
            gauge->maxValue = avatar->tuning.SpiritJaguarAttackCost;
            break;
        case kGuiseDragon:
            lbl_803C6B58.sprite->Init(lbl_80404EA0, kImageDragon, 0, 1, 1);
            gauge->maxValue = 600.0f;
            break;
        case kGuisePiranha:
            lbl_803C6B58.sprite->Init(lbl_80404EA0, kImagePiranha, 0, 1, 1);
            gauge->maxValue = 600.0f;
            break;
        }
        lbl_803C6B58.sprite->SetPivot(0.5f, 0.5f);
        lbl_803C6B58.sprite->SetColor(1.0f, 1.0f, 1.0f, 0.7f);
        lbl_803C6B58.sprite->SetScale(1.0f, 1.0f);
        lbl_803C6B58.sprite->EnableShadow();
        lbl_803C6B58.sprite->SetLayer(0x1E00);
        lbl_803C6B58.sprite->SetPos(GetScreenWidthF() * 0.156f, GetScreenHeightF() * 0.12f);
        lbl_803C6B58.sprite->Draw();
        float height = lbl_803C6B58.sprite->GetHeight();
        lbl_803C6B58.shown = 1;
        lbl_803C6B58.width = height;
        lbl_803C6B58.hidden = 1;
        if (lbl_80404F00 && gGame->guise) GuiseIcon__SetHidden(1);
    } else {
        lbl_803C6B58.shown = create;
    }
}

// Deletes the icon of the guise.
extern "C" void GuiseIcon__Destroy() {
    if (lbl_803C6B58.shown && lbl_803C6B58.sprite) {
        delete lbl_803C6B58.sprite;
        lbl_803C6B58.sprite = 0;
    }
    lbl_803C6B58.shown = 0;
}

// Updates the icon of the guise for an amount of juju.
extern "C" void GuiseIcon__Update(float juju) {
    HudExtraGauge* gauge = &lbl_803C6B58;
    if (!gauge->shown) return;
    if (gGame->guise) GuiseIcon__SetHidden(0);
    if ((gGame->cutscenePlayer->bits.running) || lbl_80404F00) {
        if (gGame->guise) {
            gauge->unk_0C = 0;
            GuiseIcon__SetHidden(1);
        }
        return;
    }
    if (!(gauge->maxValue > juju)) {
        switch (gGame->guise) {
        default: lbl_803C6B58.sprite->SetImage(kImageEagle, 0, 1, 1); break;
        case kGuiseCat: lbl_803C6B58.sprite->SetImage(kImageCat, 0, 1, 1); break;
        case kGuiseDragon: lbl_803C6B58.sprite->SetImage(kImageDragon, 0, 1, 1); break;
        case kGuisePiranha: lbl_803C6B58.sprite->SetImage(kImagePiranha, 0, 1, 1); break;
        }
        if (gGame->guise) lbl_803C6B58.sprite->Show();
    } else {
        if (gGame->guise) lbl_803C6B58.sprite->Hide();
    }
    lbl_803C6B58.sprite->Draw();
}

// Hides or shows the icon of the guise. HudExtraGauge::hidden is 1 while it can be seen.
extern "C" void GuiseIcon__SetHidden(int hide) {
    HudExtraGauge* gauge = &lbl_803C6B58;
    if (!gauge->shown) return;
    if (hide) {
        lbl_803C6B58.sprite->HideSelf();
        lbl_803C6B58.sprite->SetScale(0.0f, 0.0f);
        gauge->hidden = 0;
    } else {
        lbl_803C6B58.sprite->ShowSelf();
        lbl_803C6B58.sprite->SetScale(1.0f, 1.0f);
        gauge->hidden = 1;
    }
    lbl_803C6B58.sprite->Draw();
}
