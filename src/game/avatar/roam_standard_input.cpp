// AvatarRoamStandard, on foot: what each button does at the moment, then the handlers for jumping, the item wheel and the bolas.
#define OWNS_8012AA6C
#include "game/functions.h"
#include "game/actor_types.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/camera.h"
#include "game/devices.h"
#include "game/engine.h"
#include "game/level.h"
#include "game/menu.h"
#include "game/script.h"
#include "game/world.h"

// Inputs of AvatarInputMap, by the keys of the default mapping. L is the shift key.
enum {
    INPUT_B = 0,
    INPUT_L_B = 1,
    INPUT_Y = 2,
    INPUT_L_Y = 3,
    INPUT_X = 5,
    INPUT_L_X = 6,
    INPUT_R = 7,
    INPUT_L_R = 8,
    INPUT_Z = 9
};
// Columns of AvatarInputMap::handlers.
enum { PRESSED = 0, RELEASED = 1, HELD = 2 };

// CAvatar::unk_6374, the weapon in use
enum { WEAPON_MELEE = 0, WEAPON_BOLAS = 1 };

// Items without a name in AvatarItem.
enum { ITEM_TIKI = 4 };

// Hints by number, with their texts.
enum {
    HINT_NONE = 0,
    HINT_PLACE_TIKI = 4,
    HINT_CARRY_SHEEP = 5,
    HINT_CARRY_BARREL = 6,
    HINT_NEED_MANA = 12,                // "You need more mana to use this powerup!"
    HINT_BECOME_ANIMAL = 17,
    HINT_CHOOSE_EAGLE = 46,
    HINT_CHOOSE_JAGUAR = 47,
    HINT_CHOOSE_DRAGON = 48,
    HINT_CHOOSE_PIRANHA = 49,
    HINT_TELESCOPE = 50,
    HINT_RIDE_BOAR = 51,                // "Jump on the boar to ride while you're stinky!"
    HINT_GRAPPLE = 53                   // "Press ^ to grapple with the bolas"
};

// Script ids of the avatar that are used here.
enum {
    SCRIPT_JUMP = 0x300,
    SCRIPT_JUMP_ALT = 0x3500,
    SCRIPT_DASH = 0x4000
};

// Entry of the item wheel (AvatarInventory::wheelA).
struct ItemWheelEntry {
    U32 flags;
    S32 icon;                           // -1 for none
    F32 cost;                           // juju mana
};
SIZE_CHECK(ItemWheelEntry, 0xC);

extern "C" {
int FindNearby(CAvatar* avatar, const TypeId* type, int kind, CActor** found, float range, float angle, int attach, float height)
    asm("CAvatar__FindTarget");
int FindMount(CAvatar* avatar, Vec3f* pos) asm("CAvatar__FindCreatureToRide");
void ShowHint(HintTable* hints, int hint, float seconds, int locked) asm("CGameMgr__ShowHint");
int CurrentScript(ts_Actor* ts, int thread) asm("ts_GetCurrentScript");
void SetScriptInt(CAvatar* avatar, const char* name, int value, int thread) asm("CActor__SetAnimScriptVarInt");
int GetScriptInt(CAvatar* avatar, const char* name, int thread) asm("AvatarGetScriptVarInt");
float GetScriptFloat(CAvatar* avatar, const char* name, int thread) asm("AvatarGetScriptVarFloat");
int HasControl(CAvatar* avatar) asm("CAvatar__IsControlEnabled");
int WasPressed(AvatarInput* input, int button) asm("AvatarInput__IsPressed");
int TestFlags(CAvatar* avatar, int flags) asm("CAvatar__HasFlags");       // CAvatar::unk_218
int SelectNextItem(AvatarInventory* inventory, int direction) asm("AvatarInventory__TurnWheel");

void AvatarRoamStandard__MidAirDash(AvatarRoamStandard* self);
void AvatarRoamStandard__Jump(AvatarRoamStandard* self, int alternative);
void fn_8012BF34(AvatarRoamStandard* self);
void AvatarRoamStandard__StopItemEffect(AvatarRoamStandard* self);
void AvatarRoamStandard__StartBolaSwing(AvatarRoamStandard* self);
void AvatarRoamStandard__ReleaseBolas(AvatarRoamStandard* self, int alternative);
}

