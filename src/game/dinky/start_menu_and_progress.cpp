// Parts of the display of the Dinky games: the progress bar, the menu before a game and the border of a split screen.
#include "game/functions.h"
#include "math/vec.h"
#include "game/effect.h"
#include "game/level.h"
#include "game/dinky_hud.h"
#include "game/world.h"

enum {
    kDinkyQuadGroup = 0x8000,
    kDinkyQuadFlags = kQuadWhite | kQuadTintAlpha
};

// Place of the label of a button on the picture of the controller, from the middle of the screen.
struct DinkyMenuPlace {
    S32 x, y;
    F32 pivotX, pivotY;
};
SIZE_CHECK(DinkyMenuPlace, 0x10);

extern "C" {
// Texture databases. The first two are both worlds\d_phnx\meters.dbl.
extern GP(void) gProgressMeterTextures;                    // for DinkyProgressMeters
extern GP(void) gSplitScreenBorderTextures;                    // for DinkySplitScreenBorder
extern void* gControllerTextures;                  // fluff\gcCtrl_*.dbl, a picture of the controller for the game of the level
extern void* gDinkyMenuTextures;                  // fluff\dinkymenus_GCN.dbl, the background and the two power ups
extern DinkyMenuPlace gDinkyMenuPlaces[13];
extern DinkyMenu gDinkyMenus[26];          // by menu number
extern DinkyMenu* gDinkyMenu;             // the one on the screen
}

static inline int IsSplitSideBySide() { return (gLevels[gWorld->setup->level].flags & LEVEL_SPLIT_SIDE_BY_SIDE) != 0; }

DinkyProgressMeters::DinkyProgressMeters() {
    markers[0].x = 0.0f;
    markers[0].y = 208.0f / 448.0f;
    markers[0].width = 0.03125f;
    markers[0].height = 0.03125f;
    markers[0].quad = 0;
    markers[1] = markers[0];
    markers[1].y = 0.5f;
    bar.x = 0.0f;
    bar.y = 0.495f;                         // of its middle
    bar.width = 1.0f;
    bar.height = 0.12f;
    bar.quad = 0;
    caps[0].x = 0.0f;
    caps[0].y = 216.0f / 448.0f;
    caps[0].width = 0.03125f;
    caps[0].height = 0.03125f;
    caps[0].quad = 0;
    caps[1].x = 0.96875f;
    caps[1].y = 216.0f / 448.0f;
    caps[1].width = 0.03125f;
    caps[1].height = 0.03125f;
    caps[1].quad = 0;
    Vec3f corners[4];
    Vec2f uvs[4];
    EffectHandle__SelectTextureSet((int)gProgressMeterTextures);
    uvs[0].Set(0.0f, 0.0f);
    uvs[1].Set(1.0f, 0.0f);
    uvs[2].Set(1.0f, 1.0f);
    uvs[3].Set(0.0f, 1.0f);
    {
        float left = caps[0].x, top = caps[0].y;
        corners[0].Set(left, top, 0.0f);
        corners[1].Set(left + caps[0].width, top, 0.0f);
        corners[2].Set(left + caps[0].width, top + caps[0].height, 0.0f);
        corners[3].Set(left, top + caps[0].height, 0.0f);
        caps[0].quad = (EffectHandle*)EffectHandle__Create(0x12, kDinkyQuadGroup, 0x2002, kDinkyQuadFlags, corners, uvs, 0, -1);
        EffectHandle__SetAlpha((int)caps[0].quad, 0);
    }
    {
        float left = caps[1].x, top = caps[1].y;
        corners[0].Set(left, top, 0.0f);
        corners[1].Set(left + caps[1].width, top, 0.0f);
        corners[2].Set(left + caps[1].width, top + caps[1].height, 0.0f);
        corners[3].Set(left, top + caps[1].height, 0.0f);
        caps[1].quad = (EffectHandle*)EffectHandle__Create(0x13, kDinkyQuadGroup, 0x2002, kDinkyQuadFlags, corners, uvs, 0, -1);
        EffectHandle__SetAlpha((int)caps[1].quad, 0);
    }
    for (int i = 0; i < 2; i++) {
        int portrait = DinkMeters__GetPortraitImage(i);
        float left = markers[i].x, top = markers[i].y;
        corners[0].Set(left, top, 0.0f);
        corners[1].Set(left + markers[i].width, top, 0.0f);
        corners[2].Set(left + markers[i].width, top + markers[i].height, 0.0f);
        corners[3].Set(left, top + markers[i].height, 0.0f);
        markers[i].quad = (EffectHandle*)EffectHandle__Create(portrait, kDinkyQuadGroup, 0x2002, kDinkyQuadFlags, corners, uvs, 0, -1);
        EffectHandle__SetAlpha((int)markers[i].quad, 0);
    }
    float half = bar.height * 0.5f;
    float left = bar.x, top = bar.y - half;
    float right = left + bar.width, bottom = bar.y + half;
    corners[0].Set(left, top, 0.0f);
    corners[1].Set(right, top, 0.0f);
    corners[2].Set(right, bottom, 0.0f);
    corners[3].Set(left, bottom, 0.0f);
    bar.quad = (EffectHandle*)EffectHandle__Create(0x15, kDinkyQuadGroup, 0x2001, kDinkyQuadFlags, corners, uvs, 0, -1);
    EffectHandle__SetAlpha((int)bar.quad, 0);
    progress[0] = 0.0f;
    progress[1] = 0.0f;
}

