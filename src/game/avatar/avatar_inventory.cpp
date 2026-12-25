// The items of the avatar: what it collects, takes in the hand and turns into, the juju power, and the wheel to choose from.
#define OWNS_80119BE8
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

// More items of the avatar (AvatarItem).
enum {
    ITEM_FEATHERS = 3,
    ITEM_TIKI = 4,                      // carried, like ITEM_SUN_SPRITE, ITEM_MAGIC_SPHERE and ITEM_BOLA_HEAD
    ITEM_THWARK = 5,
    ITEM_BOLAS = 6,
    ITEM_SUN_SPRITE = 8,
    ITEM_MAGIC_SPHERE = 13,
    ITEM_ALCHEMY_ANIMAL = 15,
    ITEM_ALCHEMY_MINERAL = 16,
    ITEM_ALCHEMY_VEGETABLE = 17,
    ITEM_ALCHEMY_SCROLLS = 18,
    ITEM_BOLA_HEAD = 21,
    ITEM_RIFT_PIECE = 22,
    ITEM_CLAWS = 28,
    ITEM_MANA_MANIA = 29,               // the amount is the time left with unlimited juju, in seconds
    ITEM_COUNT = 30,
    WHEEL_A_COUNT = 1,                  // the first item of a row stands for none
    WHEEL_B_COUNT = 2
};

// More flags of an item (AvatarItemFlags).
enum {
    ITEM_IN_HAND = 0x1,
    ITEM_STAYS_CARRIED = 0x4,           // the pickup is only hidden while the item is in the hand; no item has it
    ITEM_GUISE = 0x100,
    ITEM_USE_AT_ONCE = 0x200,           // with ITEM_IN_HAND or ITEM_GUISE: when it is picked up
    ITEM_TIMED = 0x400,
    ITEM_ON_WHEEL = 0x1000              // can be selected
};

// Weapon types of the items.
enum {
    WEAPON_THWARK = 3,
    WEAPON_TIKI = 4,
    WEAPON_BOLA_HEAD = 5,
    WEAPON_SUN_SPRITE = 0x23,
    WEAPON_BOLAS = 0x24,
    WEAPON_MAGIC_SPHERE = 0x35,
    WEAPON_CLAWS = 0x54
};

enum { ANIM_CARRY = 0x3E8001A, ANIM_SQUIRREL = 0x3E8001D };

static const float kMaxJuju = 2000.0f;
static const float kNormalMaxJuju = 1000.0f;

// Item of the wheel.
struct WheelItem {
    U32 flags;
    S32 icon;
    F32 count;                          // shown next to the icon
};

// AvatarInventory::slots: the items of the wheel have theirs after the others.
struct ItemSlots {
    AvatarItemSlot items[ITEM_COUNT];
    AvatarItemSlot rowA[WHEEL_A_COUNT];
    AvatarItemSlot rowB[WHEEL_B_COUNT];
};
SIZE_CHECK(ItemSlots, 33 * 0xC);
// A macro, because an inline function gives other code.
#define SLOTS(self) ((ItemSlots*)(self)->slots)