static inline void Bind(AvatarInputMap& map, int input, int event, Functor* handler) { map.handlers[input][event] = handler; }
static inline void Bind(AvatarInputMap& map, int input, Functor* pressed, Functor* held, Functor* released)
{
    Bind(map, input, PRESSED, pressed);
    Bind(map, input, HELD, held);
    Bind(map, input, RELEASED, released);
}
static inline int HandsFree(const AvatarInventory* inventory) { return inventory->handItem == 0 || inventory->handItem == 5; }
static inline int HasGuise(const AvatarInventory* inventory) { return inventory->guise != 0; }
static inline int NoAttack() { return (gLevels[gWorld->setup->level].flags >> 8) & 1; }     // LEVEL_NO_ATTACK
static inline int WasShownEnough(CGameMgr* game, int hint)
{
    HintTable& table = game->hints;
    return game->hints.hints[hint].maxCount && table.hints[hint].count == game->hints.hints[hint].maxCount;
}
static inline int TakeUnk228(CAvatar* avatar)
{
    int old = avatar->unk_228;
    avatar->unk_228 = 0;
    return old;
}
static inline int FleaIsReady(const AvatarRoamFlea& state)
{
    if (!state.unk_18C) return 0;
    return state.flea->ts->scriptFlags & 1;
}
static inline bool OnSteepGround(const AvatarModeRoam* mode) { return mode->onGround && mode->steep; }
static inline int OnGround(const AvatarModeRoam* mode) { return mode->onGround; }
static inline bool HasJuju(AvatarInventory* inventory, float cost) { return AvatarInventory__GetAmount(inventory, AVATAR_ITEM_JUJU) >= cost; }
static inline bool IsLate(float window, float now, float since) { return now > since + window; }

