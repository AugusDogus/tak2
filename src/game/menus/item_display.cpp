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
extern S32 lbl_80404EAC[2];         // icon of each player, id of an EffectHandle
extern MenuItem* lbl_80404EB4;      // the picture
extern S32 lbl_80404E08;            // set by a script in LEVEL_FINAL

extern TextItem* lbl_8039165C[kNumPlaces];      // counters
extern F32 lbl_8039166C[kNumPlaces];            // their position, in units of the screen
extern F32 lbl_8039167C[kNumPlaces];
extern F32 lbl_8039168C[kNumPlaces];            // added to it, in pixels
extern F32 lbl_8039169C[kNumPlaces];
extern TextItem* lbl_803916AC[kNumPlaces];      // messages
extern F32 lbl_803916BC[kNumPlaces];
extern F32 lbl_803916CC[kNumPlaces];
extern F32 lbl_803916DC[kNumPlaces];            // seconds until the message goes away
extern F32 lbl_803916EC[kNumPlaces];
extern F32 lbl_803916FC[kNumPlaces];
}

#define DELETE_ITEM(item) if (item) { delete (item); (item) = 0; }

static inline int IsIngredient(int icon) { return (unsigned)(icon - kIconIngredient0) < 3; }

static inline bool IsMessageShown(int place) { return lbl_803916DC[place] > 0.0f; }

extern "C" {
void ItemDisplay__LoadIcons() { lbl_80404EA0 = (void*)dblLoad("fluff\\inventoryicons_gcn.dbl", 0, 0); }

void ItemDisplay__LoadCatapultSprites(const char* name) { lbl_80404EA4 = (void*)dblLoad(name, 0, 0); }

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
    if (!lbl_8039165C[place]) {
        if (goal) {
            float x = ItemDisplay__ScreenX(player, lbl_8039166C[place]) + lbl_8039168C[place];
            lbl_8039165C[place] = ItemDisplay__CreateText(x, ItemDisplay__ScreenY(player, lbl_8039167C[place]) + lbl_8039169C[place], 28.0f);
        } else {
            float x = ItemDisplay__ScreenX(player, lbl_8039166C[place]) + lbl_8039168C[place];
            lbl_8039165C[place] = ItemDisplay__CreateText(x, ItemDisplay__ScreenY(player, lbl_8039167C[place]) + lbl_8039169C[place], 40.0f);
        }
    }
    char text[128];
    if (!count && !showZero) {
        sprintf(text, "");
        lbl_8039165C[place]->Hide();
        return;
    }
    if (goal) {
        if (count > goal) sprintf(text, "%d / %d", goal, goal);
        else sprintf(text, "%d / %d", count, goal);
    } else {
        sprintf(text, "%d", count);
    }
    lbl_8039165C[place]->SetText(text);
    lbl_8039165C[place]->SetPivot(1.0f, 0.5f);
    lbl_8039165C[place]->EnableShadow();
    lbl_8039165C[place]->Show();
}

// Shows a message for three seconds.
void ItemDisplay__ShowMessage(int player, const char* message, int place) {
    if (!lbl_803916AC[place]) {
        float x = ItemDisplay__ScreenX(player, lbl_803916BC[place]) + lbl_803916EC[place];
        lbl_803916AC[place] = ItemDisplay__CreateText(x, ItemDisplay__ScreenY(player, lbl_803916CC[place]) + lbl_803916FC[place], 40.0f);
    }
    lbl_803916AC[place]->SetText(message);
    lbl_803916AC[place]->Show();
    lbl_803916AC[place]->SetPivot(0.5f, 0.5f);
    lbl_803916AC[place]->EnableShadow();
    lbl_803916DC[place] = 3.0f;
}

// Draws the counters and messages. The picture and its counter go away with their message.
void ItemDisplay__Draw() {
    float dt = gTime.dt;
    for (int i = 0; i < kNumPlaces; i++) {
        if (lbl_8039165C[i]) lbl_8039165C[i]->Draw();
        if (lbl_803916AC[i]) {
            lbl_803916AC[i]->Draw();
            if (IsMessageShown(i)) {
                lbl_803916DC[i] -= dt;
                if (!IsMessageShown(i)) {
                    lbl_803916AC[i]->Hide();
                    if (i == kPlacePicture) {
                        lbl_80404EB4->HideSelf();
                        lbl_80404EB4->Draw();
                        lbl_8039165C[kPlacePicture]->Hide();
                    }
                }
            }
        }
    }
}