// What a saved game keeps of the items.
struct AvatarInventorySave {
    S32 handItem;
    S32 guise;
    S32 unk_08;
    S32 unk_0C;
    AvatarItemSlot slots[33];           // 0x10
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
extern AvatarItemDef lbl_803764E4[ITEM_COUNT];
extern const AvatarItemSlot lbl_80377D44[ITEM_COUNT];   // what the avatar has at the start
extern WheelItem lbl_80377EAC[WHEEL_A_COUNT];
extern WheelItem lbl_80377EB8[WHEEL_B_COUNT];
extern GP(const char) lbl_80405110[WHEEL_A_COUNT];      // names of the items of the wheel
extern GP(const char) lbl_80405114[WHEEL_B_COUNT];

int fn_80119BE8(AvatarInput* input, int button);
int fn_80119C88(AvatarInput* input);
int fn_8011A0B8(AvatarGuises* guises, int guise);
int fn_8011A670(int guise);

void fn_8011A7C4(AvatarInventory* self);
int fn_8011ABCC(AvatarInventory* self, int step, S32* wrapped);
int fn_8011ABD4(AvatarInventory* self, int step, S32* wrapped);
void fn_8011ACC8(AvatarInventory* self, int item);
void fn_8011AE4C(AvatarInventory* self, int item);
void fn_8011B2A8(AvatarInventory* self, float amount);
int fn_8011B814(AvatarInventory* self, int item, U32 flags);
int fn_8011B8B0(AvatarInventory* self, int);
void fn_8011B904(AvatarInventory* self, int item, U32 flags);
void fn_8011B954(AvatarInventory* self);
void fn_8011BC54(AvatarInventory* self, int item, U32 flags, float amount);
void fn_8011BDD8(AvatarInventory* self, int remove);
int fn_8011C064(AvatarInventory* self, U32 item, int flags, int again);
int fn_8011C2E0(AvatarInventory* self, int item, U32 flags, int spent);
int fn_8011C6DC();

int PlaySoundOn(const char* name, CActor* actor, S32* handle) asm("fn_801C0BA4");   // without volume and pitch, as the original
int PlaySoundAt(const char* name, const Vec3f* pos, int, int) asm("fn_801C0A78");
Vec3f HandPosition(AvatarWeapons* weapons) asm("fn_8011E364");
}

