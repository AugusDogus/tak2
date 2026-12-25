// The items of the avatar: what it collects, takes in the hand and turns into, the juju power, and the wheel to choose from.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/engine.h"
#include "game/events.h"
#include "game/level.h"
#include "game/offset.h"
#include "game/pickups.h"
#include "game/script.h"
#include "game/texture.h"
#include "game/world.h"
#include "game/inline/avatar_helpers.h"
#include "game/inline/helpers.h"

// Weapon types of the items.
enum {
    WEAPON_THWARK = 3,
    WEAPON_TIKI = 4,
    WEAPON_BOLA_HEAD = 5,
    WEAPON_SUN_SPRITE = 0x23,
    WEAPON_BOLAS_AvatarInventory = 0x24,
    WEAPON_MAGIC_SPHERE = 0x35,
    WEAPON_CLAWS = 0x54
};

enum { ANIM_CARRY = 0x3E8001A, ANIM_SQUIRREL = 0x3E8001D };

static const float kMaxJuju = 2000.0f;
static const float kNormalMaxJuju = 1000.0f;

// What a saved game keeps of the items.
struct AvatarInventorySave {
    S32 handItem;
    S32 guise;
    S32 itemToPlace;
    S32 lastWeaponItem;
    AvatarItemSlot slots[AVATAR_ITEM_COUNT];    // 0x10
    AvatarItemSlot rowA[AVATAR_WHEEL_A_COUNT];  // 0x178
    AvatarItemSlot rowB[AVATAR_WHEEL_B_COUNT];
    U32 handFlags;                      // 0x19C
    U32 guiseFlags;
    S32 selectedA;
    S32 selectedB;
    S32 useRowB;
    S32 alchemyHintShown;               // 0x1B0
    S32 scrollHintShown;
    S32 unk_1B8[2];
};
SIZE_CHECK(AvatarInventorySave, 0x1C0);

extern "C" {
extern char AvatarInventory__vtable[] asm("_vt.15AvatarInventory");

int PlaySoundOn(const char* name, CActor* actor, S32* handle) asm("Sfx__Play3DDefault");   // volume and pitch are not passed
int PlaySoundAt(const char* name, const Vec3f* pos, int, int) asm("Sound__Play3D");
}

// What the items are, in the order of AvatarItem.
static const AvatarItemDef kAvatarItemDefs[AVATAR_ITEM_COUNT] = {
    { 0, -1 },   // AVATAR_ITEM_NONE
    { AVATAR_ITEM_IN_HAND | AVATAR_ITEM_KEEP, -1 },   // 1
    { AVATAR_ITEM_IN_HAND | AVATAR_ITEM_KEEP, -1 },   // 2
    { AVATAR_ITEM_SHOW, -1 },   // AVATAR_ITEM_FEATHERS
    { AVATAR_ITEM_KEEP | AVATAR_ITEM_SHOW | 0x8, 0 },   // AVATAR_ITEM_TIKI
    { AVATAR_ITEM_KEEP, -1 },   // AVATAR_ITEM_THWARK
    { AVATAR_ITEM_KEEP, -1 },   // AVATAR_ITEM_BOLAS
    { AVATAR_ITEM_KEEP, -1 },   // 7
    { AVATAR_ITEM_IN_HAND | AVATAR_ITEM_USED_BY_SHOT, -1 },   // AVATAR_ITEM_SUN_SPRITE
    { AVATAR_ITEM_NOT_IN_WATER | AVATAR_ITEM_GUISE | AVATAR_ITEM_USE_AT_ONCE, -1, "tak_animal_poof", "tak_animal_poof", "Tak2Bear", "Tak2Bear" },   // AVATAR_ITEM_BEAR
    { AVATAR_ITEM_NOT_IN_WATER | AVATAR_ITEM_GUISE | AVATAR_ITEM_USE_AT_ONCE, -1, "tak_animal_poof", "tak_animal_poof", "Tak2Squirrel", "Tak2Squirrel" },   // AVATAR_ITEM_SQUIRREL
    { AVATAR_ITEM_GUISE | AVATAR_ITEM_USE_AT_ONCE, -1, "tak_animal_poof", "tak_animal_poof", "Tak2Frog", "Tak2Frog" },   // AVATAR_ITEM_FROG
    { AVATAR_ITEM_NOT_IN_WATER | AVATAR_ITEM_GUISE | AVATAR_ITEM_USE_AT_ONCE, -1, "tak_animal_poof", "tak_animal_poof", "Tak2Boar", "Tak2Boar" },   // AVATAR_ITEM_BOAR
    { AVATAR_ITEM_IN_HAND | AVATAR_ITEM_USED_BY_SHOT, -1 },   // AVATAR_ITEM_MAGIC_SPHERE
    { AVATAR_ITEM_GUISE | AVATAR_ITEM_USE_AT_ONCE, -1, "tak_respawn", "tak_respawn", "TakAppear", "TakAppear" },   // AVATAR_ITEM_CHICKEN_SUIT
    { AVATAR_ITEM_SHOW, 7 },   // AVATAR_ITEM_ALCHEMY_ANIMAL
    { AVATAR_ITEM_SHOW, 8 },   // AVATAR_ITEM_ALCHEMY_MINERAL
    { AVATAR_ITEM_SHOW, 9 },   // AVATAR_ITEM_ALCHEMY_VEGETABLE
    { AVATAR_ITEM_SHOW, -1 },   // AVATAR_ITEM_SCROLLS_A
    { AVATAR_ITEM_SHOW, -1 },   // AVATAR_ITEM_SCROLLS_B
    { AVATAR_ITEM_SHOW | AVATAR_ITEM_LIMITED, -1 },   // AVATAR_ITEM_JUJU
    { AVATAR_ITEM_KEEP | AVATAR_ITEM_SHOW, -1 },   // AVATAR_ITEM_BOLA_HEAD
    { AVATAR_ITEM_SHOW, 20 },   // AVATAR_ITEM_RIFT_PIECE
    { AVATAR_ITEM_GUISE | AVATAR_ITEM_USE_AT_ONCE, -1, "tak_respawn", "tak_respawn", "TakAppear", "TakAppear" },   // AVATAR_ITEM_GUARDIAN
    { AVATAR_ITEM_GUISE | AVATAR_ITEM_USE_AT_ONCE, -1, "tak_respawn", "tak_respawn", "TakAppear", "TakAppear" },   // AVATAR_ITEM_LOK
    { AVATAR_ITEM_GUISE | AVATAR_ITEM_USE_AT_ONCE, -1, "tak_respawn", "tak_respawn", "TakAppear", "TakAppear" },   // AVATAR_ITEM_JIBOLBA
    { AVATAR_ITEM_GUISE | AVATAR_ITEM_USE_AT_ONCE, -1, "tak_respawn", "tak_respawn", "TakAppear", "TakAppear" },   // AVATAR_ITEM_DEAD_JUJU
    { AVATAR_ITEM_GUISE | AVATAR_ITEM_USE_AT_ONCE, -1, "tak_respawn", "tak_respawn", "TakAppear", "TakAppear" },   // AVATAR_ITEM_TLALOC
    { AVATAR_ITEM_KEEP, -1 },   // AVATAR_ITEM_CLAWS
    { AVATAR_ITEM_SHOW | AVATAR_ITEM_USE_AT_ONCE, -1 },   // AVATAR_ITEM_MANA_MANIA
};