DinkyProgressMeters::~DinkyProgressMeters() {
    for (int i = 0; i < 2; i++) {
        EffectHandle__Release((int)markers[i].quad);
        markers[i].quad = 0;
    }
    EffectHandle__Release((int)caps[0].quad);
    caps[0].quad = 0;
    EffectHandle__Release((int)bar.quad);
    bar.quad = 0;
    EffectHandle__Release((int)caps[1].quad);
    caps[1].quad = 0;
}

static inline void SetAlpha(DinkyProgressMeters* meters, int alpha) {
    EffectHandle__SetAlpha((int)meters->markers[0].quad, alpha);
    EffectHandle__SetAlpha((int)meters->markers[1].quad, alpha);
    EffectHandle__SetAlpha((int)meters->bar.quad, alpha);
    EffectHandle__SetAlpha((int)meters->caps[0].quad, alpha);
    EffectHandle__SetAlpha((int)meters->caps[1].quad, alpha);
}

// Moves the portraits of the players along the bar. The meters are hidden while a modal element is up.
void DinkyProgressMeters::Update() {
    Vec3f* corners;
    for (int i = 0; i < 2; i++) {
        EffectHandle__GetInfo((int)markers[i].quad, 0, &corners, 0, 0);
        float left = progress[i] * 0.984375f;
        corners[0].x = left;
        corners[1].x = left + markers[i].width;
        corners[2].x = left + markers[i].width;
        corners[3].x = left;
    }
    if (gDinkyModalShown) SetAlpha(this, 0);
    else SetAlpha(this, 0xFF);
}

// Place of the label of every entry of a menu.
DinkyMenuPlace gDinkyMenuPlaces[13] = {
    { 0, 0, 0.5f, 0.5f },
    { -213, 30, 1.0f, 0.5f },
    { 0, 0, 0.5f, 0.5f },
    { 0, 0, 0.5f, 0.5f },
    { 0, 0, 0.5f, 0.5f },
    { 141, 121, 0.0f, 0.0f },
    { 197, -87, 0.0f, 0.5f },
    { 211, -38, 0.0f, 0.5f },
    { 203, 57, 0.0f, 0.5f },
    { -13, -181, 0.0f, 1.0f },
    { 0, 0, 0.5f, 0.5f },
    { -189, -167, 0.5f, 1.0f },
    { 182, -147, 0.0f, 1.0f },
};

