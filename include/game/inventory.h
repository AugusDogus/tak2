#ifndef GAME_INVENTORY_H
#define GAME_INVENTORY_H
// The items of the avatar.
#include "port/types.h"
#include "game/check.h"
#include "math/vec.h"

class CAvatar;

// Items of the avatar: what it holds, wears and collects (descriptive names). 1, 2 and 7 have no known meaning.
enum AvatarItem {
    AVATAR_ITEM_NONE = 0,
    AVATAR_ITEM_FEATHERS = 3,
    AVATAR_ITEM_TIKI = 4,                   // carried, like the sun sprite, the magic sphere and the bola head
    AVATAR_ITEM_THWARK = 5,
    AVATAR_ITEM_BOLAS = 6,
    AVATAR_ITEM_SUN_SPRITE = 8,
    AVATAR_ITEM_BEAR = 9,                   // forms, 9 to 12 cost juju
    AVATAR_ITEM_SQUIRREL = 10,
    AVATAR_ITEM_FROG = 11,
    AVATAR_ITEM_BOAR = 12,
    AVATAR_ITEM_MAGIC_SPHERE = 13,
    AVATAR_ITEM_CHICKEN_SUIT = 14,
    AVATAR_ITEM_ALCHEMY_ANIMAL = 15,        // ingredients
    AVATAR_ITEM_ALCHEMY_MINERAL = 16,
    AVATAR_ITEM_ALCHEMY_VEGETABLE = 17,
    AVATAR_ITEM_SCROLLS_A = 18,             // recipes: a flag for each scroll, 0 to 31
    AVATAR_ITEM_SCROLLS_B = 19,             // 32 and up
    AVATAR_ITEM_JUJU = 20,                  // the amount is the juju power, at most 2000
    AVATAR_ITEM_BOLA_HEAD = 21,
    AVATAR_ITEM_RIFT_PIECE = 22,
    AVATAR_ITEM_GUARDIAN = 23,
    AVATAR_ITEM_LOK = 24,
    AVATAR_ITEM_JIBOLBA = 25,
    AVATAR_ITEM_DEAD_JUJU = 26,
    AVATAR_ITEM_TLALOC = 27,
    AVATAR_ITEM_CLAWS = 28,
    AVATAR_ITEM_MANA_MANIA = 29,            // the amount is the time left with unlimited juju, in seconds
    AVATAR_ITEM_COUNT = 30
};

// AvatarItemDef::flags and AvatarWheelItem::flags. No item has STAYS_CARRIED, THROWN, RELEASED, TIMED, ON_WHEEL or SPECIAL.
enum AvatarItemFlags {
    AVATAR_ITEM_IN_HAND = 0x1,
    AVATAR_ITEM_KEEP = 0x2,                 // goes back to its slot when it is put away
    AVATAR_ITEM_STAYS_CARRIED = 0x4,        // the pickup is only hidden while the item is in the hand
    AVATAR_ITEM_SHOW = 0x10,                // shown in the HUD
    AVATAR_ITEM_THROWN = 0x20,              // leaves the hand as a missile
    AVATAR_ITEM_RELEASED = 0x40,            // leaves the hand as the pickup, which shows up again there
    AVATAR_ITEM_NOT_IN_WATER = 0x80,        // put away when the avatar starts to swim
    AVATAR_ITEM_GUISE = 0x100,
    AVATAR_ITEM_USE_AT_ONCE = 0x200,        // with IN_HAND or GUISE: when it is picked up
    AVATAR_ITEM_TIMED = 0x400,              // a guise for 5 seconds
    AVATAR_ITEM_ON_WHEEL = 0x1000,          // can be selected
    AVATAR_ITEM_LIMITED = 0x2000,           // no more than the maximum
    AVATAR_ITEM_SPECIAL = 0x4000,           // sets CPickup::exclusive of the pickup
    AVATAR_ITEM_USED_BY_SHOT = 0x8000       // the shot empties the hand
};

// What an item is, table kAvatarItemDefs.
struct AvatarItemDef {
    U32 flags;
    S32 icon;
    char pickupSound[50];                   // 0x08
    char useSound[50];                      // 0x3A
    char pickupEffect[50];                  // 0x6C
    char useEffect[50];                     // 0x9E
};
SIZE_CHECK(AvatarItemDef, 0xD0);
OFFSET_CHECK(AvatarItemDef, useEffect, 0x9E);

struct AvatarItemSlot {
    F32 amount;
    U32 flags;                              // variants that were collected
    F32 max;
};
SIZE_CHECK(AvatarItemSlot, 0xC);

// Item of the wheel. The first item of a row stands for none.
struct AvatarWheelItem {
    U32 flags;                              // AvatarItemFlags
    S32 icon;                               // -1 for none
    F32 cost;                               // in juju, shown next to the icon
};
SIZE_CHECK(AvatarWheelItem, 0xC);
enum { AVATAR_WHEEL_A_COUNT = 1, AVATAR_WHEEL_B_COUNT = 2 };

