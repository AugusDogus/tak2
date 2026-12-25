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
extern S32 gItemIcons[2];         // icon of each player, id of an EffectHandle
extern MenuItem* gItemPicture;      // the picture
extern S32 gFinalFightRunning;            // set by a script in LEVEL_FINAL

extern TextItem* gItemCounters[kNumPlaces];      // counters
extern F32 kItemCounterX[kNumPlaces];            // their position, in units of the screen
extern F32 kItemCounterY[kNumPlaces];
extern F32 kItemCounterOffsetX[kNumPlaces];            // added to it, in pixels
extern F32 kItemCounterOffsetY[kNumPlaces];
extern TextItem* gItemMessages[kNumPlaces];      // messages
extern F32 kItemMessageX[kNumPlaces];
extern F32 kItemMessageY[kNumPlaces];
extern F32 gItemMessageTime[kNumPlaces];            // seconds until the message goes away
extern F32 kItemMessageOffsetX[kNumPlaces];
extern F32 kItemMessageOffsetY[kNumPlaces];
}

#define DELETE_ITEM(item) if (item) { delete (item); (item) = 0; }

static inline int IsIngredient(int icon) { return (unsigned)(icon - kIconIngredient0) < 3; }

static inline bool IsMessageShown(int place) { return gItemMessageTime[place] > 0.0f; }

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

// Units of the screen to pixels. The player makes no difference.
float ItemDisplay__ScreenX(int player, float x) { return x * 640.0f; }

float ItemDisplay__ScreenY(int player, float y) { return y * 448.0f; }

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

void fn_8004FD80(CAvatar* avatar, int player) {}

void fn_8004FD84(CAvatar* avatar, int player) {}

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