// Texts of the menus. The entries are the buttons of the controller, in the order of gDinkyMenuPlaces.
DinkyMenu gDinkyMenus[26] = {
    { { { 0 } } },
    { { { 0 } } },
    { { { 0 } } },
    {   // 3
        { { 0 }, { 1, "Turn/\nMove" }, { 0 }, { 0 }, { 0 }, { 1, "Attack" }, { 1, "Grenade" }, { 0 }, { 1, "Jump" }, { 0 }, { 0 },
          { 1, "Mana Boost" }, { 0 } },
        "Win at Least 5 Rounds"
    },
    {   // 4
        { { 0 }, { 1, "Turn/\nMove" }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 1, "Jump" }, { 0 }, { 0 }, { 1, "Mana Boost" }, { 0 } },
        0, "Avoid the Darts!", "Activate Extra Dart Pads", "Deactivate Dart Pads"
    },
    {   // 5
        { { 0 }, { 1, "Turn/\nMove" }, { 0 }, { 0 }, { 0 }, { 1, "Attack" }, { 1, "Throw/\nRanged" }, { 0 }, { 1, "Jump" }, { 0 }, { 0 },
          { 1, "Mana Boost" }, { 0 } },
        "Collect 30 feathers in 45 Seconds", "Collect more feathers than your opponent", "Temporary Feather Magnet", "Lose Feathers"
    },
    {   // 6
        { { 0 }, { 1, "Turn/\nMove" }, { 0 }, { 0 }, { 0 }, { 1, "Tongue Grab" }, { 0 }, { 0 }, { 1, "Jump" }, { 0 }, { 0 }, { 0 }, { 0 } },
        "Finish course in 60 seconds", "Be the first player to finish the course"
    },
    {   // 7
        { { 0 }, { 1, "Turn/\nMove" }, { 0 }, { 0 }, { 0 }, { 1, "Attack" }, { 0 }, { 0 }, { 1, "Jump" }, { 0 }, { 0 }, { 1, "Mana Boost" },
          { 0 } },
        "Throw magic orbs to defeat Pins and Needles", "Throw magic orbs to defeat your opponent", "Shrink Your Head", "Grow Your Head"
    },
    {   // 8
        { { 0 }, { 1, "Turn/\nSpeed Up/\nSlow\nDown" }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 1, "Duck" }, { 1, "Jump" }, { 0 }, { 0 },
          { 0 }, { 0 } },
        0, "Finish the course before your opponent"
    },
    {   // 9
        { { 0 }, { 1, "Turn/\nSpeed Up/\nSlow\nDown" }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 1, "Duck" }, { 1, "Jump" }, { 0 }, { 0 },
          { 0 }, { 0 } },
        "Don\222t let your barrel break\nbefore finishing the course"
    },
    {   // 10
        { { 0 }, { 1, "Turn/\nMove" }, { 0 }, { 0 }, { 0 }, { 1, "Attack" }, { 1, "Throw/\nRanged" }, { 0 }, { 1, "Jump" }, { 0 }, { 0 },
          { 1, "Mana Boost" }, { 0 } },
        "Save orange mummies, help green mummies fall\nScore 1500 pts in 90 sec\ngreen 100 orange -50",
        "Keep the most mummies on the platform", "Start Opposing Mummies on Fire", "Start Your Mummies on Fire"
    },
    {   // 11
        { { 0 }, { 1, "Turn/\nMove" }, { 0 }, { 0 }, { 0 }, { 1, "Attack" }, { 1, "Brake" }, { 0 }, { 1, "Jump" }, { 0 }, { 0 }, { 0 },
          { 0 } },
        "Use power ups to defeat Pins and Needles", "Use power ups to defeat your opponent", "Regain Health", "Lose Magic Blasts"
    },
    {   // 12
        { { 0 }, { 1, "Turn/\nPitch\nin Air" }, { 1, 0 }, { 0 }, { 0 }, { 1, "Launch Stone" }, { 0 }, { 1, "Brake/\nBack up" },
          { 1, "Gas" }, { 0 }, { 0 }, { 1, "Mana Boost" }, { 0 } },
        0, "Be the first player to complete 5 laps", "Replenish Mana", "Lose Mana"
    },
    {   // 13
        { { 0 }, { 1, "Turn/Aim" }, { 0 }, { 0 }, { 0 }, { 1, "Shoot" }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 } },
        "Launch chickens at targets\nto score 20000 points in 1 minute", "Launch chickens at targets\nto score the most points in 1 minute",
        "Big Points!!", "Lose Points!!"
    },
    {   // 14
        { { 0 }, { 1, "Turn/\nBrake" }, { 0 }, { 0 }, { 0 }, { 1, "Grab" }, { 1, "Grind" }, { 0 }, { 1, "Jump" },
          { 1, "Drift Right In Air" }, { 0 }, { 1, "Drift Left In Air" }, { 1, "Turbo" } },
        "Finish the course within 2 minutes 30 seconds", "Finish the course before your opponent"
    },
    {   // 15
        { { 0 }, { 1, "Turn/\nMove" }, { 0 }, { 0 }, { 0 }, { 1, "Attack" }, { 1, "Throw/\nRanged" }, { 0 }, { 1, "Jump" }, { 0 }, { 0 },
          { 1, "Mana Boost" }, { 0 } },
        0, "Send the most chickens over the net", "Add Chicken on Opponent's Side", "Add Chicken on Your Side"
    },
    {   // 16
        { { 0 }, { 1, "Turn/\nBrake" }, { 0 }, { 0 }, { 0 }, { 1, "Grab" }, { 1, "Grind" }, { 0 }, { 1, "Jump" },
          { 1, "Drift Right In Air" }, { 0 }, { 1, "Drift Left In Air" }, { 1, "Turbo" } },
        "Land tricks to score 50000 points\nin 2 minutes 30 seconds", "Land tricks to score the most points\nin 2 minutes 30 seconds"
    },
    {   // 17
        { { 0 }, { 1, "Turn/\nBrake" }, { 0 }, { 0 }, { 0 }, { 1, "Grab" }, { 1, "Grind" }, { 0 }, { 1, "Jump" },
          { 1, "Drift Right In Air" }, { 0 }, { 1, "Drift Left In Air" }, { 1, "Turbo" } },
        "Land enough jumps to be airborne\nfor at least 1 minute", "Land enough jumps to be airborne\nlonger than your opponent"
    },
    {   // 18
        { { 0 }, { 1, "Turn/Aim" }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 1, "Launch\nFlea" }, { 0 }, { 0 }, { 0 }, { 0 } },
        "Bite Skunks to score at least\n50000 points in 1 minute\nRed 5000  Green 7500  Blue 10000\nYellow 20000  Purple -10000"
    },
    {   // 19
        { { 0 }, { 1, "Turn/\nPitch\nin Air" }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 1, "Jump/\nGlide" }, { 0 }, { 0 }, { 0 },
          { 0 } },
        "Use the squirrel glide to reach the exit", 0, "Gain Mana", "Lose Mana"
    },
    {   // 20
        { { 0 }, { 1, "Turn" }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 1, "Jump" }, { 0 }, { 0 }, { 0 }, { 0 } },
        0, "Collect the most feathers", "More Barrels Fall on Your Opponent", "More Barrels Fall on You"
    },
    {   // 21
        { { 0 }, { 1, "Turn/\nPitch\nin Air" }, { 0 }, { 0 }, { 0 }, { 1, "Launch Stone" }, { 0 }, { 1, "Brake/\nBack up" }, { 1, "Gas" },
          { 0 }, { 0 }, { 1, "Mana Boost" }, { 0 } },
    },
    {   // 22
        { { 0 }, { 1, "Turn/\nSpeed Up/\nSlow\nDown" }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 1, "Duck" }, { 1, "Jump" }, { 0 }, { 0 },
          { 0 }, { 0 } },
    },
    {   // 23
        { { 0 }, { 1, "Turn/\nSpeed Up/\nSlow\nDown" }, { 0 }, { 0 }, { 0 }, { 1, "Attack" }, { 0 }, { 1, "Roll" }, { 1, "Jump" }, { 0 },
          { 0 }, { 0 }, { 0 } },
    },
    {   // 24
        { { 0 }, { 1, "Turn/\nSpeed Up/\nSlow\nDown" }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 1, "Roll" }, { 1, "Jump" }, { 0 }, { 0 },
          { 1, "Juju hover" }, { 0 } },
    },
    {   // 25
        { { 0 }, { 1, "Move\nLeft\nRight" }, { 0 }, { 0 }, { 0 }, { 1, "Catch\nBlue\nMagic" }, { 1, "Throw" }, { 1, "Catch\nBlue\nMagic" },
          { 0 }, { 0 }, { 0 }, { 0 }, { 0 } },
    },
};