static inline int Level() { return gWorld->setup->level; }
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
        ParticleEffect_Spawn(self->defs[item].pickupEffect, &self->avatar->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
}
static inline void PlayUseEffects(AvatarInventory* self, int item)
{
    if (strcasecmp(self->defs[item].useSound, "") != 0) PlaySoundOn(self->defs[item].useSound, self->avatar, 0);
    if (strcasecmp(self->defs[item].useEffect, "") != 0) {
        Vec3f* pos = &self->avatar->pos;
        ParticleEffect_Spawn(self->defs[item].useEffect, pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    }
}
static inline void SelectWeapon(AvatarWeapons* weapons, int type, int hand)
{
    fn_80086358(&weapons->inventory, type);
    weapons->hand = hand;
}
static inline void EquipWeapon(AvatarInventory* self, int type, int hand)
{
    fn_800862D4((char*)&self->avatar->weapons.inventory, type);
    SelectWeapon(&self->avatar->weapons, type, hand);
    fn_8011E288(&self->avatar->weapons, 1);
}
static inline void Take(CPickup* pickup)
{
    pickup->taken = 1;
    CSimple_UpdateCollisionMask(pickup);
}

AvatarInventory::AvatarInventory()
{
    defs = lbl_803764E4;
    wheelA = lbl_80377EAC;
    wheelB = lbl_80377EB8;
    avatar = 0;
    endlessJuju = 0;
    unk_1E8 = 0;
    marker = 0;
    fn_8011A7C4(this);
}

extern "C" {
// Destructor.
void fn_8011A6FC(AvatarInventory* self, int flags)
{
    OFF(char*, self, 0x220) = AvatarInventory__vtable;
    if (flags & 1) operator delete(self);
}

// Does the avatar use its juju powers? That takes the shift button, input 10 or mana mania.
int fn_8011A730(AvatarInventory* self)
{
    if (self->avatar->powerLevel > 0) {
        if (!self->powersAllowed) return 0;
        if (fn_80119C88(self->avatar->input) || fn_80119BE8(self->avatar->input, 10)
            || !(__builtin_fabsf(self->slots[ITEM_MANA_MANIA].amount) < 1e-7f))
            return 1;
    }
    return 0;
}

// Back to the items of a new game. The slots of the wheel are not changed.
void fn_8011A7C4(AvatarInventory* self)
{
    AvatarItemSlot* slots = self->slots;
    for (int i = 0; i < ITEM_COUNT; i++) slots[i] = lbl_80377D44[i];
    self->handItem = 0;
    self->guise = 0;
    self->guiseFlags = 0;
    self->unk_208 = 0;
    self->selectedA = 0;
    self->selectedB = 1;
    self->nextA = 0;
    self->nextB = 1;
    self->useRowB = 1;
    self->unk_1E4 = 0;
    self->pending = 0;
    self->shown = 0;
    self->showTime = 0.0f;
    self->unk_14 = 0.0f;
    self->unk_1C4 = 0;
    self->alchemyHintShown = 0;
    self->powersAllowed = 1;
    self->unk_214 = 0;
    self->shownAmount = 0.0f;
}

void fn_8011A85C(AvatarInventory* self, CAvatar* avatar) { self->avatar = avatar; }

// Takes a weapon in the hand again, puts away everything else, and ends the guise without changing the model.
void fn_8011A864(AvatarInventory* self)
{
    if (Holds(self, 2) || Holds(self, 1) || Holds(self, ITEM_THWARK))
        fn_8011C064(self, self->handItem, self->handFlags, 1);
    else
        fn_8011BDD8(self, 0);
    self->unk_1E8 = 0;
    self->marker = 0;
    self->markerBlink = 0;
    self->guise = 0;
}

// Turns the item wheel, step is -1 or 1. The other row follows when a row has nothing or is at its end. The selected item
// is shown with its name and the number of feathers. Returns whether there is one.
int fn_8011A8E0(AvatarInventory* self, int step)
{
    S32 wrapped = 0;
    int a, b;
    if (self->useRowB) {
        a = fn_8011ABCC(self, step, &wrapped);
        if (!a || wrapped) {
            self->useRowB = 0;
            b = fn_8011ABD4(self, step, &wrapped);
            if (b) a = 0;
        } else {
            b = 0;
        }
    } else {
        b = fn_8011ABD4(self, step, &wrapped);
        if (!b || wrapped) {
            self->useRowB = 1;
            a = fn_8011ABCC(self, step, &wrapped);
            if (a) b = 0;
        } else {
            a = 0;
        }
    }
    if (a != self->selectedA || b != self->selectedB) {
        if (step < 0) Sfx_Play2D("menu_left", 0.8f, 0, 0.0f);
        else Sfx_Play2D("menu_right", 0.8f, 0, 0.0f);
    }
    self->selectedB = b;
    self->selectedA = a;
    if (b) {
        fn_8004FD88(self->avatar, self->avatar->playerIndex, lbl_80377EB8[b].icon, (U32)lbl_80377EB8[b].count, lbl_80405114[self->selectedB], 0);
        fn_8004FADC(self->avatar, self->avatar->playerIndex, lbl_803764E4[ITEM_FEATHERS].icon, (U32)self->slots[ITEM_FEATHERS].amount, 1);
        self->showTime = 5.0f;
    } else if (a) {
        fn_8004FD88(self->avatar, self->avatar->playerIndex, lbl_80377EAC[a].icon, (U32)lbl_80377EAC[a].count, lbl_80405110[self->selectedA], 0);
        fn_8004FADC(self->avatar, self->avatar->playerIndex, lbl_803764E4[ITEM_FEATHERS].icon, (U32)self->slots[ITEM_FEATHERS].amount, 1);
        self->showTime = 5.0f;
    }
    int any = 0;
    if (b || a) any = 1;
    return any;
}

// The next item of row A, which has none.
int fn_8011ABCC(AvatarInventory* self, int step, S32* wrapped) { return 0; }

// The next item of row B, 0 for none. Sets *wrapped at the end of the row.
int fn_8011ABD4(AvatarInventory* self, int step, S32* wrapped)
{
    int item = self->selectedB;
    int found = 0;
    for (int n = 1; n < WHEEL_B_COUNT; n++) {
        item += step;
        if (item >= WHEEL_B_COUNT) {
            item = 1;
            *wrapped = 1;
        }
        if (item <= 0) {
            item = WHEEL_B_COUNT - 1;
            *wrapped = 1;
        }
        if ((lbl_80377EB8[item].flags & ITEM_ON_WHEEL) && SLOTS(self)->rowB[item].amount > 0.0f) {
            found = 1;
            break;
        }
    }
    if (found) return item;
    return 0;
}

// Selects an item of row B if the avatar has one.
void fn_8011AC5C(AvatarInventory* self, int item)
{
    if ((lbl_80377EB8[item].flags & ITEM_ON_WHEEL) && SLOTS(self)->rowB[item].amount > 0.0f) {
        self->selectedB = item;
        self->selectedA = 0;
        self->useRowB = 0;
        fn_8011ACC8(self, item);
    }
}

// Shows an item of row B in the HUD.
void fn_8011ACC8(AvatarInventory* self, int item)
{
    fn_8004FD88(self->avatar, self->avatar->playerIndex, lbl_80377EB8[item].icon, (U32)lbl_80377EB8[item].count, lbl_80405114[item], 0);
    fn_8004FADC(self->avatar, self->avatar->playerIndex, lbl_803764E4[ITEM_FEATHERS].icon, (U32)self->slots[ITEM_FEATHERS].amount, 1);
    self->showTime = 5.0f;
    self->nextB = item;
    self->nextTimeB = 10.0f;
}

// Selects an item of row A if the avatar has one.
void fn_8011ADDC(AvatarInventory* self, int item)
{
    if ((lbl_80377EAC[item].flags & ITEM_ON_WHEEL) && SLOTS(self)->rowA[item].amount > 0.0f) {
        self->selectedA = item;
        self->selectedB = 0;
        self->useRowB = 1;
        fn_8011AE4C(self, item);
    }
}

// Shows an item of row A in the HUD.
void fn_8011AE4C(AvatarInventory* self, int item)
{
    fn_8004FD88(self->avatar, self->avatar->playerIndex, lbl_80377EAC[item].icon, (U32)lbl_80377EAC[item].count, lbl_80405110[item], 0);
    fn_8004FADC(self->avatar, self->avatar->playerIndex, lbl_803764E4[ITEM_FEATHERS].icon, (U32)self->slots[ITEM_FEATHERS].amount, 1);
    self->showTime = 5.0f;
    self->nextA = item;
    self->nextTimeA = 10.0f;
}

// One more of an item of row B. The number that was collected is also counted in the persistent data, under its name.
void fn_8011AF60(AvatarInventory* self, int item)
{
    SLOTS(self)->rowB[item].amount += 1.0f;
    fn_80055030((char*)&gGame->persistentData, lbl_80405114[item], 1);
    fn_8011AC5C(self, item);
    fn_8011ACC8(self, item);
    self->useRowB = 0;
}

// The same for row A.
void fn_8011AFE4(AvatarInventory* self, int item)
{
    SLOTS(self)->rowA[item].amount += 1.0f;
    fn_80055030((char*)&gGame->persistentData, lbl_80405110[item], 1);
    fn_8011ADDC(self, item);
    fn_8011AE4C(self, item);
    self->useRowB = 1;
}

// The item of a pickup by the name of its row in the pickup table, -1 if there is no such row.
int PickupIdFromName(AvatarInventory* self, const char* name)
{
    if (name && *name) {
        const char* row;
        for (int i = 0; strcasecmp(row = lbl_80358C2C[i].name, "none"); i++) {
            if (!strcasecmp(row, name)) return lbl_80358C2C[i].inventoryId;
        }
    }
    return -1;
}

// Pays for a power with juju. Returns 0 if there is not enough, then all of it is gone. The animal guises cannot pay
// unless `always` is set.
int fn_8011B0F8(AvatarInventory* self, int always, float amount)
{
    if (always || !(self->guise >= AVATAR_ITEM_BEAR && self->guise <= AVATAR_ITEM_BOAR)) {
        if (amount <= self->slots[AVATAR_ITEM_JUJU].amount) {
            fn_8011B2A8(self, amount);
            return 1;
        }
        fn_8011B2A8(self, self->slots[AVATAR_ITEM_JUJU].amount);
    }
    return 0;
}
}

// Changes of an amount for fn_8011B154 and fn_8011B2A8. The parameters are written to at the end, otherwise the compiler
// puts in the constant and the code differs; `offset` is that of the slot in bytes.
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
void fn_8011B154(AvatarInventory* self, int raiseMax, float amount)
{
    Collect(self, AVATAR_ITEM_JUJU, amount, raiseMax);
}

// Takes juju away. A maximum above 1000 shrinks by the same amount.
void fn_8011B2A8(AvatarInventory* self, float amount)
{
    if (amount == 0.0f) return;
    Spend(self, AVATAR_ITEM_JUJU, amount);
}

// Runs in every frame: mana mania, the end of a timed guise, the HUD, and the effect at the bone of a magic sphere.
int fn_8011B3E8(AvatarInventory* self)
{
    float dt = gTime.dt;
    if (fn_80119C88(self->avatar->input)) self->markerBlink ^= 1;
    if (!(__builtin_fabsf(Amount(self, ITEM_MANA_MANIA)) < 1e-7f)) {
        self->slots[AVATAR_ITEM_JUJU].max = self->slots[AVATAR_ITEM_JUJU].amount = kMaxJuju;
        fn_8011BC54(self, ITEM_MANA_MANIA, 0, Min(gTime.dt, Amount(self, ITEM_MANA_MANIA)));
    }
    if (self->showTime > 0.0f) {
        self->showTime -= dt;
        if (self->showTime < 0.0f) {
            self->showTime = 0.0f;
            self->pending = 0;
        }
    }
    if (self->unk_14 > 0.0f && self->avatar->mode != AVATAR_MODE_INTERACT && self->avatar->ts->threads[0]->label != 0x200) {
        Approach(self->unk_14, 0.0f, gTime.dt);
        if (self->unk_14 == 0.0f) {
            PlaySoundAt("tak_to_gremlin", &self->avatar->pos, 0, 0);
            ParticleEffect_Spawn("2TAK_CHANGE", &self->avatar->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
            fn_8011BC54(self, self->guise, 0, 1.0f);
        }
    }
    if (self->pending != self->shown || !(__builtin_fabsf(Amount(self, self->pending) - self->shownAmount) < 1e-7f)) {
        fn_8004FADC(self->avatar, self->avatar->playerIndex, lbl_803764E4[self->pending].icon,
            (self->defs[self->pending].flags & AVATAR_ITEM_SHOW) ? (U32)Amount(self, self->pending) : 0, 0);
        self->shown = self->pending;
        self->shownAmount = Amount(self, self->pending);
    }
    if (self->endlessJuju) fn_8004FD84(self->avatar, self->avatar->playerIndex);
    else fn_8004FD80(self->avatar, self->avatar->playerIndex);
    if (self->nextB != self->selectedB) {
        self->nextTimeB -= dt;
        if (self->nextTimeB < 0.0f) fn_8011ACC8(self, self->selectedB);
    }
    if (self->nextA != self->selectedA) {
        self->nextTimeA -= dt;
        if (self->nextTimeA < 0.0f) fn_8011AE4C(self, self->selectedA);
    }
    fn_8004F8BC();
    if (self->handItem == ITEM_MAGIC_SPHERE && (self->avatar->ts->flags & 1) == 0) {
        const char* name = "Sphere";
        self->markerPos = CActor_GetBonePos(self->avatar, self->avatar->rightHandBone);
        Vec3f& pos = self->markerPos;
        pos.y += 0.1f;
        if (!self->marker) self->marker = (char*)ParticleEmitter_Create(name, &pos, 0, 0, 0, 0, 0, 0, -1);
    } else if (self->marker) {
        ParticleEmitter_Kill(self->marker);
        self->marker = 0;
    }
}

// Takes an item from its slot into the hand. Returns 0 if there is none.
int fn_8011B814(AvatarInventory* self, int item, U32 flags)
{
    if (!HasItem(self, item, flags)) return 0;
    fn_8011B8B0(self, 0);
    fn_8011B904(self, item, flags);
    return 1;
}

// Empties the hand. Returns 0 if the item was dropped, 1 if it went back to its slot or there was none.
int fn_8011B8B0(AvatarInventory* self, int)
{
    int item = self->handItem;
    if (item) {
        if (!(self->defs[item].flags & AVATAR_ITEM_KEEP)) {
            fn_8011BDD8(self, 0);
            return 0;
        }
        fn_8011B954(self);
    }
    return 1;
}

// Uses up one of an item and puts it in the hand.
void fn_8011B904(AvatarInventory* self, int item, U32 flags)
{
    fn_8011BC54(self, item, flags, 1.0f);
    fn_8011C064(self, item, flags, 0);
}

// Puts the item in the hand back into its slot.
void fn_8011B954(AvatarInventory* self)
{
    self->slots[self->handItem].amount += 1.0f;
    self->slots[self->handItem].flags |= self->handFlags;
    fn_8011BDD8(self, 0);
}

// Gives the avatar items, with the flags of their variants. Returns 0 if a limited item is full already.
int fn_8011B9B8(AvatarInventory* self, int item, U32 flags, float amount)
{
    if ((self->defs[item].flags & AVATAR_ITEM_LIMITED) && self->slots[item].amount >= self->slots[item].max) return 0;
    PlayPickupEffects(self, item);
    self->slots[item].amount += amount;
    switch ((U32)item) {
    case ITEM_ALCHEMY_ANIMAL:
    case ITEM_ALCHEMY_MINERAL:
    case ITEM_ALCHEMY_VEGETABLE:
        if (!self->alchemyHintShown && Level() > LEVEL_ST1N1) {
            self->alchemyHintShown = 1;
            fn_8006D5D8(gWorld, "JIB_1060", 2);
        }
        break;
    case ITEM_ALCHEMY_SCROLLS:
        if (!self->unk_214 && Level() > LEVEL_ST1N1) {
            self->unk_214 = 1;
            fn_8006D5D8(gWorld, "DY2_570", 2);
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
    if (self->defs[item].flags & ITEM_USE_AT_ONCE) {
        if (self->defs[item].flags & ITEM_GUISE) fn_8011C2E0(self, item, flags, 0);
        if (self->defs[item].flags & ITEM_IN_HAND) fn_8011B814(self, item, flags);
    }
    if (self->defs[item].flags & ITEM_TIMED) {
        self->unk_14 = 5.0f;
        self->avatar->invulnerableTime = 5.0f;
    }
    return 1;
}

// Uses items up, and takes the given variants away. Using up the guise that the avatar wears ends it.
void fn_8011BC54(AvatarInventory* self, int item, U32 flags, float amount)
{
    if (amount == 0.0f) return;
    PlayUseEffects(self, item);
    if (item == self->guise) {
        fn_8011C2E0(self, 0, 0, 1);
        self->unk_14 = 0.0f;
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
void fn_8011BDD8(AvatarInventory* self, int remove)
{
    switch ((U32)self->handItem) {
    case 0:
    case ITEM_FEATHERS:
    case AVATAR_ITEM_JUJU:
        break;
    case ITEM_THWARK:
        fn_80115440((char*)self->avatar, WEAPON_THWARK, 0);
        break;
    case ITEM_BOLAS:
        fn_80115440((char*)self->avatar, WEAPON_BOLAS, 0);
        break;
    case ITEM_CLAWS:
        fn_80115440((char*)self->avatar, WEAPON_CLAWS, 0);
        break;
    case ITEM_SUN_SPRITE:
    case ITEM_MAGIC_SPHERE:
        if (self->avatar->carried) {
            if (remove) {
                CActor_MarkForDeath(self->avatar->carried, 0.0f);
            } else {
                Vec3f offset(-0.2f, 0.0f, 0.1f);
                self->avatar->carried->pos = HandPosition(&self->avatar->weapons) + offset * self->avatar->rot;
                self->avatar->carried->Actor_v17();
                self->avatar->carried->Actor_v20();
                fn_8009B6D0((char*)self->avatar->carried, (char*)self->avatar);
            }
            self->avatar->carried = 0;
        }
    case ITEM_TIKI:
    case ITEM_BOLA_HEAD:
        fn_8011E308(&self->avatar->weapons, 0);
        SelectWeapon(&self->avatar->weapons, kWeaponNone, 1);
        break;
    }
    self->handItem = 0;
    self->pending = 0;
    if (!IsGuised(self)) fn_80117C2C((char*)self->avatar, ANIM_CARRY);
}

// Puts an item in the hand. `again` is set when it is there already; otherwise the old one goes back to its slot first,
// even if it is not one that is kept.
int fn_8011C064(AvatarInventory* self, U32 item, int flags, int again)
{
    if (!again) fn_8011B954(self);
    self->handItem = item;
    self->handFlags = flags;
    int weapon = -1;
    int carry = 0;
    int animation = 0;
    float blend = 0.0f;
    switch (item) {
    case 0:
        break;
    case ITEM_THWARK:
        weapon = WEAPON_THWARK;
        EquipWeapon(self, WEAPON_THWARK, 0xF);
        fn_80115440((char*)self->avatar, WEAPON_THWARK, 1);
        self->unk_1C4 = ITEM_THWARK;
        break;
    case ITEM_BOLAS:
        weapon = WEAPON_BOLAS;
        EquipWeapon(self, WEAPON_BOLAS, 0x10);
        self->unk_1C4 = ITEM_BOLAS;
        break;
    case ITEM_CLAWS:
        weapon = WEAPON_CLAWS;
        EquipWeapon(self, WEAPON_CLAWS, 0x18);
        self->unk_1C4 = ITEM_CLAWS;
        break;
    case ITEM_TIKI: weapon = WEAPON_TIKI; blend = 0.2f; carry = 1; animation = ANIM_CARRY; break;
    case ITEM_BOLA_HEAD: weapon = WEAPON_BOLA_HEAD; blend = 0.2f; carry = 1; animation = ANIM_CARRY; break;
    case ITEM_MAGIC_SPHERE: weapon = WEAPON_MAGIC_SPHERE; blend = 0.2f; carry = 1; animation = ANIM_CARRY; break;
    case ITEM_SUN_SPRITE: weapon = WEAPON_SUN_SPRITE; blend = 0.2f; carry = 1; animation = ANIM_CARRY; break;
    default:
        break;
    }
    if (weapon != -1) EquipWeapon(self, weapon, 1);
    if (carry) {
        if (self->avatar->carried) Take((CPickup*)self->avatar->carried);
    }
    if (blend > 0.0f) {
        fn_80117BD8(self->avatar, animation, 0x1000);
        fn_802B01D4((char*)&self->avatar->ts->players[1], blend);
    }
    self->pending = self->handItem;
}

// Changes into the guise of an item, 0 for none, and uses up one of it. The old guise goes back to its slot if it is one
// that is kept, unless it is `spent`. Returns 0 if there is no such item or the model does not load.
int fn_8011C2E0(AvatarInventory* self, int item, U32 flags, int spent)
{
    if (item == self->guise && (!flags || flags == self->guiseFlags)) return 1;
    if (item && !HasItem(self, item, flags)) return 0;
    if (item != self->guise) {
        if (item == 0) {
            if (!fn_8011A0B8(&self->avatar->guises, GUISE_NONE)) return 0;
        } else {
            int i;
            for (i = 0; i < GUISE_COUNT; i++) {
                if (fn_8011A670(i) == item) {
                    if (!fn_8011A0B8(&self->avatar->guises, i)) return 0;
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
    if (Level() != LEVEL_FINAL) fn_801CA8D4(&gEvents, EVENT_TO_ACTORS | 0x101, &self->guise, self);
    AvatarStopLoopSfx(self->avatar, 0);
    if (self->avatar->mode == AVATAR_MODE_SWIM) CAvatar_StartAnimation(self->avatar, 0x600, 1, 1, 0, 1);
    else CAvatar_StartAnimation(self->avatar, 0x100, 1, 1, 0, 1);
    switch ((U32)self->guise) {
    case AVATAR_ITEM_SQUIRREL:
        fn_80117BD8(self->avatar, ANIM_SQUIRREL, 0x2524);
        self->avatar->forceAnimation = 1;
        CGameMgr_ShowHint((char*)&gGame->hints, 63, 3.0f, 1);
        break;
    case AVATAR_ITEM_BEAR:
        CGameMgr_ShowHint((char*)&gGame->hints, 65, 3.0f, 1);
        break;
    case AVATAR_ITEM_BOAR:
        CGameMgr_ShowHint((char*)&gGame->hints, 66, 3.0f, 1);
        break;
    case AVATAR_ITEM_FROG: {
        float health = self->avatar->health;
        if (Level() != LEVEL_D_FROGGER || health > 1.0f) CGameMgr_ShowHint((char*)&gGame->hints, 64, 3.0f, 1);
        break;
    }
    }
    return 1;
}

// Takes the item of the pickup that the avatar carries into the hand. The pickup is hidden if the item has
// ITEM_STAYS_CARRIED, otherwise it is removed.
void fn_8011C600(AvatarInventory* self)
{
    fn_8009B680(self->avatar->carried);
    Take((CPickup*)self->avatar->carried);
    fn_8011C064(self, ((CPickup*)self->avatar->carried)->info->inventoryId, ((CPickup*)self->avatar->carried)->id, 0);
    if (!HasFlags(self->avatar->inventory, self->avatar->inventory->handItem, ITEM_STAYS_CARRIED)) {
        CActor_MarkForDeath(self->avatar->carried, 0.0f);
        self->avatar->carried = 0;
    } else {
        self->avatar->carried->Actor_v11(1);
    }
}

void fn_8011C6CC(AvatarInventory* self) { self->slots[ITEM_RIFT_PIECE].amount = 0.0f; }

int fn_8011C6DC() { return sizeof(AvatarInventorySave); }
}

int AvatarInventory::GetSaveSize() { return fn_8011C6DC(); }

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
            fn_8011B8B0(this, 0);
        }
        for (i = 1; i < ITEM_COUNT; i++) record->slots[i] = slots[i];
        for (i = 1; i < WHEEL_B_COUNT; i++) SLOTS(record)->rowB[i] = SLOTS(this)->rowB[i];
        record->handItem = handItem;
        record->guise = guise;
        record->unk_08 = unk_1C0;
        record->unk_0C = unk_1C4;
        record->handFlags = handFlags;
        record->guiseFlags = guiseFlags;
        record->selectedA = selectedA;
        record->selectedB = selectedB;
        record->useRowB = useRowB;
        record->alchemyHintShown = alchemyHintShown;
        record->scrollHintShown = unk_214;
        if (putAway) fn_8011B814(this, item, 0);
    } else {
        for (i = 1; i < ITEM_COUNT; i++) slots[i] = record->slots[i];
        for (i = 1; i < WHEEL_B_COUNT; i++) SLOTS(this)->rowB[i] = SLOTS(record)->rowB[i];
        guise = record->guise;
        unk_1C0 = record->unk_08;
        unk_1C4 = record->unk_0C;
        guiseFlags = record->guiseFlags;
        selectedA = 0;
        selectedB = 0;
        useRowB = 1;
        alchemyHintShown = record->alchemyHintShown;
        unk_214 = record->scrollHintShown;
        handItem = 0;
    }
    AvatarInventory::GetSaveSize();
}
