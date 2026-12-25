// Parts of the display of the Dinky games: the progress bar, the menu before a game and the border of a split screen.
#define OWNS_800F0B7C
#include "game/functions.h"
#include "math/vec.h"
#include "game/effect.h"
#include "game/level.h"
#include "game/menu.h"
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
extern S32 lbl_80406440;                    // for DinkyProgressMeters
extern S32 lbl_80406444;                    // for DinkySplitScreenBorder
extern void* lbl_80406424;                  // fluff\gcCtrl_*.dbl, a picture of the controller for the game of the level
extern void* lbl_80406428;                  // fluff\dinkymenus_GCN.dbl, the background and the two power ups
extern DinkyMenuPlace lbl_803A1518[13];
extern DinkyMenu lbl_803A15E8[26];          // by menu number
extern DinkyMenu* lbl_804050EC;             // the one on the screen

int DinkMeters__GetPortraitImage(int player);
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
    EffectHandle__SelectTextureSet(lbl_80406440);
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
        EffectHandle__SetAlpha(caps[0].quad, 0);
    }
    {
        float left = caps[1].x, top = caps[1].y;
        corners[0].Set(left, top, 0.0f);
        corners[1].Set(left + caps[1].width, top, 0.0f);
        corners[2].Set(left + caps[1].width, top + caps[1].height, 0.0f);
        corners[3].Set(left, top + caps[1].height, 0.0f);
        caps[1].quad = (EffectHandle*)EffectHandle__Create(0x13, kDinkyQuadGroup, 0x2002, kDinkyQuadFlags, corners, uvs, 0, -1);
        EffectHandle__SetAlpha(caps[1].quad, 0);
    }
    for (int i = 0; i < 2; i++) {
        int portrait = DinkMeters__GetPortraitImage(i);
        float left = markers[i].x, top = markers[i].y;
        corners[0].Set(left, top, 0.0f);
        corners[1].Set(left + markers[i].width, top, 0.0f);
        corners[2].Set(left + markers[i].width, top + markers[i].height, 0.0f);
        corners[3].Set(left, top + markers[i].height, 0.0f);
        markers[i].quad = (EffectHandle*)EffectHandle__Create(portrait, kDinkyQuadGroup, 0x2002, kDinkyQuadFlags, corners, uvs, 0, -1);
        EffectHandle__SetAlpha(markers[i].quad, 0);
    }
    float half = bar.height * 0.5f;
    float left = bar.x, top = bar.y - half;
    float right = left + bar.width, bottom = bar.y + half;
    corners[0].Set(left, top, 0.0f);
    corners[1].Set(right, top, 0.0f);
    corners[2].Set(right, bottom, 0.0f);
    corners[3].Set(left, bottom, 0.0f);
    bar.quad = (EffectHandle*)EffectHandle__Create(0x15, kDinkyQuadGroup, 0x2001, kDinkyQuadFlags, corners, uvs, 0, -1);
    EffectHandle__SetAlpha(bar.quad, 0);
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
    EffectHandle__SetAlpha(meters->markers[0].quad, alpha);
    EffectHandle__SetAlpha(meters->markers[1].quad, alpha);
    EffectHandle__SetAlpha(meters->bar.quad, alpha);
    EffectHandle__SetAlpha(meters->caps[0].quad, alpha);
    EffectHandle__SetAlpha(meters->caps[1].quad, alpha);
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
    if (lbl_804050E8) SetAlpha(this, 0);
    else SetAlpha(this, 0xFF);
}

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
    lbl_804050EC = &lbl_803A15E8[number];
    if (!lbl_804050EC->back) {
        lbl_804050EC->back = new MenuItem;
        lbl_804050EC->back->Init(lbl_80406428, 0, 0, 1, 1);
        lbl_804050EC->back->SetPivot(0.5f, 0.5f);
        lbl_804050EC->back->SetPos(GetScreenWidthF() * 0.5f, GetScreenHeightF() * 0.5f);
        lbl_804050EC->back->SetLayer(0x1500);
        lbl_804050EC->back->SetScale(40.0f, 30.0f);
        lbl_804050EC->back->Draw();
        if (lbl_804050EC->line1) {
            lbl_804050EC->icon1 = new MenuItem;
            lbl_804050EC->icon1->Init(lbl_80406428, 1, 0, 1, 1);
            lbl_804050EC->icon1->SetPivot(0.5f, 0.5f);
            lbl_804050EC->icon1->SetPos(100.0f, 360.0f);
            lbl_804050EC->icon1->SetLayer(0x3000);
            lbl_804050EC->icon1->SetScale(1.0f, 1.0f);
            lbl_804050EC->icon1->Draw();
            lbl_804050EC->text1 = new TextItem;
            lbl_804050EC->text1->SetColorRGBA8(0xD9, 0xAA, 0x6D, 0xFF);
            lbl_804050EC->text1->SetScale(0.9f, 0.9f);
            lbl_804050EC->text1->SetPivot(0.0f, 0.5f);
            lbl_804050EC->text1->SetPos(125.0f, 360.0f);
            lbl_804050EC->text1->SetLayer(0x3000);
            ((TextItem*)lbl_804050EC->text1)->SetJustify(0.0f);
            ((TextItem*)lbl_804050EC->text1)->SetText(lbl_804050EC->line1);
            lbl_804050EC->text1->Draw();
        }
        if (lbl_804050EC->line2) {
            lbl_804050EC->icon2 = new MenuItem;
            lbl_804050EC->icon2->Init(lbl_80406428, 2, 0, 1, 1);
            lbl_804050EC->icon2->SetPivot(0.5f, 0.5f);
            lbl_804050EC->icon2->SetPos(100.0f, 400.0f);
            lbl_804050EC->icon2->SetLayer(0x3000);
            lbl_804050EC->icon2->SetScale(1.0f, 1.0f);
            lbl_804050EC->icon2->Draw();
            lbl_804050EC->text2 = new TextItem;
            lbl_804050EC->text2->SetColorRGBA8(0xD9, 0xAA, 0x6D, 0xFF);
            lbl_804050EC->text2->SetScale(0.9f, 0.9f);
            lbl_804050EC->text2->SetPivot(0.0f, 0.5f);
            lbl_804050EC->text2->SetPos(125.0f, 400.0f);
            lbl_804050EC->text2->SetLayer(0x3000);
            ((TextItem*)lbl_804050EC->text2)->SetJustify(0.0f);
            ((TextItem*)lbl_804050EC->text2)->SetText(lbl_804050EC->line2);
            lbl_804050EC->text2->Draw();
        }
        // hint is the goal for one player, hint2 the one against an opponent.
        if (lbl_804050EC->hint && gWorld->setup->numPlayers == 1) {
            lbl_804050EC->hintText = new TextItem;
            lbl_804050EC->hintText->SetColorRGBA8(0xD9, 0xAA, 0x6D, 0xFF);
            lbl_804050EC->hintText->SetScale(1.0f, 1.0f);
            lbl_804050EC->hintText->SetPivot(0.5f, 0.5f);
            lbl_804050EC->hintText->SetPos(GetScreenWidthF() * 0.5f, GetScreenHeightF() * 0.41666666f);
            lbl_804050EC->hintText->SetLayer(0x3000);
            ((TextItem*)lbl_804050EC->hintText)->SetJustify(0.5f);
            ((TextItem*)lbl_804050EC->hintText)->SetText(lbl_804050EC->hint);
            lbl_804050EC->hintText->Draw();
            return 1;
        }
        if (lbl_804050EC->hint2) {
            lbl_804050EC->hintText = new TextItem;
            lbl_804050EC->hintText->SetColorRGBA8(0xD9, 0xAA, 0x6D, 0xFF);
            lbl_804050EC->hintText->SetScale(1.0f, 1.0f);
            lbl_804050EC->hintText->SetPivot(0.5f, 0.5f);
            lbl_804050EC->hintText->SetPos(GetScreenWidthF() * 0.5f, GetScreenHeightF() * 0.41666666f);
            lbl_804050EC->hintText->SetLayer(0x3000);
            ((TextItem*)lbl_804050EC->hintText)->SetJustify(0.5f);
            ((TextItem*)lbl_804050EC->hintText)->SetText(lbl_804050EC->hint2);
            lbl_804050EC->hintText->Draw();
            return 1;
        }
    }
    if (lbl_804050EC->hintText) {
        delete lbl_804050EC->hintText;
        lbl_804050EC->hintText = 0;
    }
    if (lbl_804050EC->icon1) {
        delete lbl_804050EC->icon1;
        lbl_804050EC->icon1 = 0;
        delete lbl_804050EC->text1;
    }
    if (lbl_804050EC->icon2) {
        delete lbl_804050EC->icon2;
        lbl_804050EC->icon2 = 0;
        delete lbl_804050EC->text2;
    }
    if (lbl_804050EC->listBack) return 0;
    lbl_804050EC->listBack = new MenuItem;
    lbl_804050EC->listBack->Init(lbl_80406424, DinkyMenu__GetControllerImage(), 0, 1, 1);
    lbl_804050EC->listBack->SetPivot(0.5f, 0.5f);
    lbl_804050EC->listBack->SetPos(GetScreenWidthF() * 0.5f, GetScreenHeightF() * 0.5f);
    lbl_804050EC->listBack->SetLayer(0x2000);
    lbl_804050EC->listBack->SetScale(1.6f, 1.6f);
    lbl_804050EC->listBack->Draw();
    for (int i = 0; i < 13; i++) {
        if (lbl_804050EC->entries[i].used) {
            lbl_804050EC->entries[i].item = new TextItem;
            lbl_804050EC->entries[i].item->SetColorRGBA8(0xD9, 0xAA, 0x6D, 0xFF);
            lbl_804050EC->entries[i].item->SetScale(0.75f, 0.75f);
            lbl_804050EC->entries[i].item->SetPivot(lbl_803A1518[i].pivotX, lbl_803A1518[i].pivotY);
            lbl_804050EC->entries[i].item->SetPos(GetScreenWidthF() * 0.5f + lbl_803A1518[i].x, GetScreenHeightF() * 0.5f + lbl_803A1518[i].y);
            lbl_804050EC->entries[i].item->SetLayer(0x3000);
            ((TextItem*)lbl_804050EC->entries[i].item)->SetJustify(1.0f);
            ((TextItem*)lbl_804050EC->entries[i].item)->SetText(lbl_804050EC->entries[i].text);
            lbl_804050EC->entries[i].item->Draw();
            if (lbl_804050EC->entries[i].text && strcmp(lbl_804050EC->entries[i].text, "Juju hover") == 0) {
                lbl_804050EC->entries[i].item->SetPivot(0.0f, lbl_803A1518[i].pivotY);
                lbl_804050EC->entries[i].item->SetPos(GetScreenWidthF() * 0.5f + (lbl_803A1518[i].x + 5.0f), GetScreenHeightF() * 0.5f + lbl_803A1518[i].y);
            }
        }
    }
    return 1;
}

