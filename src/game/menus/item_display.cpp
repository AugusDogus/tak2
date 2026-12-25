// The item display of a level: the icon and the picture of an item, their counters and messages. Also the messages about
// disc errors.
#include "game/functions.h"
#include "game/engine.h"
#include "game/level.h"
#include "game/menu.h"
#include "game/world.h"

// Places for a counter and a message. Place 1 is not used here.
enum DisplayPlace {
    kPlaceItem = 0,                 // lower right, beside the icon
    kPlacePicture = 2,              // upper right, beside the picture
    kPlaceIngredient = 3,           // lower left, beside the icon of an alchemy ingredient
    kNumPlaces = 4
};

// Icons in fluff\inventoryicons_gcn.dbl.
enum {
    kIconIngredient0 = 7,           // 7 to 9: the ingredients of the alchemy screen
    kIconRiftPiece = 0x14
};

const int kNumRiftPieces = 20;      // in a level

extern "C" {
extern S32 gFinalFightRunning;              // set by a script in LEVEL_FINAL
}

// A line at the bottom of a menu that says what the buttons do. Nothing uses the prompts any more.
struct ButtonPrompt {
    const char* text;               // _ and a character stand for the picture of a button
    S32 flags;
    S32 x, y;                       // of the middle
    S32 unk_10;
};

static ButtonPrompt kPromptVerticalSelectChoose = { "_1_2 Select   _# Choose", 0x2013, 256, 418, 0 };
static ButtonPrompt kPromptVerticalSelectModify = { "_1_2 Select   _/_0 Modify", 0x2013, 256, 418, 0 };
static ButtonPrompt kPromptChoose = { "_# Choose", 0x2013, 256, 418, 0 };
static ButtonPrompt kPromptAnySelectChoose = { "_1_/_0_2 Select   _# Choose", 0x2013, 256, 418, 0 };
static ButtonPrompt kPromptVerticalSelectModifyChoose = { "_1_2 Select   _/_0 Modify   _# Choose", 0x2013, 256, 418, 0 };
static ButtonPrompt kPromptModify = { "_/_0 Modify", 0x2013, 256, 418, 0 };
static ButtonPrompt kPromptHorizontalSelectChoose = { "_/_0 Select   _# Choose", 0x2013, 256, 418, 0 };
static ButtonPrompt kPromptHorizontalSelect = { "_/_0 Select", 0x2013, 256, 418, 0 };
static ButtonPrompt kPromptVerticalSelectChooseBack = { "_1_2 Select   _# Choose   _$ Back", 0x2013, 256, 418, 0 };
static ButtonPrompt kPromptVerticalSelectModifyBack = { "_1_2 Select   _/_0 Modify   _$ Back", 0x2013, 256, 418, 0 };
static ButtonPrompt kPromptChooseBack = { "_# Choose   _$ Back", 0x2013, 256, 418, 0 };
static ButtonPrompt kPromptAnySelectChooseBack = { "_1_/_0_2 Select   _# Choose   _$ Back", 0x2013, 256, 418, 0 };
static ButtonPrompt kPromptVerticalSelectModifyChooseBack = { "_1_2 Select   _/_0 Modify   _# Choose   _$ Back", 0x2013, 256, 418, 0 };
static ButtonPrompt kPromptModifyBack = { "_/_0 Modify   _$ Back", 0x2013, 256, 418, 0 };
static ButtonPrompt kPromptHorizontalSelectChooseBack = { "_/_0 Select   _# Choose   _$ Back", 0x2013, 256, 418, 0 };
static ButtonPrompt kPromptHorizontalSelectBack = { "_/_0 Select   _$ Back", 0x2013, 256, 418, 0 };