DinkyMenu* gDinkyMenu = 0;

extern "C" {

// Image of the controller in the database of the level, always the first.
int DinkyMenu__GetControllerImage() {
    switch (gWorld->setup->level) {
    case LEVEL_ST1RR1: return 0;
    case LEVEL_ST1RR2: return 0;
    case LEVEL_ST1N4: return 0;
    case LEVEL_ST2RR3: return 0;
    case LEVEL_FINAL: return 0;
    case LEVEL_D_PHNX: return 0;
    case LEVEL_D_SNOW:
    case LEVEL_D_SANDAIR:
    case LEVEL_D_SNOWTRICK: return 0;
    case LEVEL_D_VINE: return 0;
    case LEVEL_D_DART: return 0;
    case LEVEL_D_MUMMY: return 0;
    case LEVEL_D_HEAD: return 0;
    case LEVEL_D_FRENZY: return 0;
    case LEVEL_D_SKEE: return 0;
    case LEVEL_D_FROGGER: return 0;
    case LEVEL_D_TENNIS:
    case LEVEL_D_ARENA: return 0;
    case LEVEL_D_PULT: return 0;
    case LEVEL_D_KUALIFIER:
    case LEVEL_D_KRASHKOURSE: return 0;
    case LEVEL_D_GLIDE:
    case LEVEL_D_FLEA: return 0;
    default: return 0;
    }
}

// Shows the next page of a menu: first the goal of the game and what its good and bad power ups do, then the controller
// with the use of every button. Returns 0 when the controller is on the screen already.
int DinkyMenu__ShowNextPage(int number) {
    gDinkyMenu = &gDinkyMenus[number];
    if (!gDinkyMenu->back) {
        gDinkyMenu->back = new MenuItem;
        gDinkyMenu->back->Init(gDinkyMenuTextures, 0, 0, 1, 1);
        gDinkyMenu->back->SetPivot(0.5f, 0.5f);
        gDinkyMenu->back->SetPos(GetScreenWidthF() * 0.5f, GetScreenHeightF() * 0.5f);
        gDinkyMenu->back->SetLayer(0x1500);
        gDinkyMenu->back->SetScale(40.0f, 30.0f);
        gDinkyMenu->back->Draw();
        if (gDinkyMenu->line1) {
            gDinkyMenu->icon1 = new MenuItem;
            gDinkyMenu->icon1->Init(gDinkyMenuTextures, 1, 0, 1, 1);
            gDinkyMenu->icon1->SetPivot(0.5f, 0.5f);
            gDinkyMenu->icon1->SetPos(100.0f, 360.0f);
            gDinkyMenu->icon1->SetLayer(0x3000);
            gDinkyMenu->icon1->SetScale(1.0f, 1.0f);
            gDinkyMenu->icon1->Draw();
            gDinkyMenu->text1 = new TextItem;
            gDinkyMenu->text1->SetColorRGBA8(0xD9, 0xAA, 0x6D, 0xFF);
            gDinkyMenu->text1->SetScale(0.9f, 0.9f);
            gDinkyMenu->text1->SetPivot(0.0f, 0.5f);
            gDinkyMenu->text1->SetPos(125.0f, 360.0f);
            gDinkyMenu->text1->SetLayer(0x3000);
            gDinkyMenu->text1->SetJustify(0.0f);
            gDinkyMenu->text1->SetText(gDinkyMenu->line1);
            gDinkyMenu->text1->Draw();
        }
        if (gDinkyMenu->line2) {
            gDinkyMenu->icon2 = new MenuItem;
            gDinkyMenu->icon2->Init(gDinkyMenuTextures, 2, 0, 1, 1);
            gDinkyMenu->icon2->SetPivot(0.5f, 0.5f);
            gDinkyMenu->icon2->SetPos(100.0f, 400.0f);
            gDinkyMenu->icon2->SetLayer(0x3000);
            gDinkyMenu->icon2->SetScale(1.0f, 1.0f);
            gDinkyMenu->icon2->Draw();
            gDinkyMenu->text2 = new TextItem;
            gDinkyMenu->text2->SetColorRGBA8(0xD9, 0xAA, 0x6D, 0xFF);
            gDinkyMenu->text2->SetScale(0.9f, 0.9f);
            gDinkyMenu->text2->SetPivot(0.0f, 0.5f);
            gDinkyMenu->text2->SetPos(125.0f, 400.0f);
            gDinkyMenu->text2->SetLayer(0x3000);
            gDinkyMenu->text2->SetJustify(0.0f);
            gDinkyMenu->text2->SetText(gDinkyMenu->line2);
            gDinkyMenu->text2->Draw();
        }
        // hint is the goal for one player, hint2 the one against an opponent.
        if (gDinkyMenu->hint && gWorld->setup->numPlayers == 1) {
            gDinkyMenu->hintText = new TextItem;
            gDinkyMenu->hintText->SetColorRGBA8(0xD9, 0xAA, 0x6D, 0xFF);
            gDinkyMenu->hintText->SetScale(1.0f, 1.0f);
            gDinkyMenu->hintText->SetPivot(0.5f, 0.5f);
            gDinkyMenu->hintText->SetPos(GetScreenWidthF() * 0.5f, GetScreenHeightF() * 0.41666666f);
            gDinkyMenu->hintText->SetLayer(0x3000);
            gDinkyMenu->hintText->SetJustify(0.5f);
            gDinkyMenu->hintText->SetText(gDinkyMenu->hint);
            gDinkyMenu->hintText->Draw();
            return 1;
        }
        if (gDinkyMenu->hint2) {
            gDinkyMenu->hintText = new TextItem;
            gDinkyMenu->hintText->SetColorRGBA8(0xD9, 0xAA, 0x6D, 0xFF);
            gDinkyMenu->hintText->SetScale(1.0f, 1.0f);
            gDinkyMenu->hintText->SetPivot(0.5f, 0.5f);
            gDinkyMenu->hintText->SetPos(GetScreenWidthF() * 0.5f, GetScreenHeightF() * 0.41666666f);
            gDinkyMenu->hintText->SetLayer(0x3000);
            gDinkyMenu->hintText->SetJustify(0.5f);
            gDinkyMenu->hintText->SetText(gDinkyMenu->hint2);
            gDinkyMenu->hintText->Draw();
            return 1;
        }
    }
    if (gDinkyMenu->hintText) {
        delete gDinkyMenu->hintText;
        gDinkyMenu->hintText = 0;
    }
    if (gDinkyMenu->icon1) {
        delete gDinkyMenu->icon1;
        gDinkyMenu->icon1 = 0;
        delete gDinkyMenu->text1;
    }
    if (gDinkyMenu->icon2) {
        delete gDinkyMenu->icon2;
        gDinkyMenu->icon2 = 0;
        delete gDinkyMenu->text2;
    }
    if (gDinkyMenu->controller) return 0;
    gDinkyMenu->controller = new MenuItem;
    gDinkyMenu->controller->Init(gControllerTextures, DinkyMenu__GetControllerImage(), 0, 1, 1);
    gDinkyMenu->controller->SetPivot(0.5f, 0.5f);
    gDinkyMenu->controller->SetPos(GetScreenWidthF() * 0.5f, GetScreenHeightF() * 0.5f);
    gDinkyMenu->controller->SetLayer(0x2000);
    gDinkyMenu->controller->SetScale(1.6f, 1.6f);
    gDinkyMenu->controller->Draw();
    for (int i = 0; i < 13; i++) {
        if (gDinkyMenu->entries[i].used) {
            gDinkyMenu->entries[i].item = new TextItem;
            gDinkyMenu->entries[i].item->SetColorRGBA8(0xD9, 0xAA, 0x6D, 0xFF);
            gDinkyMenu->entries[i].item->SetScale(0.75f, 0.75f);
            gDinkyMenu->entries[i].item->SetPivot(gDinkyMenuPlaces[i].pivotX, gDinkyMenuPlaces[i].pivotY);
            gDinkyMenu->entries[i].item->SetPos(GetScreenWidthF() * 0.5f + gDinkyMenuPlaces[i].x, GetScreenHeightF() * 0.5f + gDinkyMenuPlaces[i].y);
            gDinkyMenu->entries[i].item->SetLayer(0x3000);
            gDinkyMenu->entries[i].item->SetJustify(1.0f);
            gDinkyMenu->entries[i].item->SetText(gDinkyMenu->entries[i].text);
            gDinkyMenu->entries[i].item->Draw();
            if (gDinkyMenu->entries[i].text && strcmp(gDinkyMenu->entries[i].text, "Juju hover") == 0) {
                gDinkyMenu->entries[i].item->SetPivot(0.0f, gDinkyMenuPlaces[i].pivotY);
                gDinkyMenu->entries[i].item->SetPos(GetScreenWidthF() * 0.5f + (gDinkyMenuPlaces[i].x + 5.0f), GetScreenHeightF() * 0.5f + gDinkyMenuPlaces[i].y);
            }
        }
    }
    return 1;
}

// Removes the menu. The pointers to text1 and text2 are not cleared.
void DinkyMenu__Close() {
    if (gDinkyMenu->back) {
        delete gDinkyMenu->back;
        gDinkyMenu->back = 0;
    }
    if (gDinkyMenu->controller) {
        delete gDinkyMenu->controller;
        gDinkyMenu->controller = 0;
    }
    if (gDinkyMenu->hintText) {
        delete gDinkyMenu->hintText;
        gDinkyMenu->hintText = 0;
    }
    if (gDinkyMenu->icon1) {
        delete gDinkyMenu->icon1;
        gDinkyMenu->icon1 = 0;
        delete gDinkyMenu->text1;
    }
    if (gDinkyMenu->icon2) {
        delete gDinkyMenu->icon2;
        gDinkyMenu->icon2 = 0;
        delete gDinkyMenu->text2;
    }
    for (int i = 0; i < 13; i++) {
        if (gDinkyMenu->entries[i].used) {
            delete gDinkyMenu->entries[i].item;
            gDinkyMenu->entries[i].item = 0;
        }
    }
    gDinkyMenu = 0;
}

int DinkyMenu__IsOpen() { return gDinkyMenu != 0; }

}