// The items of the avatar (descriptive name, the scripts call it Inventory). The vtable is 0x8036E050.
struct AvatarInventory {
    S32 endlessJuju;                    // always 0
    S32 pending;                        // 0x4, item to show in the HUD, 0 for none
    S32 shown;                          // 0x8, item that the HUD shows
    F32 shownAmount;                    // 0xC
    F32 showTime;                       // 0x10, seconds left
    F32 guiseTime;                      // 0x14, seconds until a timed guise ends
    AvatarItemSlot slots[AVATAR_ITEM_COUNT];    // 0x18
    AvatarItemSlot rowA[AVATAR_WHEEL_A_COUNT];  // 0x180, items of the wheel
    AvatarItemSlot rowB[AVATAR_WHEEL_B_COUNT];  // 0x18C
    GP(const AvatarItemDef) defs;             // 0x1A4
    GP(const AvatarWheelItem) wheelA;         // 0x1A8, tables of the two rows of the item wheel
    GP(const AvatarWheelItem) wheelB;         // 0x1AC
    S32 handItem;                       // 0x1B0, Avatar__CheckForInventoryHandItem
    U32 handFlags;                      // 0x1B4
    S32 guise;                          // 0x1B8, item, Avatar__IsCurrentGuise
    U32 guiseFlags;                     // 0x1BC
    S32 itemToPlace;                    // 0x1C0, what ShowPlaceObject takes into the hand at a shrine
    S32 lastWeaponItem;                 // 0x1C4, the last of thwark, bolas and claws in the hand
    S32 selectedA;                      // 0x1C8, in the wheel
    S32 selectedB;                      // 0x1CC
    S32 shownA;                         // 0x1D0, last item of each row that ShowItemA or ShowItemB showed
    S32 shownB;                         // 0x1D4
    F32 showDelayA;                     // 0x1D8, seconds until the selected item is shown, while it is not shownA
    F32 showDelayB;                     // 0x1DC
    S32 useRowA;                        // 0x1E0, the wheel turns in row A, 0: in row B
    S32 unk_1E4;                        // 0x1E4, set to 0, never read
    S32 unk_1E8;                        // 0x1E8, the same
    char unk_1EC[0xC];
    GP(char) marker;                    // 0x1F8, id of an Emitter, in the right hand while it holds a magic sphere
    Vec3f markerPos;                    // 0x1FC
    S32 levelGuise;                     // 0x208, form for a whole level: it costs no juju
    U32 markerBlink;                    // 0x20C, changes in every frame with the shift button held; never read
    S32 alchemyHintShown;               // 0x210
    S32 scrollHintShown;                // 0x214
    S32 powersAllowed;                  // 0x218, off in levels without the HUD
    GP(CAvatar) avatar;                 // 0x21C

#ifdef UNIT_COPIES
    float GetAmount(int item);          // 0x80182684
#endif
    // vtable pointer at 0x220

    AvatarInventory();                                  // 0x8011A688
    ~AvatarInventory();                                 // 0x8011A6FC, not virtual
    virtual int GetSaveSize();                                              // slot 0, 0x8011C6E4
    virtual void Save(void* data, int save);                                // slot 1, 0x8011C704

    // Is the item in the hand or worn, or is some of it left?
    int Has(int item)
    {
        int has = 0;
        if (handItem == item || guise == item || !(slots[item].amount <= 0.0f)) has = 1;
        return has;
    }
    float JujuShare(float max) { return slots[AVATAR_ITEM_JUJU].amount / max; }
#ifdef UNIT_COPIES       // see game/unit.h
    // Retail has the constants of these members; its linker dropped the code, which is a guess here.
    int Dropped1() { return slots[AVATAR_ITEM_JUJU].amount < 2000.0f; }
    void Dropped2() { slots[AVATAR_ITEM_JUJU].max = 2000.0f; }
    void Dropped3() { slots[AVATAR_ITEM_JUJU].max = 1000.0f; }
    void Dropped4() { showDelayA = 1.0f; showTime = 0.0f; }
    void Dropped5() { showDelayB = 1.0f; showTime = 0.0f; }
    bool Dropped6(int item) { return slots[item].amount > 0.0f; }
    void Dropped7(int item) { slots[item].amount = 0.0f; }
#endif
};
SIZE_CHECK(AvatarInventory, 0x224);
OFFSET_CHECK(AvatarInventory, rowB, 0x18C);
OFFSET_CHECK(AvatarInventory, marker, 0x1F8);
#ifdef UNIT_COPIES       // see game/unit.h
// How much of an item the avatar has. The files call the first one, which calls the copy of the second.
extern "C" inline float AvatarInventory__GetAmount(AvatarInventory* self, int item) { return self->GetAmount(item); }
inline float AvatarInventory::GetAmount(int item) { return slots[item].amount; }
#endif

#endif