static ButtonPrompt* kButtonPrompts[] = {
    &kPromptVerticalSelectChoose, &kPromptVerticalSelectModify, &kPromptChoose, &kPromptAnySelectChoose,
    &kPromptVerticalSelectModifyChoose, &kPromptModify, &kPromptHorizontalSelectChoose,
    &kPromptHorizontalSelect, &kPromptVerticalSelectChooseBack, &kPromptVerticalSelectModifyBack,
    &kPromptChooseBack, &kPromptAnySelectChooseBack, &kPromptVerticalSelectModifyChooseBack, &kPromptModifyBack,
    &kPromptHorizontalSelectChooseBack, &kPromptHorizontalSelectBack,
};

// Picture of each character in a font that is not used any more: letters, digits, signs. 0xFF: none.
static U8 kGlyphOfChar[256] = {
    0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0x46, 0x47, 0x48, 0x49, 0x4A, 0x4B, 0x4C, 0x4D, 0x4E, 0x4F, 0x50, 0x51, 0x52, 0x53, 0x54, 0x55,
    0x35, 0x36, 0x37, 0x38, 0x39, 0x3A, 0x3B, 0x3C, 0x3D, 0x3E, 0x3F, 0x40, 0x41, 0x42, 0x43, 0x44,
    0x45, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
    0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x56, 0x57, 0x58, 0x59, 0x5A,
    0x5B, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29,
    0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F, 0x30, 0x31, 0x32, 0x33, 0x34, 0x5C, 0x5D, 0x5E, 0x5F, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
};

#define DELETE_ITEM(item) if (item) { delete (item); (item) = 0; }

static inline int IsIngredient(int icon) { return (unsigned)(icon - kIconIngredient0) < 3; }

extern "C" {
void* gItemIconTextures = 0;
void* gMeterTextures = 0;
}
static S32 sUnusedItemValue = 0;  // no code uses it
static S32 gItemIcons[2] = { 0, 0 };        // icon of each player, id of an EffectHandle
static MenuItem* gItemPicture = 0;          // the picture