// The border lies between the two views: upright when they are side by side, otherwise level. It starts hidden.
DinkySplitScreenBorder::DinkySplitScreenBorder() {
    Vec3f corners[4];
    Vec2f uvs[4];
    if (IsSplitSideBySide()) {
        bar.quad = 0;
        float middle = 0.5f;
        float top = 0.0f;
        float width = 0.12f;
        float right = middle + width * 0.5f;
        float left = middle - width * 0.5f;
        float bottom = 1.0f;
        bar.height = 1.0f;
        corners[0].Set(right, top, 0.0f);
        corners[1].Set(right, bottom, 0.0f);
        corners[2].Set(left, bottom, 0.0f);
        corners[3].Set(left, top, 0.0f);
        bar.x = 0.5f;
        bar.y = 0.0f;
        bar.width = width;
    } else {
        float middle = 0.5f;
        float height = 0.12f;
        float bottom = middle + height * 0.5f;
        float top = middle - height * 0.5f;
        float left = 0.0f;
        float right = 1.0f;
        corners[0].Set(left, top, 0.0f);
        corners[1].Set(right, top, 0.0f);
        corners[2].Set(right, bottom, 0.0f);
        corners[3].Set(left, bottom, 0.0f);
        bar.quad = 0;
        bar.x = 0.0f;
        bar.y = 0.5f;
        bar.width = 1.0f;
        bar.height = height;
    }
    EffectHandle__SelectTextureSet((int)gSplitScreenBorderTextures);
    uvs[0].Set(0.0f, 0.0f);
    uvs[1].Set(1.0f, 0.0f);
    uvs[2].Set(1.0f, 1.0f);
    uvs[3].Set(0.0f, 1.0f);
    bar.quad = (EffectHandle*)EffectHandle__Create(0x15, kDinkyQuadGroup, 0x2001, kDinkyQuadFlags, corners, uvs, 0, -1);
    EffectHandle__SetAlpha((int)bar.quad, 0);
}

DinkySplitScreenBorder::~DinkySplitScreenBorder() {
    EffectHandle__Release((int)bar.quad);
    bar.quad = 0;
}

void DinkySplitScreenBorder::Update() {
    if (gDinkyModalShown) EffectHandle__SetAlpha((int)bar.quad, 0);
    else EffectHandle__SetAlpha((int)bar.quad, 0xFF);
}

void DinkySplitScreenBorder::Hide() { EffectHandle__SetAlpha((int)bar.quad, 0); }