// What the avatar has at the start.
static const AvatarItemSlot kStartItems[AVATAR_ITEM_COUNT] = {
    { 1.0f, 0, 1.0f },   // AVATAR_ITEM_NONE
    { 1.0f, 0, 1.0f },   // 1
    { 2.0f, 0, 2.0f },   // 2
    { 0.0f, 0, 1.0f },   // AVATAR_ITEM_FEATHERS
    { 0.0f, 0, 0.0f },   // AVATAR_ITEM_TIKI
    { 1.0f, 0, 1.0f },   // AVATAR_ITEM_THWARK
    { 0.0f, 0, 1.0f },   // AVATAR_ITEM_BOLAS
    { 1.0f, 0, 1.0f },   // 7
    { 0.0f, 0, 1.0f },   // AVATAR_ITEM_SUN_SPRITE
    { 0.0f, 0, 1.0f },   // AVATAR_ITEM_BEAR
    { 0.0f, 0, 1.0f },   // AVATAR_ITEM_SQUIRREL
    { 0.0f, 0, 1.0f },   // AVATAR_ITEM_FROG
    { 0.0f, 0, 1.0f },   // AVATAR_ITEM_BOAR
    { 0.0f, 0, 0.0f },   // AVATAR_ITEM_MAGIC_SPHERE
    { 0.0f, 0, 1.0f },   // AVATAR_ITEM_CHICKEN_SUIT
    { 0.0f, 0, 0.0f },   // AVATAR_ITEM_ALCHEMY_ANIMAL
    { 0.0f, 0, 0.0f },   // AVATAR_ITEM_ALCHEMY_MINERAL
    { 0.0f, 0, 0.0f },   // AVATAR_ITEM_ALCHEMY_VEGETABLE
    { 0.0f, 0, 0.0f },   // AVATAR_ITEM_SCROLLS_A
    { 0.0f, 0, 0.0f },   // AVATAR_ITEM_SCROLLS_B
    { 500.0f, 0, 1000.0f },   // AVATAR_ITEM_JUJU
    { 0.0f, 0, 0.0f },   // AVATAR_ITEM_BOLA_HEAD
    { 0.0f, 0, 0.0f },   // AVATAR_ITEM_RIFT_PIECE
    { 0.0f, 0, 1.0f },   // AVATAR_ITEM_GUARDIAN
    { 0.0f, 0, 1.0f },   // AVATAR_ITEM_LOK
    { 0.0f, 0, 1.0f },   // AVATAR_ITEM_JIBOLBA
    { 0.0f, 0, 1.0f },   // AVATAR_ITEM_DEAD_JUJU
    { 0.0f, 0, 1.0f },   // AVATAR_ITEM_TLALOC
    { 0.0f, 0, 1.0f },   // AVATAR_ITEM_CLAWS
    { 0.0f, 0, 1.0f },   // AVATAR_ITEM_MANA_MANIA
};

// The items of the wheel and their names.
static const AvatarWheelItem kItemWheelA[AVATAR_WHEEL_A_COUNT] = { { 0, -1, 0.0f } };
static const AvatarWheelItem kItemWheelB[AVATAR_WHEEL_B_COUNT] = { { 0, -1, 0.0f }, { 0x800, -1, 10.0f } };
static GP(const char) gItemWheelNamesA[AVATAR_WHEEL_A_COUNT] = { "" };
static GP(const char) gItemWheelNamesB[AVATAR_WHEEL_B_COUNT] = { "", "Standard Juju" };