extern "C" {
void ItemDisplay__LoadIcons() { gItemIconTextures = (void*)dblLoad("fluff\\inventoryicons_gcn.dbl", 0, 0); }

void ItemDisplay__LoadCatapultSprites(const char* name) { gMeterTextures = (void*)dblLoad(name, 0, 0); }

// The text for an error of the disc drive.
const char* GetDiscErrorText(unsigned error) {
    switch (error) {
    case 13: return "The Disc Cover is open. If you want to continue the game, please close the Disc Cover.";
    case 14:
    case 15: return "Please insert the Tak 2: The Staff of Dreams Game Disc.";
    case 16: return "The Game Disc could not be read. Please read the Nintendo GameCube Instruction Booklet for more information.";
    default: return "An error has occurred. Turn the power off and refer to the Nintendo GameCube Instruction Booklet for further instructions.";
    }
}

// The functions named Dropped are not in retail: its linker dropped what nothing calls, but kept the constants and strings.
// Their code is a guess.
float ItemDisplay__Dropped1(int amount) {
    float x = (float)amount;
    if (x < 0.0f) return -1.0f;
    return 1.0f;
}

float ItemDisplay__Dropped2(int amount) { return (float)amount; }

// Labels for a picture of the controller: their places, their texts and on which side of the place they are. Nothing uses them any more.
static F32 kBoardLabelPos[7][2] = { { 123.0f, 86.0f }, { 97.0f, 346.0f }, { 332.0f, 380.0f }, { 516.0f, 344.0f }, { 515.0f, 240.0f }, { 511.0f, 155.0f }, { 478.0f, 56.0f } };
static const char* kBoardLabels[7] = { "Drift Left In Air", "Turn/Brake", "Grab", "Jump", "Grind", "Turbo", "Drift Right In Air" };
static F32 kBoardLabelJustify[7] = { 0.5f, 0.5f, 0.5f, 0.5f, 0.0f, 0.0f, 0.5f };
static F32 kRideLabelPos[3][2] = { { 97.0f, 346.0f }, { 332.0f, 380.0f }, { 516.0f, 344.0f } };
static F32 kAttackLabelPos[6][2] = { { 97.0f, 346.0f }, { 332.0f, 380.0f }, { 516.0f, 344.0f }, { 490.0f, 370.0f }, { 490.0f, 370.0f }, { 0.0f, 0.0f } };
static F32 kHoverLabelPos[6][2] = { { 97.0f, 346.0f }, { 332.0f, 380.0f }, { 516.0f, 344.0f }, { 490.0f, 370.0f }, { 490.0f, 370.0f }, { 0.0f, 0.0f } };
static const char* kRideLabels[3] = { "Turn\nSpeed Up/Slow Down", "Duck", "Jump" };
static F32 kRideLabelJustify[3] = { 0.5f, 0.5f, 0.5f };
static const char* kAttackLabels[6] = { "Turn\nSpeed Up/Slow Down", "Jump", "Roll", "Attack", 0, 0 };
static F32 kAttackLabelJustify[6] = { 0.5f, 0.5f, 0.5f, 0.5f, 0.0f, 0.0f };
static const char* kHoverLabels[6] = { "Turn\nSpeed Up/Slow Down", "Jump", "Roll", "Juju hover", "Juju hover", 0 };
static F32 kHoverLabelJustify[6] = { 0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.0f };

void ItemDisplay__Dropped3(MenuItem* item) { item->SetRotation(0.0f); }

// Counters
static TextItem* gItemCounters[kNumPlaces] = { 0 };
static F32 kItemCounterX[kNumPlaces] = { 0.8f, 0.05f, 0.9f, 0.05f };       // their position, in units of the screen
static F32 kItemCounterY[kNumPlaces] = { 0.9f, 0.2f, 0.2f, 0.9f };
static F32 kItemCounterOffsetX[kNumPlaces] = { 90.0f, 120.0f, -40.0f, 110.0f };     // added to it, in pixels
static F32 kItemCounterOffsetY[kNumPlaces] = { 10.0f, -30.0f, 0.0f, 18.0f };
// Messages
static TextItem* gItemMessages[kNumPlaces] = { 0 };
static F32 kItemMessageX[kNumPlaces] = { 0.8f, 0.05f, 0.9f, 0.05f };
static F32 kItemMessageY[kNumPlaces] = { 0.9f, 0.2f, 0.2f, 0.9f };
static F32 gItemMessageTime[kNumPlaces] = { 0.0f };              // seconds until the message goes away
static F32 kItemMessageOffsetX[kNumPlaces] = { 140.0f, 210.0f, 0.0f, 140.0f };
static F32 kItemMessageOffsetY[kNumPlaces] = { 40.0f, 30.0f, 50.0f, 40.0f };

static inline bool IsMessageShown(int place) { return gItemMessageTime[place] > 0.0f; }

// Units of the screen to pixels. The player makes no difference.
float ItemDisplay__ScreenX(int player, float x) { return x * 640.0f; }

float ItemDisplay__ScreenY(int player, float y) { return y * 448.0f; }

void ItemDisplay__Dropped4(MenuItem* item, int right) {
    item->SetScale(1.0f, 1.0f);
    item->SetRotation(0.0f);
    if (right) item->SetPos(224.0f, 116.0f);
    else item->SetPos(350.0f, 81.0f);
    item->SetWidth(390.0f);
}

void ItemDisplay__Dropped5(MenuItem* item) {
    item->SetScale(1.0f, 1.0f);
    item->SetWidth(156.0f);
}

// Makes a white text; the position is in pixels.
TextItem* ItemDisplay__CreateText(float x, float y, float height) {
    TextItem* text = new TextItem;
    text->SetColorRGBA8(0xFF, 0xFF, 0xFF, 0xFF);
    text->SetScale(1.0f, 1.0f);
    text->SetPivot(1.0f, 0.5f);
    text->SetWrapWidth(600.0f);
    text->SetPos(x, y);
    text->SetJustify(0.0f);
    text->SetLineHeight(height);
    return text;
}

// Shows a counter, as "3 / 20" if there is a goal. A count of 0 is hidden unless showZero is set.
void ItemDisplay__SetCounter(int player, unsigned count, int place, int showZero, unsigned goal) {
    if (!gItemCounters[place]) {
        if (goal) {
            float x = ItemDisplay__ScreenX(player, kItemCounterX[place]) + kItemCounterOffsetX[place];
            gItemCounters[place] = ItemDisplay__CreateText(x, ItemDisplay__ScreenY(player, kItemCounterY[place]) + kItemCounterOffsetY[place], 28.0f);
        } else {
            float x = ItemDisplay__ScreenX(player, kItemCounterX[place]) + kItemCounterOffsetX[place];
            gItemCounters[place] = ItemDisplay__CreateText(x, ItemDisplay__ScreenY(player, kItemCounterY[place]) + kItemCounterOffsetY[place], 40.0f);
        }
    }
    char text[128];
    if (!count && !showZero) {
        sprintf(text, "");
        gItemCounters[place]->Hide();
        return;
    }
    if (goal) {
        if (count > goal) sprintf(text, "%d / %d", goal, goal);
        else sprintf(text, "%d / %d", count, goal);
    } else {
        sprintf(text, "%d", count);
    }
    gItemCounters[place]->SetText(text);
    gItemCounters[place]->SetPivot(1.0f, 0.5f);
    gItemCounters[place]->EnableShadow();
    gItemCounters[place]->Show();
}

// Shows a message for three seconds.
void ItemDisplay__ShowMessage(int player, const char* message, int place) {
    if (!gItemMessages[place]) {
        float x = ItemDisplay__ScreenX(player, kItemMessageX[place]) + kItemMessageOffsetX[place];
        gItemMessages[place] = ItemDisplay__CreateText(x, ItemDisplay__ScreenY(player, kItemMessageY[place]) + kItemMessageOffsetY[place], 40.0f);
    }
    gItemMessages[place]->SetText(message);
    gItemMessages[place]->Show();
    gItemMessages[place]->SetPivot(0.5f, 0.5f);
    gItemMessages[place]->EnableShadow();
    gItemMessageTime[place] = 3.0f;
}

// Draws the counters and messages. The picture and its counter go away with their message.
void ItemDisplay__Draw() {
    float dt = gTime.dt;
    for (int i = 0; i < kNumPlaces; i++) {
        if (gItemCounters[i]) gItemCounters[i]->Draw();
        if (gItemMessages[i]) {
            gItemMessages[i]->Draw();
            if (IsMessageShown(i)) {
                gItemMessageTime[i] -= dt;
                if (!IsMessageShown(i)) {
                    gItemMessages[i]->Hide();
                    if (i == kPlacePicture) {
                        gItemPicture->HideSelf();
                        gItemPicture->Draw();
                        gItemCounters[kPlacePicture]->Hide();
                    }
                }
            }
        }
    }
}

void ItemDisplay__Destroy() {
    DELETE_ITEM(gItemPicture);
    for (int i = 0; i < kNumPlaces; i++) {
        DELETE_ITEM(gItemCounters[i]);
        DELETE_ITEM(gItemMessages[i]);
    }
}

void ItemDisplay__Dropped6(MenuItem* const* items) {
    items[0]->SetPos(224.0f, 46.0f);
    items[1]->SetPos(150.0f, 460.0f);
    items[2]->SetPos(30.0f, 106.0f);
    items[3]->SetPos(124.0f, 300.0f);
    items[4]->SetWidth(200.0f);
}

// Shows the icon of an item with its counter in place of the last one, a negative icon only removes that. Nothing is
// shown in the first call after the health display of the pause menu has expired.
void ItemDisplay__ShowIcon(CAvatar* avatar, int player, int icon, int count, int showZero) {
    int ingredient = 0;
    int other = 0;
    if (gItemIcons[player]) {
        if (IsIngredient(EffectHandle__GetSprite(gItemIcons[player]))) ItemDisplay__SetCounter(player, 0, kPlaceIngredient, 0, 0);
        else ItemDisplay__SetCounter(player, 0, kPlaceItem, 0, 0);
        EffectHandle__Release(gItemIcons[player]);
        gItemIcons[player] = 0;
    }
    if (icon >= 0 && !gWorld->hud->statusExpired) {
        if (IsIngredient(icon)) {
            ingredient = 1;
            void* textures = gItemIconTextures;
            float x = ItemDisplay__ScreenX(player, kItemCounterX[kPlaceIngredient] - 0.02f);
            gItemIcons[player] = Sprite__CreateQuads((int)textures, icon, x, ItemDisplay__ScreenY(player, kItemCounterY[kPlaceIngredient] - 0.06f),
                                               0.75f, 0.75f, 0x4200, 0x2000, 0xFFFFFF, 0xAA);
        } else {
            other = 1;
            if (icon == kIconRiftPiece) {
                void* textures = gItemIconTextures;
                float x = ItemDisplay__ScreenX(player, kItemCounterX[kPlaceItem] - 0.21f);
                gItemIcons[player] = Sprite__CreateQuads((int)textures, kIconRiftPiece, x, ItemDisplay__ScreenY(player, kItemCounterY[kPlaceItem] - 0.1f),
                                                   0.75f, 0.75f, 0x4200, 0x2000, 0xFFFFFF, 0xAA);
            } else {
                void* textures = gItemIconTextures;
                float x = ItemDisplay__ScreenX(player, kItemCounterX[kPlaceItem] - 0.15f);
                gItemIcons[player] = Sprite__CreateQuads((int)textures, icon, x, ItemDisplay__ScreenY(player, kItemCounterY[kPlaceItem] - 0.1f),
                                                   0.75f, 0.75f, 0x4200, 0x2000, 0xFFFFFF, 0xAA);
            }
        }
    }
    // volatile: the flag is read again here
    if (!*(volatile S32*)&gWorld->hud->statusExpired) {
        if (ingredient) ItemDisplay__SetCounter(player, (U16)count, kPlaceIngredient, showZero, 0);
        if (other) {
            if (icon == kIconRiftPiece) ItemDisplay__SetCounter(player, (U16)count, kPlaceItem, showZero, kNumRiftPieces);
            else ItemDisplay__SetCounter(player, (U16)count, kPlaceItem, showZero, 0);
        }
    }
    S32* expired = &gWorld->hud->statusExpired;
    if (*expired) *expired = 0;
}

// These two do nothing. The inventory calls one of them in every frame, by its endlessJuju.
void ItemDisplay__HideEndlessJuju(CAvatar* avatar, int player) {}

void ItemDisplay__ShowEndlessJuju(CAvatar* avatar, int player) {}

// Shows the picture of an item with a counter and a message for three seconds.
void ItemDisplay__ShowPicture(CAvatar* avatar, int player, int image, int count, const char* message, int rotated) {
    if (image < 0) return;
    if (gItemPicture) {
        delete gItemPicture;
        gItemPicture = 0;
    }
    gItemPicture = new MenuItem;
    gItemPicture->Init(gItemIconTextures, image, 0, 1, 1);
    if (gWorld->setup->level == LEVEL_FINAL && gFinalFightRunning) {
        gItemPicture->SetPos(ItemDisplay__ScreenX(player, 0.9f) - 10.0f, ItemDisplay__ScreenY(player, 0.2f) + 105.0f);
    } else {
        gItemPicture->SetPos(ItemDisplay__ScreenX(player, 0.9f), ItemDisplay__ScreenY(player, 0.2f) + 10.0f);
    }
    gItemPicture->SetPivot(0.5f, 0.5f);
    gItemPicture->EnableShadow();
    if (rotated) gItemPicture->SetRotation(90.0f);
    gItemPicture->Draw();
    ItemDisplay__SetCounter(player, (U16)count, kPlacePicture, 0, 0);
    ItemDisplay__ShowMessage(player, message, kPlacePicture);
}
}