extern "C" {
// Chooses the handlers of the buttons for the next frame. X does what is possible at this place, and the hint for it is shown;
// B and Y attack with the weapon in use. In the form of an animal nothing changes.
void AvatarRoamStandard__BindInputs(AvatarRoamStandard* self)
{
    int answersEvent = 0;
    if (self->avatar->inventory->guise >= AVATAR_ITEM_BEAR && self->avatar->inventory->guise <= AVATAR_ITEM_BOAR) return;
    int hint = HINT_NONE;
    int lockHint = 0;
    float hintTime = 0.0f;
    if (self->avatar->ts->flags & kInstanceHidden) {
        Bind(self->inputs, INPUT_B, 0, 0, 0);
        Bind(self->inputs, INPUT_L_B, 0, 0, 0);
        Bind(self->inputs, INPUT_Y, 0, 0, 0);
        Bind(self->inputs, INPUT_L_Y, 0, 0, 0);
        Bind(self->inputs, INPUT_L_X, 0, 0, 0);
        Bind(self->inputs, INPUT_X, 0, 0, 0);
        Bind(self->inputs, INPUT_L_X, 0, 0, 0);     // again
        return;
    }
    if (self->avatar->held == 0) Bind(self->inputs, INPUT_L_X, &self->on_2B0, &self->on_2C0, &self->on_2D0);
    else Bind(self->inputs, INPUT_L_X, 0, 0, 0);

    if (HandsFree(self->avatar->inventory) && FindMount(self->avatar, &self->goal) && self->mode->onGround) {
        Bind(self->inputs, INPUT_X, PRESSED, &self->on_120);
    } else if (self->avatar->useEvent) {
        Bind(self->inputs, INPUT_X, PRESSED, &self->mode->on_118);
    } else if (FindNearby(self->avatar, kClass_Device, DEVICE_ANIMAL_TOTEM, &self->avatar->unk_64DC, 5.0f, Rad(360.0f), 0, 5.0f)
               && CDevice__IsActive((char*)self->avatar->unk_64DC) && CAvatar__CanChangeForm((char*)self->avatar) && !TakeUnk228(self->avatar)) {
        hint = HINT_BECOME_ANIMAL;
        Bind(self->inputs, INPUT_X, PRESSED, &self->mode->on_D8);
    } else if (gWorld->setup->level == LEVEL_ST2MJINT
               && FindNearby(self->avatar, kClass_Device, DEVICE_CHOOSE_ANIMAL, &self->avatar->unk_64DC, 4.0f, Rad(90.0f), 0, 1.0f)
               && self->mode->onGround) {
        Bind(self->inputs, INPUT_X, PRESSED, &self->mode->on_F8);
        switch (((CDevice*)self->avatar->unk_64DC)->id) {
        default: hint = HINT_CHOOSE_EAGLE; break;
        case 1: hint = HINT_CHOOSE_JAGUAR; break;
        case 2: hint = HINT_CHOOSE_DRAGON; break;
        case 4: hint = HINT_CHOOSE_PIRANHA; break;
        }
    } else if (FindNearby(self->avatar, kClass_Device, DEVICE_TELESCOPE, &self->avatar->unk_64DC, 1.5f, Rad(90.0f), 0, 1.0f)
               && self->mode->onGround) {
        Bind(self->inputs, INPUT_X, PRESSED, &self->mode->on_108);
        hint = HINT_TELESCOPE;
    } else if (HandsFree(self->avatar->inventory)
               && FindNearby(self->avatar, kClass_Device, DEVICE_SHRINE, &self->avatar->unk_64DC, 1.5f, Rad(90.0f), 0, 1.0f)
               && (((CDevice*)self->avatar->unk_64DC)->id & self->avatar->inventory->slots[ITEM_TIKI].flags) && self->mode->onGround) {
        if (CPersistentData__GetInt((char*)&gGame->persistentData, "phase") > 0)
            PersistentData__SetValue(&gGame->persistentData, "shrinevisited", "", gWorld->setup->level, 1);
        self->avatar->inventory->unk_1C0 = ITEM_TIKI;
        hint = HINT_PLACE_TIKI;
        Bind(self->inputs, INPUT_X, PRESSED, &self->mode->on_48);
    } else if (HandsFree(self->avatar->inventory) && AvatarRoamBoomDust__FindBarrel(self->avatar) && self->mode->onGround) {
        Bind(self->inputs, INPUT_X, PRESSED, &self->mode->on_B8);
        hint = HINT_CARRY_BARREL;
    } else if (HandsFree(self->avatar->inventory) && CAvatar__FindSheepToPickUp(self->avatar) && self->mode->onGround) {
        Bind(self->inputs, INPUT_X, PRESSED, &self->mode->on_A8);
        hint = HINT_CARRY_SHEEP;
        hintTime = 0.75f;
        lockHint = 1;
    } else if (self->avatar->unk_5BA8) {
        Bind(self->inputs, INPUT_X, PRESSED, &self->on_2A0);
        answersEvent = 1;
    } else if (self->avatar->unk_6374 == WEAPON_MELEE) {
        Bind(self->inputs, INPUT_X, PRESSED, &self->on_160);
        if (gGame->guise == 0) Bind(self->inputs, INPUT_L_X, &self->on_160, 0, 0);
    } else
        Bind(self->inputs, INPUT_X, PRESSED, 0);

    if (self->avatar->unk_5BA8) {
        if (answersEvent) gWorld->hud->ShowRecord();
        else gWorld->hud->HideRecord();
    }
    if (!WasShownEnough(gGame, HINT_RIDE_BOAR)) {
        CActor* boar = 0;
        FindNearby(self->avatar, kClass_Mover, ACTOR_BOAR, &boar, 4.0f, Rad(90.0f), 0, 1.0f);
        if (boar && (boar->ts->scriptFlags & 0x10)) hint = HINT_RIDE_BOAR;
    }
    // Within 24 units of the post and at most 10 degrees off.
    if (gWorld->setup->level == LEVEL_ST1D2 && self->avatar->unk_6374 == WEAPON_BOLAS) {
        if (!self->avatar->unk_6750) self->avatar->unk_6750 = CActorMgr__FindSimpleByName("Grapnel_Post");
        if (self->avatar->unk_6750) {
            Vec3f toPost = ((CActor*)self->avatar->unk_6750)->pos - self->avatar->pos;
            if (LenSq(toPost) < 576.0f) {
                float angle = WrapPi(self->avatar->yaw - Yaw(toPost));
                if (Abs(angle) < Rad(10.0f)) hint = HINT_GRAPPLE;
            }
        }
    }
    ShowHint(&gGame->hints, hint, hintTime, lockHint);

    if (!NoAttack()) {
        if (self->avatar->unk_6374 == WEAPON_MELEE) {
            Bind(self->inputs, INPUT_Y, HELD, &self->on_1A0);
            Bind(self->inputs, INPUT_Y, PRESSED, &self->on_150);
            Bind(self->inputs, INPUT_Y, RELEASED, &self->on_190);
            Bind(self->inputs, INPUT_L_Y, RELEASED, &self->on_1B0);
            Bind(self->inputs, INPUT_L_Y, HELD, &self->on_1A0);
            Bind(self->inputs, INPUT_L_Y, PRESSED, &self->on_150);
        } else if (self->avatar->unk_6374 == WEAPON_BOLAS) {
            Bind(self->inputs, INPUT_Y, PRESSED, &self->on_1E0);
            Bind(self->inputs, INPUT_L_Y, PRESSED, &self->on_1F0);
            Bind(self->inputs, INPUT_Y, RELEASED, &self->on_200);
            Bind(self->inputs, INPUT_L_Y, RELEASED, &self->on_1D0);
            Bind(self->inputs, INPUT_Y, HELD, 0);
            Bind(self->inputs, INPUT_L_Y, HELD, 0);
        }
        if (self->avatar->unk_6374 == WEAPON_MELEE) {
            if (self->mode->onGround) {
                if (self->avatar->charge < 0.25f) {
                    Bind(self->inputs, INPUT_B, HELD, &self->on_180);
                    Bind(self->inputs, INPUT_L_B, HELD, &self->on_180);
                    Bind(self->inputs, INPUT_B, PRESSED, &self->on_140);
                    Bind(self->inputs, INPUT_L_B, PRESSED, &self->on_140);
                    Bind(self->inputs, INPUT_B, RELEASED, 0);
                    Bind(self->inputs, INPUT_L_B, RELEASED, 0);
                } else {
                    Bind(self->inputs, INPUT_B, RELEASED, &self->on_140);
                    Bind(self->inputs, INPUT_L_B, RELEASED, &self->on_140);
                    Bind(self->inputs, INPUT_B, PRESSED, 0);
                    Bind(self->inputs, INPUT_L_B, PRESSED, 0);
                }
            } else {
                Bind(self->inputs, INPUT_B, PRESSED, &self->on_170);
                Bind(self->inputs, INPUT_B, RELEASED, &self->on_130);
                Bind(self->inputs, INPUT_L_B, PRESSED, &self->on_170);
                Bind(self->inputs, INPUT_L_B, RELEASED, &self->on_130);
            }
        } else if (self->avatar->unk_6374 == WEAPON_BOLAS) {
            Bind(self->inputs, INPUT_B, PRESSED, &self->on_1F0);
            Bind(self->inputs, INPUT_B, RELEASED, &self->on_1C0);
            Bind(self->inputs, INPUT_L_B, PRESSED, &self->on_1F0);
            Bind(self->inputs, INPUT_L_B, RELEASED, &self->on_1C0);
            Bind(self->inputs, INPUT_B, HELD, 0);
            Bind(self->inputs, INPUT_L_B, HELD, 0);
        } else
            Bind(self->inputs, INPUT_B, PRESSED, 0);
    } else if (self->avatar->inventory->handItem == 13) {
        Bind(self->inputs, INPUT_Y, PRESSED, &self->on_280);
        Bind(self->inputs, INPUT_L_Y, PRESSED, &self->on_280);
        Bind(self->inputs, INPUT_B, PRESSED, &self->on_280);
        Bind(self->inputs, INPUT_L_B, PRESSED, &self->on_280);
    } else {
        Bind(self->inputs, INPUT_Y, PRESSED, 0);
        Bind(self->inputs, INPUT_L_Y, PRESSED, 0);
        Bind(self->inputs, INPUT_B, PRESSED, 0);
        Bind(self->inputs, INPUT_L_B, PRESSED, 0);
    }
    if (!NoAttack()) {
        if (self->avatar->unk_6374 == WEAPON_MELEE || self->avatar->unk_6374 == WEAPON_BOLAS) {
            Bind(self->inputs, INPUT_R, PRESSED, &self->on_290);
            Bind(self->inputs, INPUT_L_R, PRESSED, &self->on_290);
        } else {
            Bind(self->inputs, INPUT_R, PRESSED, 0);
            Bind(self->inputs, INPUT_L_R, PRESSED, 0);
        }
    }
    // Z aims the flea, only while the avatar stands still.
    S16 script = CurrentScript(self->avatar->ts, TS_THREAD_ANIM2);
    if (self->mode->onGround && LenSq(self->avatar->vel) < 0.0001f && !self->jumping
        && self->avatar->camera->stack.CurrentId() == kFollowCam && FleaIsReady(self->mode->flea) && !AvatarRoamStandard__IsWeaponShown((char*)self)
        && !HasGuise(self->avatar->inventory) && self->mode->surface != (int)gWorld->surfaceHot && script != 0x400)
        Bind(self->inputs, INPUT_Z, PRESSED, &self->mode->on_C8);
    else
        Bind(self->inputs, INPUT_Z, PRESSED, 0);
}

// Ends the effect of the item in use, or complains when there is not enough mana for the item selected in the wheel.
void fn_8012B63C(AvatarRoamStandard* self)
{
    AvatarInventory* inventory = self->avatar->inventory;
    float juju = AvatarInventory__GetAmount(inventory, AVATAR_ITEM_JUJU);
    if (juju < ((ItemWheelEntry*)inventory->wheelA)[inventory->selectedA].cost) {
        Sfx__Play2D("buzzer", 1.0f, 0, 0.0f);
        ShowHint(&gGame->hints, HINT_NEED_MANA, 2.0f, 1);
        CWorld__PlayVoiceOver(gWorld, "GENP010", 4);
    } else
        AvatarRoamStandard__StopItemEffect(self);
}

// Complains when there is less than 1 mana. Otherwise it calls an empty function.
void fn_8012B6F4(AvatarRoamStandard* self)
{
    float least = 1.0f;     // also the volume: one variable for both
    if (AvatarInventory__GetAmount(self->avatar->inventory, AVATAR_ITEM_JUJU) < least) {
        Sfx__Play2D("buzzer", least, 0, 0.0f);
        ShowHint(&gGame->hints, HINT_NEED_MANA, 2.0f, 1);
        CWorld__PlayVoiceOver(gWorld, "GENP010", 4);
    } else
        fn_8012BF34(self);
}

void fn_8012B7A0(AvatarRoamStandard* self) {}

void fn_8012B7A4(AvatarRoamStandard* self) {}

// The jump button: a jump, or a dash when the avatar can jump again in the air. Not on a steep slope or on sliding ice.
void AvatarRoamStandard__OnJump(AvatarRoamStandard* self)
{
    if (OnSteepGround(self->mode)) return;
    if (self->mode->surface == (int)gWorld->surfaceIceSlide) return;
    if (self->canDoubleJump) {
        self->jumpStartTime = gTime.prevTime;
        AvatarInventory__WantsPower(self->avatar->inventory);
        AvatarRoamStandard__MidAirDash(self);
    } else
        AvatarRoamStandard__Jump(self, 0);
}

// Jumps at the animal that can be ridden, whose place is in goal.
void AvatarRoamStandard__JumpAtMount(AvatarRoamStandard* self)
{
    if (OnSteepGround(self->mode)) return;
    if (self->avatar->inventory->handItem != 1) {
        if (self->canDoubleJump) self->jumpStartTime = gTime.prevTime;
        AvatarRoamStandard__Jump(self, 0);
    }
    Vec3f push = self->goal - self->avatar->pos;
    push.Normalize();
    Self(push).y += 0.6f;
    push = push * 7.0f;
    self->avatar->vel += push;
}

// Dash in the air, only out of a jump that still rises fast enough.
void AvatarRoamStandard__MidAirDash(AvatarRoamStandard* self)
{
    if (Avatar__GetThwarkState((char*)self->avatar)) return;
    if (!self->canDoubleJump) return;
    AvatarModeRoam* mode = self->mode;
    int onGround = mode->onGround;
    if (onGround) return;
    CAvatar* avatar = self->avatar;
    if (avatar->ts->threads[TS_THREAD_ANIM]->label != SCRIPT_JUMP) return;
    if (avatar->vel.y <= mode->tuning.form->DoubleJumpYVelocityThreshold) return;
    SetScriptInt(avatar, "bIsMidAirDashing", 1, TS_THREAD_ANIM);
    CAvatar__StartAnimation(self->avatar, SCRIPT_DASH, self->mode->onGround ^ 1, 0, TS_THREAD_ANIM, 1);
    self->unk_2F0 = -1;
    self->jumpStartTime = 0.0f;
    self->unk_324 = onGround;
    self->mode->jumps++;
    self->unk_320 = 1;
}

// Jumps, with script 0x3500 instead of 0x300 if alternative is set. From the ground, also a moment after leaving it, the jump
// is a strong one (unk_324) if there is mana for it. In the air one more jump is possible (unk_320): while the first one rises
// fast enough, or when bit 1 (at least 0.5 above the floor) or bit 2 of tripFlags allows it.
void AvatarRoamStandard__Jump(AvatarRoamStandard* self, int alternative)
{
    if (self->avatar->healthState > 2) return;
    if (!self->jumping && !self->canDoubleJump && !IsLate(self->mode->tuning.JumpLaunchWindow, gTime.prevTime, self->leftGroundTime)
        && (self->avatar->ts->threads[TS_THREAD_ANIM]->label != SCRIPT_JUMP || !self->mode->onGround)) {
        if (alternative) CAvatar__StartAnimation(self->avatar, SCRIPT_JUMP_ALT, self->mode->onGround ^ 1, 0, TS_THREAD_ANIM, 1);
        else CAvatar__StartAnimation(self->avatar, SCRIPT_JUMP, self->mode->onGround ^ 1, 0, TS_THREAD_ANIM, 1);
        self->unk_2F0 = -1;
        self->jumpStartTime = 0.0f;
        self->unk_2E4 = 0.0f;
        self->jumping = 1;
        self->unk_320 = 0;
        self->mode->airborne = 0;
        self->mode->jumps = 0;
        if (AvatarInventory__WantsPower(self->avatar->inventory) && HasJuju(self->avatar->inventory, self->avatar->tuning.jujuJumpCost))
            self->unk_324 = 1;
        else
            self->unk_324 = 0;
    } else if (self->canDoubleJump && !OnGround(self->mode) && self->avatar->ts->threads[TS_THREAD_ANIM]->label == SCRIPT_JUMP
               && !self->unk_324 && !self->unk_320) {
        if (self->avatar->vel.y <= self->mode->tuning.form->DoubleJumpYVelocityThreshold) return;
        if (alternative) CAvatar__StartAnimation(self->avatar, SCRIPT_JUMP_ALT, 1, 0, TS_THREAD_ANIM, 1);
        else CAvatar__StartAnimation(self->avatar, SCRIPT_JUMP, 1, 0, TS_THREAD_ANIM, 1);
        self->unk_2F0 = -1;
        self->jumpStartTime = 0.0f;
        self->unk_2E4 = 0.0f;
        self->unk_324 = 0;
        self->jumping = 1;
        self->unk_320 = 1;
        self->mode->airborne = 1;
    } else if (!self->mode->onGround && !self->unk_320 && (self->avatar->tripFlags & 2)) {
        F32 unused[16];                 // only reserves its stack space
        F32 floor;
        self->avatar->floorHeight->Get(&floor);
        if (self->avatar->pos.y - floor <= 0.5f) return;
        CAvatar__StartAnimation(self->avatar, SCRIPT_JUMP, self->mode->onGround ^ 1, 0, TS_THREAD_ANIM, 1);
        self->unk_2F0 = -1;
        self->jumpStartTime = 0.0f;
        self->unk_2E4 = 0.0f;
        self->unk_324 = 0;
        self->jumping = 1;
        self->unk_320 = 1;
        self->mode->airborne = 1;
    } else if ((self->avatar->tripFlags & 4) && !self->mode->onGround && self->avatar->inventory->handItem != 1) {
        CAvatar__StartAnimation(self->avatar, SCRIPT_JUMP, 1, 0, TS_THREAD_ANIM, 1);
        self->unk_2F0 = -1;
        self->jumpStartTime = 0.0f;
        self->unk_2E4 = 0.0f;
        self->unk_324 = 0;
        self->jumping = 1;
        self->unk_320 = 1;
        self->mode->airborne = 1;
        self->avatar->tripFlags &= ~4;
    }
}

void fn_8012BEFC(AvatarRoamStandard* self) {}

void fn_8012BF00(AvatarRoamStandard* self)
{
    fn_8012BF34(self);
    AvatarRoamStandard__StopItemEffect(self);
}

void fn_8012BF34(AvatarRoamStandard* self) {}

// Releases the effect of the item in use.
void AvatarRoamStandard__StopItemEffect(AvatarRoamStandard* self)
{
    void* emitter = (void*)self->unk_2E0;
    if (emitter) {
        Attacher__FreeById(emitter);
        self->unk_2E0 = 0;
    }
}

// Selects the next item of the wheel and ends the effect of the last one.
void AvatarRoamStandard__SelectNextItem(AvatarRoamStandard* self)
{
    if (SelectNextItem(self->avatar->inventory, 1)) {
        fn_8012BF34(self);
        AvatarRoamStandard__StopItemEffect(self);
    }
}

// Selects the previous item of the wheel.
void AvatarRoamStandard__SelectPreviousItem(AvatarRoamStandard* self)
{
    if (SelectNextItem(self->avatar->inventory, -1)) {
        fn_8012BF34(self);
        AvatarRoamStandard__StopItemEffect(self);
    }
}

// Starts to swing the bolas for a throw (bolaMode 1), unless a throw is still running.
void AvatarRoamStandard__StartBolaThrow(AvatarRoamStandard* self)
{
    if (WasPressed(self->avatar->input, INPUT_Z)) return;
    S16 script = CurrentScript(self->avatar->ts, TS_THREAD_ANIM);
    if (script == 0x4301) return;
    if (script == 0x4305) return;
    if (!HasControl(self->avatar)) return;
    int mode = GetScriptInt(self->avatar, "bolaMode", TS_THREAD_ANIM2);
    int state = GetScriptInt(self->avatar, "bolaState", TS_THREAD_ANIM2);
    if (mode) return;
    if (state) return;
    SetScriptInt(self->avatar, "bolaMode", 1, TS_THREAD_ANIM2);
    AvatarRoamStandard__StartBolaSwing(self);
}

// Starts to swing the bolas in bolaMode 2.
void AvatarRoamStandard__StartBolaMode2(AvatarRoamStandard* self)
{
    if (WasPressed(self->avatar->input, INPUT_Z)) return;
    if (TestFlags(self->avatar, 1)) return;
    int mode = GetScriptInt(self->avatar, "bolaMode", TS_THREAD_ANIM2);
    int state = GetScriptInt(self->avatar, "bolaState", TS_THREAD_ANIM2);
    if (!HasControl(self->avatar)) return;
    if (mode) return;
    if (state) return;
    SetScriptInt(self->avatar, "bolaMode", 2, TS_THREAD_ANIM2);
    AvatarRoamStandard__StartBolaSwing(self);
}

// Plays the swing of the bolas on the upper body.
void AvatarRoamStandard__StartBolaSwing(AvatarRoamStandard* self)
{
    if (!HasControl(self->avatar)) return;
    S16 script = CurrentScript(self->avatar->ts, TS_THREAD_ANIM);
    if (script == 0x4100 || script == 0x4400) return;
    CurrentScript(self->avatar->ts, TS_THREAD_ANIM2);
    if (GetScriptInt(self->avatar, "bolaState", TS_THREAD_ANIM2)) return;
    AvatarRoamStandard__StartBolaTask((char*)self);
    CAvatar__StartAnimation(self->avatar, 0x400, 0, 1, TS_THREAD_ANIM2, 1);
}

void AvatarRoamStandard__OnBolaRelease(AvatarRoamStandard* self) { AvatarRoamStandard__ReleaseBolas(self, 0); }

void AvatarRoamStandard__OnBolaReleaseAlt(AvatarRoamStandard* self)
{
    if (TestFlags(self->avatar, 1)) CAvatar__ClearFlags(self->avatar, 1);
    else AvatarRoamStandard__ReleaseBolas(self, 1);
}

// Throws the bolas that swing in bolaMode 1, with different scripts for standing and running. With the shift button held, mana
// for the throw and at least power level 5 it is a strong throw, which looks different if alternative is set.
void AvatarRoamStandard__ReleaseBolas(AvatarRoamStandard* self, int alternative)
{
    if (self->avatar->health == 0.0f || !HasControl(self->avatar)) {
        SetScriptInt(self->avatar, "bolaState", 0, TS_THREAD_ANIM2);
        SetScriptInt(self->avatar, "bolaMode", 0, TS_THREAD_ANIM2);
        return;
    }
    CurrentScript(self->avatar->ts, TS_THREAD_ANIM);
    S16 upper = CurrentScript(self->avatar->ts, TS_THREAD_ANIM2);
    if (GetScriptInt(self->avatar, "bolaMode", TS_THREAD_ANIM2) == 1) {
        int state = GetScriptInt(self->avatar, "bolaState", TS_THREAD_ANIM2);
        float speed = GetScriptFloat(self->avatar, "longitudinalSpeed", TS_THREAD_ANIM);
        switch (state) {
        case 0:
            break;
        case 1:
        case 2:
        case 3:
            if (upper == 0x403 || upper == 0x404) break;
            if (speed < 0.002) {
                if (AvatarInventory__WantsPower(self->avatar->inventory) && HasJuju(self->avatar->inventory, self->avatar->tuning.jujuBolaThrowCost)
                    && self->avatar->powerLevel > 4) {
                    AvatarInventory__PayJuju(self->avatar->inventory, 0, self->avatar->tuning.jujuBolaThrowCost);
                    if (alternative == 0) CAvatar__StartAnimation(self->avatar, 0x4302, 1, 1, TS_THREAD_ANIM, 1);
                    else CAvatar__StartAnimation(self->avatar, 0x4307, 1, 1, TS_THREAD_ANIM, 1);
                } else
                    CAvatar__StartAnimation(self->avatar, 0x4301, 1, 1, TS_THREAD_ANIM, 1);
                CAvatar__StartAnimation(self->avatar, 0x402, 1, 1, TS_THREAD_ANIM2, 1);
            } else {
                if (AvatarInventory__WantsPower(self->avatar->inventory) && HasJuju(self->avatar->inventory, self->avatar->tuning.jujuBolaThrowCost)
                    && self->avatar->powerLevel > 4) {
                    AvatarInventory__PayJuju(self->avatar->inventory, 0, self->avatar->tuning.jujuBolaThrowCost);
                    CAvatar__StartAnimation(self->avatar, 0x404, 1, 1, TS_THREAD_ANIM2, 1);
                    if (alternative == 0) CAvatar__StartAnimation(self->avatar, 0x4306, 1, 1, TS_THREAD_ANIM, 1);
                    else CAvatar__StartAnimation(self->avatar, 0x4308, 1, 1, TS_THREAD_ANIM, 1);
                } else {
                    CAvatar__StartAnimation(self->avatar, 0x403, 1, 1, TS_THREAD_ANIM2, 1);
                    CAvatar__StartAnimation(self->avatar, 0x4305, 1, 1, TS_THREAD_ANIM, 1);
                }
            }
        }
    }
}

// Throws the bolas that swing in bolaMode 2. The swing is dropped when the game is paused, or without control or health.
void AvatarRoamStandard__ReleaseBolaMode2(AvatarRoamStandard* self)
{
    if (TestFlags(self->avatar, 1)) {
        CAvatar__ClearFlags(self->avatar, 1);
        return;
    }
    if (gTime.mode == Clock::kPaused || !HasControl(self->avatar)) {
        SetScriptInt(self->avatar, "bolaState", 0, TS_THREAD_ANIM2);
        SetScriptInt(self->avatar, "bolaMode", 0, TS_THREAD_ANIM2);
        return;
    }
    CAvatar* avatar = self->avatar;
    if (avatar->health == 0.0f) {
        SetScriptInt(avatar, "bolaState", 0, TS_THREAD_ANIM2);
        SetScriptInt(self->avatar, "bolaMode", 0, TS_THREAD_ANIM2);
        return;
    }
    CurrentScript(avatar->ts, TS_THREAD_ANIM);
    int state = GetScriptInt(self->avatar, "bolaState", TS_THREAD_ANIM2);
    if (GetScriptInt(self->avatar, "bolaMode", TS_THREAD_ANIM2) == 2 && state != 0 && state >= 0 && state <= 3) {
        CAvatar__StartAnimation(self->avatar, 0x4303, 1, 1, TS_THREAD_ANIM, 1);
        CAvatar__StartAnimation(self->avatar, 0x402, 1, 1, TS_THREAD_ANIM2, 1);
    }
}
}