static inline float Amount(const AvatarInventory* self, int item) { return self->slots[item].amount; }
static inline bool Holds(const AvatarInventory* self, int item) { return self->handItem == item; }
// Is there one of the item, in one of the variants if any are given?
static inline bool HasItem(const AvatarInventory* self, int item, U32 flags)
{
    bool has = false;
    if (self->slots[item].amount > 0.0f && (!flags || (self->slots[item].flags & flags))) has = true;
    return has;
}
static inline bool HasFlags(const AvatarInventory* self, int item, U32 flags) { return (self->defs[item].flags & flags) == flags; }
static inline bool IsGuised(const AvatarInventory* self)
{
    bool guised = true;
    if (!self->guise) guised = false;
    return guised;
}
static inline void PlayPickupEffects(AvatarInventory* self, int item)
{
    if (strcasecmp(self->defs[item].pickupSound, "") != 0) PlaySoundOn(self->defs[item].pickupSound, self->avatar, 0);
    if (strcasecmp(self->defs[item].pickupEffect, "") != 0)
        ParticleEffect__Spawn(self->defs[item].pickupEffect, &self->avatar->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
}
static inline void PlayUseEffects(AvatarInventory* self, int item)
{
    if (strcasecmp(self->defs[item].useSound, "") != 0) PlaySoundOn(self->defs[item].useSound, self->avatar, 0);
    if (strcasecmp(self->defs[item].useEffect, "") != 0) {
        Vec3f* pos = &self->avatar->pos;
        ParticleEffect__Spawn(self->defs[item].useEffect, pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    }
}
static inline void EquipWeapon(AvatarInventory* self, int type, int hand)
{
    WeaponInventory__Add(&self->avatar->weapons.inventory, type);
    SelectWeapon(&self->avatar->weapons, type, hand);
    AvatarWeapons__Show(&self->avatar->weapons, 1);
}
static inline void Take(CPickup* pickup)
{
    pickup->taken = 1;
    CSimple__UpdateCollisionMask(pickup);
}

AvatarInventory::AvatarInventory()
{
    defs = kAvatarItemDefs;
    wheelA = kItemWheelA;
    wheelB = kItemWheelB;
    avatar = 0;
    endlessJuju = 0;
    unk_1E8 = 0;
    marker = 0;
    AvatarInventory__Reset(this);
}

extern "C" {
// Destructor.
void AvatarInventory__dtor(AvatarInventory* self, int flags)
{
    OFF(char*, self, 0x220) = AvatarInventory__vtable;
    if (flags & 1) operator delete(self);
}

// Does the avatar use its juju powers? That takes the shift button, input 10 or mana mania.
int AvatarInventory__WantsPower(AvatarInventory* self)
{
    if (self->avatar->powerLevel > 0) {
        if (!self->powersAllowed) return 0;
        if (AvatarInput__IsShiftHeld(self->avatar->input) || AvatarInput__IsHeld(self->avatar->input, 10)
            || !(__builtin_fabsf(self->slots[AVATAR_ITEM_MANA_MANIA].amount) < 1e-7f))
            return 1;
    }
    return 0;
}

// Back to the items of a new game. The slots of the wheel are not changed.
void AvatarInventory__Reset(AvatarInventory* self)
{
    AvatarItemSlot* slots = self->slots;
    for (int i = 0; i < AVATAR_ITEM_COUNT; i++) slots[i] = kStartItems[i];
    self->handItem = 0;
    self->guise = 0;
    self->guiseFlags = 0;
    self->levelGuise = 0;
    self->selectedA = 0;
    self->selectedB = 1;
    self->nextA = 0;
    self->nextB = 1;
    self->useRowB = 1;
    self->unk_1E4 = 0;
    self->pending = 0;
    self->shown = 0;
    self->showTime = 0.0f;
    self->guiseTime = 0.0f;
    self->lastWeaponItem = 0;
    self->alchemyHintShown = 0;
    self->powersAllowed = 1;
    self->scrollHintShown = 0;
    self->shownAmount = 0.0f;
}

void AvatarInventory__SetAvatar(AvatarInventory* self, CAvatar* avatar) { self->avatar = avatar; }

// Takes a weapon in the hand again, puts away everything else, and ends the guise without changing the model.
void AvatarInventory__RestoreHandItem(AvatarInventory* self)
{
    if (Holds(self, 2) || Holds(self, 1) || Holds(self, AVATAR_ITEM_THWARK))
        AvatarInventory__SetHandItem(self, self->handItem, self->handFlags, 1);
    else
        AvatarInventory__ClearHand(self, 0);
    self->unk_1E8 = 0;
    self->marker = 0;
    self->markerBlink = 0;
    self->guise = 0;
}

// Turns the item wheel, step is -1 or 1. The other row follows when a row has nothing or is at its end. The selected item
// is shown with its name and the number of feathers. Returns whether there is one.
int AvatarInventory__TurnWheel(AvatarInventory* self, int step)
{
    S32 wrapped = 0;
    int a, b;
    if (self->useRowB) {
        a = AvatarInventory__NextItemA(self, step, &wrapped);
        if (!a || wrapped) {
            self->useRowB = 0;
            b = AvatarInventory__NextItemB(self, step, &wrapped);
            if (b) a = 0;
        } else {
            b = 0;
        }
    } else {
        b = AvatarInventory__NextItemB(self, step, &wrapped);
        if (!b || wrapped) {
            self->useRowB = 1;
            a = AvatarInventory__NextItemA(self, step, &wrapped);
            if (a) b = 0;
        } else {
            a = 0;
        }
    }
    if (a != self->selectedA || b != self->selectedB) {
        if (step < 0) Sfx__Play2D("menu_left", 0.8f, 0, 0.0f);
        else Sfx__Play2D("menu_right", 0.8f, 0, 0.0f);
    }
    self->selectedB = b;
    self->selectedA = a;
    if (b) {
        ItemDisplay__ShowPicture(self->avatar, self->avatar->playerIndex, kItemWheelB[b].icon, (U32)kItemWheelB[b].cost, gItemWheelNamesB[self->selectedB], 0);
        ItemDisplay__ShowIcon(self->avatar, self->avatar->playerIndex, kAvatarItemDefs[AVATAR_ITEM_FEATHERS].icon, (U32)self->slots[AVATAR_ITEM_FEATHERS].amount, 1);
        self->showTime = 5.0f;
    } else if (a) {
        ItemDisplay__ShowPicture(self->avatar, self->avatar->playerIndex, kItemWheelA[a].icon, (U32)kItemWheelA[a].cost, gItemWheelNamesA[self->selectedA], 0);
        ItemDisplay__ShowIcon(self->avatar, self->avatar->playerIndex, kAvatarItemDefs[AVATAR_ITEM_FEATHERS].icon, (U32)self->slots[AVATAR_ITEM_FEATHERS].amount, 1);
        self->showTime = 5.0f;
    }
    int any = 0;
    if (b || a) any = 1;
    return any;
}

// The next item of row A, which has none.
int AvatarInventory__NextItemA(AvatarInventory* self, int step, S32* wrapped) { return 0; }

// The next item of row B, 0 for none. Sets *wrapped at the end of the row.
int AvatarInventory__NextItemB(AvatarInventory* self, int step, S32* wrapped)
{
    int item = self->selectedB;
    int found = 0;
    for (int n = 1; n < AVATAR_WHEEL_B_COUNT; n++) {
        item += step;
        if (item >= AVATAR_WHEEL_B_COUNT) {
            item = 1;
            *wrapped = 1;
        }
        if (item <= 0) {
            item = AVATAR_WHEEL_B_COUNT - 1;
            *wrapped = 1;
        }
        if ((kItemWheelB[item].flags & AVATAR_ITEM_ON_WHEEL) && self->rowB[item].amount > 0.0f) {
            found = 1;
            break;
        }
    }
    if (found) return item;
    return 0;
}

// Selects an item of row B if the avatar has one.
void AvatarInventory__SelectItemB(AvatarInventory* self, int item)
{
    if ((kItemWheelB[item].flags & AVATAR_ITEM_ON_WHEEL) && self->rowB[item].amount > 0.0f) {
        self->selectedB = item;
        self->selectedA = 0;
        self->useRowB = 0;
        AvatarInventory__ShowItemB(self, item);
    }
}

// Shows an item of row B in the HUD.
void AvatarInventory__ShowItemB(AvatarInventory* self, int item)
{
    ItemDisplay__ShowPicture(self->avatar, self->avatar->playerIndex, kItemWheelB[item].icon, (U32)kItemWheelB[item].cost, gItemWheelNamesB[item], 0);
    ItemDisplay__ShowIcon(self->avatar, self->avatar->playerIndex, kAvatarItemDefs[AVATAR_ITEM_FEATHERS].icon, (U32)self->slots[AVATAR_ITEM_FEATHERS].amount, 1);
    self->showTime = 5.0f;
    self->nextB = item;
    self->nextTimeB = 10.0f;
}

// Selects an item of row A if the avatar has one.
void AvatarInventory__SelectItemA(AvatarInventory* self, int item)
{
    if ((kItemWheelA[item].flags & AVATAR_ITEM_ON_WHEEL) && self->rowA[item].amount > 0.0f) {
        self->selectedA = item;
        self->selectedB = 0;
        self->useRowB = 1;
        AvatarInventory__ShowItemA(self, item);
    }
}

// Shows an item of row A in the HUD.
void AvatarInventory__ShowItemA(AvatarInventory* self, int item)
{
    ItemDisplay__ShowPicture(self->avatar, self->avatar->playerIndex, kItemWheelA[item].icon, (U32)kItemWheelA[item].cost, gItemWheelNamesA[item], 0);
    ItemDisplay__ShowIcon(self->avatar, self->avatar->playerIndex, kAvatarItemDefs[AVATAR_ITEM_FEATHERS].icon, (U32)self->slots[AVATAR_ITEM_FEATHERS].amount, 1);
    self->showTime = 5.0f;
    self->nextA = item;
    self->nextTimeA = 10.0f;
}

// One more of an item of row B. The number that was collected is also counted in the persistent data, under its name.
void AvatarInventory__AddItemB(AvatarInventory* self, int item)
{
    self->rowB[item].amount += 1.0f;
    CPersistentData__AddInt(&gGame->persistentData, gItemWheelNamesB[item], 1);
    AvatarInventory__SelectItemB(self, item);
    AvatarInventory__ShowItemB(self, item);
    self->useRowB = 0;
}

// The same for row A.
void AvatarInventory__AddItemA(AvatarInventory* self, int item)
{
    self->rowA[item].amount += 1.0f;
    CPersistentData__AddInt(&gGame->persistentData, gItemWheelNamesA[item], 1);
    AvatarInventory__SelectItemA(self, item);
    AvatarInventory__ShowItemA(self, item);
    self->useRowB = 1;
}

// The item of a pickup by the name of its row in the pickup table, -1 if there is no such row.
int PickupIdFromName(AvatarInventory* self, const char* name)
{
    if (name && *name) {
        const char* row;
        for (int i = 0; strcasecmp(row = kPickupTable[i].name, "none"); i++) {
            if (!strcasecmp(row, name)) return kPickupTable[i].inventoryId;
        }
    }
    return -1;
}

// Pays for a power with juju. Returns 0 if there is not enough, then all of it is gone. The animal guises cannot pay
// unless `always` is set.
int AvatarInventory__PayJuju(AvatarInventory* self, int always, float amount)
{
    if (always || !(self->guise >= AVATAR_ITEM_BEAR && self->guise <= AVATAR_ITEM_BOAR)) {
        if (amount <= self->slots[AVATAR_ITEM_JUJU].amount) {
            AvatarInventory__TakeJuju(self, amount);
            return 1;
        }
        AvatarInventory__TakeJuju(self, self->slots[AVATAR_ITEM_JUJU].amount);
    }
    return 0;
}
}

// Changes of an amount for AvatarInventory__AddJuju and AvatarInventory__TakeJuju. `offset` is that of the slot in bytes. The
// writes to the parameters at the end keep the compiler from putting in their constants.
static inline F32* Amounts(AvatarInventory* self) { return &self->slots[0].amount; }
static inline F32* Maxima(AvatarInventory* self) { return &self->slots[0].max; }
static inline void AddTo(AvatarInventory* self, int offset, float amount, int raiseMax, int item)
{
    float now = OFF(F32, Amounts(self), offset) + amount;
    OFF(F32, Amounts(self), offset) = now;
    float max = OFF(F32, Maxima(self), offset);
    if (now > max) {
        if (raiseMax) {
            float limit = kMaxJuju;
            float raised = max + (now - max);
            OFF(F32, Maxima(self), offset) = raised;
            if (raised > limit) {
                OFF(F32, self->slots, offset) = limit;
                OFF(F32, Maxima(self), offset) = limit;
            }
        }
        if (Amounts(self)[item * 3] > Maxima(self)[item * 3]) Amounts(self)[item * 3] = Maxima(self)[item * 3];
    }
    offset = -1;
}
static inline void Collect(AvatarInventory* self, int item, float amount, int raiseMax)
{
    AddTo(self, item * sizeof(AvatarItemSlot), amount, raiseMax, item);
    PlayPickupEffects(self, item);
    item = -1;
}
static inline void TakeFrom(AvatarInventory* self, int offset, float amount)
{
    float now = OFF(F32, Amounts(self), offset);
    if (now < amount) OFF(F32, Amounts(self), offset) = 0.0f;
    else OFF(F32, Amounts(self), offset) = now - amount;
    offset = -1;
}
static inline void LowerMax(AvatarInventory* self, int item, float amount)
{
    float max = Maxima(self)[item * 3];
    if (max > kNormalMaxJuju) {
        max = max - amount;
        Maxima(self)[item * 3] = max;
        if (max < kNormalMaxJuju) Maxima(self)[item * 3] = kNormalMaxJuju;
    }
    item = -1;
}
static inline void Spend(AvatarInventory* self, int item, float amount)
{
    PlayUseEffects(self, item);
    TakeFrom(self, item * sizeof(AvatarItemSlot), amount);
    LowerMax(self, item, amount);
    item = -1;
}

extern "C" {
// Adds juju. With raiseMax the maximum grows with it, up to 2000.
void AvatarInventory__AddJuju(AvatarInventory* self, int raiseMax, float amount)
{
    Collect(self, AVATAR_ITEM_JUJU, amount, raiseMax);
}

// Takes juju away. A maximum above 1000 shrinks by the same amount.
void AvatarInventory__TakeJuju(AvatarInventory* self, float amount)
{
    if (amount == 0.0f) return;
    Spend(self, AVATAR_ITEM_JUJU, amount);
}

// Runs in every frame: mana mania, the end of a timed guise, the HUD, and the effect at the bone of a magic sphere.
int AvatarInventory__Update(AvatarInventory* self)
{
    float dt = gTime.dt;
    if (AvatarInput__IsShiftHeld(self->avatar->input)) self->markerBlink ^= 1;
    if (!(__builtin_fabsf(Amount(self, AVATAR_ITEM_MANA_MANIA)) < 1e-7f)) {
        self->slots[AVATAR_ITEM_JUJU].max = self->slots[AVATAR_ITEM_JUJU].amount = kMaxJuju;
        AvatarInventory__UseItem(self, AVATAR_ITEM_MANA_MANIA, 0, Min(gTime.dt, Amount(self, AVATAR_ITEM_MANA_MANIA)));
    }
    if (self->showTime > 0.0f) {
        self->showTime -= dt;
        if (self->showTime < 0.0f) {
            self->showTime = 0.0f;
            self->pending = 0;
        }
    }
    if (self->guiseTime > 0.0f && self->avatar->mode != AVATAR_MODE_INTERACT && self->avatar->ts->threads[0]->label != 0x200) {
        Approach(self->guiseTime, 0.0f, gTime.dt);
        if (self->guiseTime == 0.0f) {
            PlaySoundAt("tak_to_gremlin", &self->avatar->pos, 0, 0);
            ParticleEffect__Spawn("2TAK_CHANGE", &self->avatar->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
            AvatarInventory__UseItem(self, self->guise, 0, 1.0f);
        }
    }
    if (self->pending != self->shown || !(__builtin_fabsf(Amount(self, self->pending) - self->shownAmount) < 1e-7f)) {
        ItemDisplay__ShowIcon(self->avatar, self->avatar->playerIndex, kAvatarItemDefs[self->pending].icon,
            (self->defs[self->pending].flags & AVATAR_ITEM_SHOW) ? (U32)Amount(self, self->pending) : 0, 0);
        self->shown = self->pending;
        self->shownAmount = Amount(self, self->pending);
    }
    if (self->endlessJuju) fn_8004FD84(self->avatar, self->avatar->playerIndex);
    else fn_8004FD80(self->avatar, self->avatar->playerIndex);
    if (self->nextB != self->selectedB) {
        self->nextTimeB -= dt;
        if (self->nextTimeB < 0.0f) AvatarInventory__ShowItemB(self, self->selectedB);
    }
    if (self->nextA != self->selectedA) {
        self->nextTimeA -= dt;
        if (self->nextTimeA < 0.0f) AvatarInventory__ShowItemA(self, self->selectedA);
    }
    ItemDisplay__Draw();
    if (self->handItem == AVATAR_ITEM_MAGIC_SPHERE && (self->avatar->ts->flags & 1) == 0) {
        const char* name = "Sphere";
        self->markerPos = CActor__GetBonePos(self->avatar, self->avatar->rightHandBone);
        Vec3f& pos = self->markerPos;
        pos.y += 0.1f;
        if (!self->marker) self->marker = (char*)ParticleEmitter__Create(name, &pos, 0, 0, 0, 0, 0, 0, -1);
    } else if (self->marker) {
        ParticleEmitter__Kill((U32)self->marker);
        self->marker = 0;
    }
}

#ifdef WHOLE_UNIT
// Not in retail: its linker dropped what nothing calls, but kept the constant. The code is a guess.
int AvatarInventory__Dropped(AvatarInventory* self, int item) { return self->slots[item].amount > 0.0f; }
#endif

// Takes an item from its slot into the hand. Returns 0 if there is none.
int AvatarInventory__TakeInHand(AvatarInventory* self, int item, U32 flags)
{
    if (!HasItem(self, item, flags)) return 0;
    AvatarInventory__EmptyHand(self, 0);
    AvatarInventory__UseInHand(self, item, flags);
    return 1;
}

// Empties the hand. Returns 0 if the item was dropped, 1 if it went back to its slot or there was none.
int AvatarInventory__EmptyHand(AvatarInventory* self, int)
{
    int item = self->handItem;
    if (item) {
        if (!(self->defs[item].flags & AVATAR_ITEM_KEEP)) {
            AvatarInventory__ClearHand(self, 0);
            return 0;
        }
        AvatarInventory__PutBackHandItem(self);
    }
    return 1;
}

// Uses up one of an item and puts it in the hand.
void AvatarInventory__UseInHand(AvatarInventory* self, int item, U32 flags)
{
    AvatarInventory__UseItem(self, item, flags, 1.0f);
    AvatarInventory__SetHandItem(self, item, flags, 0);
}

// Puts the item in the hand back into its slot.
void AvatarInventory__PutBackHandItem(AvatarInventory* self)
{
    self->slots[self->handItem].amount += 1.0f;
    self->slots[self->handItem].flags |= self->handFlags;
    AvatarInventory__ClearHand(self, 0);
}

// Gives the avatar items, with the flags of their variants. Returns 0 if a limited item is full already.
int AvatarInventory__AddItem(AvatarInventory* self, int item, U32 flags, float amount)
{
    if ((self->defs[item].flags & AVATAR_ITEM_LIMITED) && self->slots[item].amount >= self->slots[item].max) return 0;
    PlayPickupEffects(self, item);
    self->slots[item].amount += amount;
    switch ((U32)item) {
    case AVATAR_ITEM_ALCHEMY_ANIMAL:
    case AVATAR_ITEM_ALCHEMY_MINERAL:
    case AVATAR_ITEM_ALCHEMY_VEGETABLE:
        if (!self->alchemyHintShown && Level() > LEVEL_ST1N1) {
            self->alchemyHintShown = 1;
            CWorld__PlayVoiceOver(gWorld, "JIB_1060", 2);
        }
        break;
    case AVATAR_ITEM_SCROLLS_A:
        if (!self->scrollHintShown && Level() > LEVEL_ST1N1) {
            self->scrollHintShown = 1;
            CWorld__PlayVoiceOver(gWorld, "DY2_570", 2);
        }
        break;
    }
    if ((self->defs[item].flags & AVATAR_ITEM_LIMITED) && self->slots[item].amount >= self->slots[item].max)
        self->slots[item].amount = self->slots[item].max;
    self->slots[item].flags |= flags;
    if (self->defs[item].flags & AVATAR_ITEM_SHOW) {
        self->pending = item;
        self->showTime = 3.0f;
    }
    if (self->defs[item].flags & AVATAR_ITEM_USE_AT_ONCE) {
        if (self->defs[item].flags & AVATAR_ITEM_GUISE) AvatarInventory__SetGuise(self, item, flags, 0);
        if (self->defs[item].flags & AVATAR_ITEM_IN_HAND) AvatarInventory__TakeInHand(self, item, flags);
    }
    if (self->defs[item].flags & AVATAR_ITEM_TIMED) {
        self->guiseTime = 5.0f;
        self->avatar->invulnerableTime = 5.0f;
    }
    return 1;
}

// Uses items up, and takes the given variants away. Using up the guise that the avatar wears ends it.
void AvatarInventory__UseItem(AvatarInventory* self, int item, U32 flags, float amount)
{
    if (amount == 0.0f) return;
    PlayUseEffects(self, item);
    if (item == self->guise) {
        AvatarInventory__SetGuise(self, 0, 0, 1);
        self->guiseTime = 0.0f;
        return;
    }
    if (self->slots[item].amount < amount) self->slots[item].amount = 0.0f;
    else self->slots[item].amount -= amount;
    self->slots[item].flags &= ~flags;
    if (self->defs[item].flags & AVATAR_ITEM_SHOW) {
        self->pending = item;
        self->showTime = 3.0f;
    }
}

// Empties the hand without giving the item back. A carried pickup is put down in front of the hand, or removed.
void AvatarInventory__ClearHand(AvatarInventory* self, int remove)
{
    switch ((U32)self->handItem) {
    case AVATAR_ITEM_NONE:
    case AVATAR_ITEM_FEATHERS:
    case AVATAR_ITEM_JUJU:
        break;
    case AVATAR_ITEM_THWARK:
        Avatar__ShowWeaponBone(self->avatar, WEAPON_THWARK, 0);
        break;
    case AVATAR_ITEM_BOLAS:
        Avatar__ShowWeaponBone(self->avatar, WEAPON_BOLAS_AvatarInventory, 0);
        break;
    case AVATAR_ITEM_CLAWS:
        Avatar__ShowWeaponBone(self->avatar, WEAPON_CLAWS, 0);
        break;
    case AVATAR_ITEM_SUN_SPRITE:
    case AVATAR_ITEM_MAGIC_SPHERE:
        if (self->avatar->carried) {
            if (remove) {
                CActor__MarkForDeath(self->avatar->carried, 0.0f);
            } else {
                Vec3f offset(-0.2f, 0.0f, 0.1f);
                self->avatar->carried->pos = AvatarWeapons__GetWeaponPos(&self->avatar->weapons) + offset * self->avatar->rot;
                self->avatar->carried->OnMoved();
                self->avatar->carried->UpdateInstanceMatrix();
                CPickup__Release((CPickup*)self->avatar->carried, self->avatar);
            }
            self->avatar->carried = 0;
        }
    case AVATAR_ITEM_TIKI:
    case AVATAR_ITEM_BOLA_HEAD:
        AvatarWeapons__Hide(&self->avatar->weapons, 0);
        SelectWeapon(&self->avatar->weapons, kWeaponNone, 1);
        break;
    }
    self->handItem = 0;
    self->pending = 0;
    if (!IsGuised(self)) CAvatar__StopOverlayAnimation(self->avatar, ANIM_CARRY);
}

// Puts an item in the hand. `again` is set when it is there already; otherwise the old one goes back to its slot first,
// even if it is not one that is kept.
int AvatarInventory__SetHandItem(AvatarInventory* self, U32 item, int flags, int again)
{
    if (!again) AvatarInventory__PutBackHandItem(self);
    self->handItem = item;
    self->handFlags = flags;
    int weapon = -1;
    int carry = 0;
    int animation = 0;
    float blend = 0.0f;
    switch (item) {
    case AVATAR_ITEM_NONE:
        break;
    case AVATAR_ITEM_THWARK:
        weapon = WEAPON_THWARK;
        EquipWeapon(self, WEAPON_THWARK, 0xF);
        Avatar__ShowWeaponBone(self->avatar, WEAPON_THWARK, 1);
        self->lastWeaponItem = AVATAR_ITEM_THWARK;
        break;
    case AVATAR_ITEM_BOLAS:
        weapon = WEAPON_BOLAS_AvatarInventory;
        EquipWeapon(self, WEAPON_BOLAS_AvatarInventory, 0x10);
        self->lastWeaponItem = AVATAR_ITEM_BOLAS;
        break;
    case AVATAR_ITEM_CLAWS:
        weapon = WEAPON_CLAWS;
        EquipWeapon(self, WEAPON_CLAWS, 0x18);
        self->lastWeaponItem = AVATAR_ITEM_CLAWS;
        break;
    case AVATAR_ITEM_TIKI: weapon = WEAPON_TIKI; blend = 0.2f; carry = 1; animation = ANIM_CARRY; break;
    case AVATAR_ITEM_BOLA_HEAD: weapon = WEAPON_BOLA_HEAD; blend = 0.2f; carry = 1; animation = ANIM_CARRY; break;
    case AVATAR_ITEM_MAGIC_SPHERE: weapon = WEAPON_MAGIC_SPHERE; blend = 0.2f; carry = 1; animation = ANIM_CARRY; break;
    case AVATAR_ITEM_SUN_SPRITE: weapon = WEAPON_SUN_SPRITE; blend = 0.2f; carry = 1; animation = ANIM_CARRY; break;
    default:
        break;
    }
    if (weapon != -1) EquipWeapon(self, weapon, 1);
    if (carry) {
        if (self->avatar->carried) Take((CPickup*)self->avatar->carried);
    }
    if (blend > 0.0f) {
        CAvatar__StartOverlayAnimation(self->avatar, animation, 0x1000);
        AnimPlayer__SetBlend(&self->avatar->ts->players[1], blend);
    }
    self->pending = self->handItem;
}

// Changes into the guise of an item, 0 for none, and uses up one of it. The old guise goes back to its slot if it is one
// that is kept, unless it is `spent`. Returns 0 if there is no such item or the model does not load.
int AvatarInventory__SetGuise(AvatarInventory* self, int item, U32 flags, int spent)
{
    if (item == self->guise && (!flags || flags == self->guiseFlags)) return 1;
    if (item && !HasItem(self, item, flags)) return 0;
    if (item != self->guise) {
        if (item == 0) {
            if (!AvatarGuises__Change(&self->avatar->guises, GUISE_NONE)) return 0;
        } else {
            int i;
            for (i = 0; i < GUISE_COUNT; i++) {
                if (AvatarGuises__GetItem(i) == item) {
                    if (!AvatarGuises__Change(&self->avatar->guises, i)) return 0;
                    break;
                }
            }
            if (i == GUISE_COUNT) return 0;
        }
    }
    if (!spent) {
        if (self->defs[self->guise].flags & AVATAR_ITEM_KEEP) {
            self->slots[self->guise].amount += 1.0f;
            self->slots[self->guise].flags |= self->guiseFlags;
        }
    }
    if (item) {
        self->slots[item].amount -= 1.0f;
        self->slots[item].flags &= ~flags;
    }
    self->guise = item;
    self->guiseFlags = flags;
    if (Level() != LEVEL_FINAL) CEventDispatcher__SendToAll(&gEvents, EVENT_TO_ACTORS | 0x101, &self->guise, (CActor*)self);
    AvatarStopLoopSfx(self->avatar, 0);
    if (self->avatar->mode == AVATAR_MODE_SWIM) CAvatar__StartAnimation(self->avatar, 0x600, 1, 1, 0, 1);
    else CAvatar__StartAnimation(self->avatar, 0x100, 1, 1, 0, 1);
    switch ((U32)self->guise) {
    case AVATAR_ITEM_SQUIRREL:
        CAvatar__StartOverlayAnimation(self->avatar, ANIM_SQUIRREL, 0x2524);
        self->avatar->forceAnimation = 1;
        HintTable__Show(&gGame->hints, 63, 3.0f, 1);
        break;
    case AVATAR_ITEM_BEAR:
        HintTable__Show(&gGame->hints, 65, 3.0f, 1);
        break;
    case AVATAR_ITEM_BOAR:
        HintTable__Show(&gGame->hints, 66, 3.0f, 1);
        break;
    case AVATAR_ITEM_FROG: {
        float health = self->avatar->health;
        if (Level() != LEVEL_D_FROGGER || health > 1.0f) HintTable__Show(&gGame->hints, 64, 3.0f, 1);
        break;
    }
    }
    return 1;
}

// Takes the item of the pickup that the avatar carries into the hand. The pickup is hidden if the item has
// AVATAR_ITEM_STAYS_CARRIED, otherwise it is removed.
void AvatarInventory__TakeCarried(AvatarInventory* self)
{
    CPickup__NotifyTaken((CPickup*)self->avatar->carried);
    Take((CPickup*)self->avatar->carried);
    AvatarInventory__SetHandItem(self, ((CPickup*)self->avatar->carried)->info->inventoryId, ((CPickup*)self->avatar->carried)->id, 0);
    if (!HasFlags(self->avatar->inventory, self->avatar->inventory->handItem, AVATAR_ITEM_STAYS_CARRIED)) {
        CActor__MarkForDeath(self->avatar->carried, 0.0f);
        self->avatar->carried = 0;
    } else {
        self->avatar->carried->Hide(1);
    }
}

void AvatarInventory__ClearRiftPieces(AvatarInventory* self) { self->slots[AVATAR_ITEM_RIFT_PIECE].amount = 0.0f; }

int AvatarInventory__SaveSize() { return sizeof(AvatarInventorySave); }
}

int AvatarInventory::GetSaveSize() { return AvatarInventory__SaveSize(); }

// Writes the items to data, or reads them back. An item in the hand that is kept is saved in its slot. After reading, the
// hand is empty and nothing is selected.
void AvatarInventory::Save(void* data, int save)
{
    AvatarInventorySave* record = (AvatarInventorySave*)data;
    int i;
    if (save) {
        int item = handItem;
        int putAway = 0;
        if (item && (defs[item].flags & AVATAR_ITEM_KEEP)) {
            putAway = 1;
            AvatarInventory__EmptyHand(this, 0);
        }
        for (i = 1; i < AVATAR_ITEM_COUNT; i++) record->slots[i] = slots[i];
        for (i = 1; i < AVATAR_WHEEL_B_COUNT; i++) record->rowB[i] = rowB[i];
        record->handItem = handItem;
        record->guise = guise;
        record->itemToPlace = itemToPlace;
        record->lastWeaponItem = lastWeaponItem;
        record->handFlags = handFlags;
        record->guiseFlags = guiseFlags;
        record->selectedA = selectedA;
        record->selectedB = selectedB;
        record->useRowB = useRowB;
        record->alchemyHintShown = alchemyHintShown;
        record->scrollHintShown = scrollHintShown;
        if (putAway) AvatarInventory__TakeInHand(this, item, 0);
    } else {
        for (i = 1; i < AVATAR_ITEM_COUNT; i++) slots[i] = record->slots[i];
        for (i = 1; i < AVATAR_WHEEL_B_COUNT; i++) rowB[i] = record->rowB[i];
        guise = record->guise;
        itemToPlace = record->itemToPlace;
        lastWeaponItem = record->lastWeaponItem;
        guiseFlags = record->guiseFlags;
        selectedA = 0;
        selectedB = 0;
        useRowB = 1;
        alchemyHintShown = record->alchemyHintShown;
        scrollHintShown = record->scrollHintShown;
        handItem = 0;
    }
    AvatarInventory::GetSaveSize();
}