// Removes the menu. The pointers to text1 and text2 are not cleared.
void DinkyMenu__Close() {
    if (lbl_804050EC->back) {
        delete lbl_804050EC->back;
        lbl_804050EC->back = 0;
    }
    if (lbl_804050EC->listBack) {
        delete lbl_804050EC->listBack;
        lbl_804050EC->listBack = 0;
    }
    if (lbl_804050EC->hintText) {
        delete lbl_804050EC->hintText;
        lbl_804050EC->hintText = 0;
    }
    if (lbl_804050EC->icon1) {
        delete lbl_804050EC->icon1;
        lbl_804050EC->icon1 = 0;
        delete lbl_804050EC->text1;
    }
    if (lbl_804050EC->icon2) {
        delete lbl_804050EC->icon2;
        lbl_804050EC->icon2 = 0;
        delete lbl_804050EC->text2;
    }
    for (int i = 0; i < 13; i++) {
        if (lbl_804050EC->entries[i].used) {
            delete lbl_804050EC->entries[i].item;
            lbl_804050EC->entries[i].item = 0;
        }
    }
    lbl_804050EC = 0;
}

int DinkyMenu__IsOpen() { return lbl_804050EC != 0; }

}

// The border lies between the two views: upright when they are side by side, otherwise level. It starts hidden.
DinkySplitScreenBorder::DinkySplitScreenBorder() {
    Vec3f corners[4];
    Vec2f uvs[4];
    if (IsSplitSideBySide()) {
        bar.quad = 0;
        float middle = 0.5f;
        float width = 0.12f;
        float right = middle + width * 0.5f;
        float left = middle - width * 0.5f;
        float top = 0.0f;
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
    EffectHandle__SelectTextureSet(lbl_80406444);
    uvs[0].Set(0.0f, 0.0f);
    uvs[1].Set(1.0f, 0.0f);
    uvs[2].Set(1.0f, 1.0f);
    uvs[3].Set(0.0f, 1.0f);
    bar.quad = (EffectHandle*)EffectHandle__Create(0x15, kDinkyQuadGroup, 0x2001, kDinkyQuadFlags, corners, uvs, 0, -1);
    EffectHandle__SetAlpha(bar.quad, 0);
}

DinkySplitScreenBorder::~DinkySplitScreenBorder() {
    EffectHandle__Release((int)bar.quad);
    bar.quad = 0;
}

void DinkySplitScreenBorder::Update() {
    if (lbl_804050E8) EffectHandle__SetAlpha(bar.quad, 0);
    else EffectHandle__SetAlpha(bar.quad, 0xFF);
}

void DinkySplitScreenBorder::Hide() { EffectHandle__SetAlpha(bar.quad, 0); }