void ItemDisplay__Destroy() {
    DELETE_ITEM(lbl_80404EB4);
    for (int i = 0; i < kNumPlaces; i++) {
        DELETE_ITEM(lbl_8039165C[i]);
        DELETE_ITEM(lbl_803916AC[i]);
    }
}

// Shows the icon of an item with its counter in place of the last one, a negative icon only removes that. Nothing is
// shown in the first call after the health display of the pause menu has expired.
void ItemDisplay__ShowIcon(CAvatar* avatar, int player, int icon, int count, int showZero) {
    int ingredient = 0;
    int other = 0;
    if (lbl_80404EAC[player]) {
        if (IsIngredient(EffectHandle__GetSprite(lbl_80404EAC[player]))) ItemDisplay__SetCounter(player, 0, kPlaceIngredient, 0, 0);
        else ItemDisplay__SetCounter(player, 0, kPlaceItem, 0, 0);
        EffectHandle__Release(lbl_80404EAC[player]);
        lbl_80404EAC[player] = 0;
    }
    if (icon >= 0 && !gWorld->hud->statusExpired) {
        if (IsIngredient(icon)) {
            ingredient = 1;
            void* textures = lbl_80404EA0;
            float x = ItemDisplay__ScreenX(player, lbl_8039166C[kPlaceIngredient] - 0.02f);
            lbl_80404EAC[player] = Sprite__CreateQuads((int)textures, icon, x, ItemDisplay__ScreenY(player, lbl_8039167C[kPlaceIngredient] - 0.06f),
                                               0.75f, 0.75f, 0x4200, 0x2000, 0xFFFFFF, 0xAA);
        } else {
            other = 1;
            if (icon == kIconRiftPiece) {
                void* textures = lbl_80404EA0;
                float x = ItemDisplay__ScreenX(player, lbl_8039166C[kPlaceItem] - 0.21f);
                lbl_80404EAC[player] = Sprite__CreateQuads((int)textures, kIconRiftPiece, x, ItemDisplay__ScreenY(player, lbl_8039167C[kPlaceItem] - 0.1f),
                                                   0.75f, 0.75f, 0x4200, 0x2000, 0xFFFFFF, 0xAA);
            } else {
                void* textures = lbl_80404EA0;
                float x = ItemDisplay__ScreenX(player, lbl_8039166C[kPlaceItem] - 0.15f);
                lbl_80404EAC[player] = Sprite__CreateQuads((int)textures, icon, x, ItemDisplay__ScreenY(player, lbl_8039167C[kPlaceItem] - 0.1f),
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
    if (lbl_80404EB4) {
        delete lbl_80404EB4;
        lbl_80404EB4 = 0;
    }
    lbl_80404EB4 = new MenuItem;
    lbl_80404EB4->Init(lbl_80404EA0, image, 0, 1, 1);
    if (gWorld->setup->level == LEVEL_FINAL && lbl_80404E08) {
        lbl_80404EB4->SetPos(ItemDisplay__ScreenX(player, 0.9f) - 10.0f, ItemDisplay__ScreenY(player, 0.2f) + 105.0f);
    } else {
        lbl_80404EB4->SetPos(ItemDisplay__ScreenX(player, 0.9f), ItemDisplay__ScreenY(player, 0.2f) + 10.0f);
    }
    lbl_80404EB4->SetPivot(0.5f, 0.5f);
    lbl_80404EB4->EnableShadow();
    if (rotated) lbl_80404EB4->SetRotation(90.0f);
    lbl_80404EB4->Draw();
    ItemDisplay__SetCounter(player, (U16)count, kPlacePicture, 0, 0);
    ItemDisplay__ShowMessage(player, message, kPlacePicture);
}
}
