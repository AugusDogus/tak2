// AvatarRoamStandard, on foot: what each button does at the moment, then the handlers for jumping, the item wheel and the bolas.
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

// CAvatar::heldWeapon, the weapon in use
enum { WEAPON_MELEE = 0, WEAPON_BOLAS = 1 };

// More items of the avatar (AvatarItem).
enum { ITEM_TIKI = 4, ITEM_THWARK = 5, ITEM_MAGIC_SPHERE = 13 };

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
void ShowHint(HintTable* hints, int hint, float seconds, int locked) asm("HintTable__Show");
int CurrentAnimation(ts_Actor* ts, int thread) asm("ts_GetCurrentScript");
void SetScriptVar(CAvatar* avatar, const char* name, int value, int thread) asm("CActor__SetAnimScriptVarInt");
int GetScriptVar(CAvatar* avatar, const char* name, int thread) asm("AvatarGetScriptVarInt");
float GetScriptVarFloat(CAvatar* avatar, const char* name, int thread) asm("AvatarGetScriptVarFloat");
int HasControl(CAvatar* avatar) asm("CAvatar__IsControlEnabled");
int WasPressed(AvatarInput* input, int button) asm("AvatarInput__IsPressed");
int TestFlags(CAvatar* avatar, int flags) asm("CAvatar__HasFlags");       // CAvatar::unk_218
}

static inline void Bind(AvatarInputMap& map, int input, int event, Functor* handler) { map.handlers[input][event] = handler; }
static inline void Bind(AvatarInputMap& map, int input, Functor* pressed, Functor* held, Functor* released)
{
    Bind(map, input, AVATAR_INPUT_PRESSED, pressed);
    Bind(map, input, AVATAR_INPUT_HELD, held);
    Bind(map, input, AVATAR_INPUT_RELEASED, released);
}
static inline int HandsFree(const AvatarInventory* inventory) { return inventory->handItem == 0 ||
    inventory->handItem == ITEM_THWARK; }
static inline int HasGuise(const AvatarInventory* inventory) { return inventory->guise != 0; }
static inline int NoAttack() { return (gLevels[gWorld->setup->level].flags >> 8) & 1; }     // LEVEL_NO_ATTACK
static inline int WasShownEnough(CGameMgr* game, int hint)
{
    HintTable& table = game->hints;
    return game->hints.hints[hint].maxCount && table.hints[hint].count == game->hints.hints[hint].maxCount;
}
static inline int TakeFormButtonUsed(CAvatar* avatar)
{
    int old = avatar->formButtonUsed;
    avatar->formButtonUsed = 0;
    return old;
}
static inline int FleaIsReady(const AvatarRoamFlea& state)
{
    if (!state.hasFlea) return 0;
    return state.flea->ts->scriptFlags & 1;
}
static inline int OnGround(const AvatarModeRoam* mode) { return mode->onGround; }
static inline bool HasJuju(AvatarInventory* inventory, float cost)
{
    return AvatarInventory__GetAmount(inventory, AVATAR_ITEM_JUJU) >= cost;
}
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
        Bind(self->inputs, AVATAR_INPUT_B, 0, 0, 0);
        Bind(self->inputs, AVATAR_INPUT_L_B, 0, 0, 0);
        Bind(self->inputs, AVATAR_INPUT_Y, 0, 0, 0);
        Bind(self->inputs, AVATAR_INPUT_L_Y, 0, 0, 0);
        Bind(self->inputs, AVATAR_INPUT_L_X, 0, 0, 0);
        Bind(self->inputs, AVATAR_INPUT_X, 0, 0, 0);
        Bind(self->inputs, AVATAR_INPUT_L_X, 0, 0, 0);     // again
        return;
    }
    if (self->avatar->held == 0)
        Bind(self->inputs, AVATAR_INPUT_L_X, &self->onPressSpiritAttack, &self->onHoldSpiritAttack, &self->onReleaseSpiritAttack);
    else Bind(self->inputs, AVATAR_INPUT_L_X, 0, 0, 0);

    if (HandsFree(self->avatar->inventory) && CAvatar__FindCreatureToRide(self->avatar, &self->goal) && self->mode->onGround) {
        Bind(self->inputs, AVATAR_INPUT_X, AVATAR_INPUT_PRESSED, &self->onJumpAtMount);
    } else if (self->avatar->useEvent) {
        Bind(self->inputs, AVATAR_INPUT_X, AVATAR_INPUT_PRESSED, &self->mode->onSendUseEvent);
    } else if (FindNearby(self->avatar, kClass_Device, DEVICE_ANIMAL_TOTEM, &self->avatar->usedDevice, 5.0f, Rad(360.0f), 0, 5.0f)
               && CDevice__IsActive((CDevice*)self->avatar->usedDevice) && CAvatar__CanChangeForm(self->avatar) &&
                   !TakeFormButtonUsed(self->avatar)) {
        hint = HINT_BECOME_ANIMAL;
        Bind(self->inputs, AVATAR_INPUT_X, AVATAR_INPUT_PRESSED, &self->mode->onUseAnimalTotem);
    } else if (gWorld->setup->level == LEVEL_ST2MJINT
               && FindNearby(self->avatar, kClass_Device, DEVICE_CHOOSE_ANIMAL, &self->avatar->usedDevice, 4.0f, Rad(90.0f), 0, 1.0f)
               && self->mode->onGround) {
        Bind(self->inputs, AVATAR_INPUT_X, AVATAR_INPUT_PRESSED, &self->mode->onUseChooseAnimal);
        switch (((CDevice*)self->avatar->usedDevice)->id) {
        default: hint = HINT_CHOOSE_EAGLE; break;
        case 1: hint = HINT_CHOOSE_JAGUAR; break;
        case 2: hint = HINT_CHOOSE_DRAGON; break;
        case 4: hint = HINT_CHOOSE_PIRANHA; break;
        }
    } else if (FindNearby(self->avatar, kClass_Device, DEVICE_TELESCOPE, &self->avatar->usedDevice, 1.5f, Rad(90.0f), 0, 1.0f)
               && self->mode->onGround) {
        Bind(self->inputs, AVATAR_INPUT_X, AVATAR_INPUT_PRESSED, &self->mode->onStartLook);
        hint = HINT_TELESCOPE;
    } else if (HandsFree(self->avatar->inventory)
               && FindNearby(self->avatar, kClass_Device, DEVICE_SHRINE, &self->avatar->usedDevice, 1.5f, Rad(90.0f), 0, 1.0f)
               && (((CDevice*)self->avatar->usedDevice)->id & self->avatar->inventory->slots[ITEM_TIKI].flags) &&
                   self->mode->onGround) {
        if (CPersistentData__GetInt(&gGame->persistentData, "phase") > 0)
            PersistentData__SetValue(&gGame->persistentData, "shrinevisited", "", gWorld->setup->level, 1);
        self->avatar->inventory->itemToPlace = ITEM_TIKI;
        hint = HINT_PLACE_TIKI;
        Bind(self->inputs, AVATAR_INPUT_X, AVATAR_INPUT_PRESSED, &self->mode->onStartUseShrine);
    } else if (HandsFree(self->avatar->inventory) && AvatarRoamBoomDust__FindBarrel(self->avatar) && self->mode->onGround) {
        Bind(self->inputs, AVATAR_INPUT_X, AVATAR_INPUT_PRESSED, &self->mode->onStartCarry);
        hint = HINT_CARRY_BARREL;
    } else if (HandsFree(self->avatar->inventory) && CAvatar__FindSheepToPickUp(self->avatar) && self->mode->onGround) {
        Bind(self->inputs, AVATAR_INPUT_X, AVATAR_INPUT_PRESSED, &self->mode->onStartSheep);
        hint = HINT_CARRY_SHEEP;
        hintTime = 0.75f;
        lockHint = 1;
    } else if (self->avatar->goReceiver) {
        Bind(self->inputs, AVATAR_INPUT_X, AVATAR_INPUT_PRESSED, &self->onSendGo);
        answersEvent = 1;
    } else if (self->avatar->heldWeapon == WEAPON_MELEE) {
        Bind(self->inputs, AVATAR_INPUT_X, AVATAR_INPUT_PRESSED, &self->onPressAction);
        if (gGame->guise == 0) Bind(self->inputs, AVATAR_INPUT_L_X, &self->onPressAction, 0, 0);
    } else
        Bind(self->inputs, AVATAR_INPUT_X, AVATAR_INPUT_PRESSED, 0);

    if (self->avatar->goReceiver) {
        if (answersEvent) gWorld->hud->ShowHelpIcon();
        else gWorld->hud->HideHelpIcon();
    }
    if (!WasShownEnough(gGame, HINT_RIDE_BOAR)) {
        CActor* boar = 0;
        FindNearby(self->avatar, kClass_Mover, ACTOR_BOAR, &boar, 4.0f, Rad(90.0f), 0, 1.0f);
        if (boar && (boar->ts->scriptFlags & 0x10)) hint = HINT_RIDE_BOAR;
    }
    // Within 24 units of the post and at most 10 degrees off.
    if (gWorld->setup->level == LEVEL_ST1D2 && self->avatar->heldWeapon == WEAPON_BOLAS) {
        if (!self->avatar->grapnelPost) self->avatar->grapnelPost = (CActor*)CActorMgr__FindSimpleByName("Grapnel_Post");
        if (self->avatar->grapnelPost) {
            Vec3f toPost = self->avatar->grapnelPost->pos - self->avatar->pos;
            if (LenSq(toPost) < 576.0f) {
                float angle = WrapPi(self->avatar->yaw - Yaw(toPost));
                if (Abs(angle) < Rad(10.0f)) hint = HINT_GRAPPLE;
            }
        }
    }
    ShowHint(&gGame->hints, hint, hintTime, lockHint);

    if (!NoAttack()) {
        if (self->avatar->heldWeapon == WEAPON_MELEE) {
            Bind(self->inputs, AVATAR_INPUT_Y, AVATAR_INPUT_HELD, &self->onHoldThrow);
            Bind(self->inputs, AVATAR_INPUT_Y, AVATAR_INPUT_PRESSED, &self->onPressThrow);
            Bind(self->inputs, AVATAR_INPUT_Y, AVATAR_INPUT_RELEASED, &self->onReleaseThrow);
            Bind(self->inputs, AVATAR_INPUT_L_Y, AVATAR_INPUT_RELEASED, &self->onReleaseJujuThrow);
            Bind(self->inputs, AVATAR_INPUT_L_Y, AVATAR_INPUT_HELD, &self->onHoldThrow);
            Bind(self->inputs, AVATAR_INPUT_L_Y, AVATAR_INPUT_PRESSED, &self->onPressThrow);
        } else if (self->avatar->heldWeapon == WEAPON_BOLAS) {
            Bind(self->inputs, AVATAR_INPUT_Y, AVATAR_INPUT_PRESSED, &self->onStartBolaMode2);
            Bind(self->inputs, AVATAR_INPUT_L_Y, AVATAR_INPUT_PRESSED, &self->onStartBolaThrow);
            Bind(self->inputs, AVATAR_INPUT_Y, AVATAR_INPUT_RELEASED, &self->onReleaseBolaMode2);
            Bind(self->inputs, AVATAR_INPUT_L_Y, AVATAR_INPUT_RELEASED, &self->onBolaReleaseAlt);
            Bind(self->inputs, AVATAR_INPUT_Y, AVATAR_INPUT_HELD, 0);
            Bind(self->inputs, AVATAR_INPUT_L_Y, AVATAR_INPUT_HELD, 0);
        }
        if (self->avatar->heldWeapon == WEAPON_MELEE) {
            if (self->mode->onGround) {
                if (self->avatar->charge < 0.25f) {
                    Bind(self->inputs, AVATAR_INPUT_B, AVATAR_INPUT_HELD, &self->onHoldSwing);
                    Bind(self->inputs, AVATAR_INPUT_L_B, AVATAR_INPUT_HELD, &self->onHoldSwing);
                    Bind(self->inputs, AVATAR_INPUT_B, AVATAR_INPUT_PRESSED, &self->onSwing);
                    Bind(self->inputs, AVATAR_INPUT_L_B, AVATAR_INPUT_PRESSED, &self->onSwing);
                    Bind(self->inputs, AVATAR_INPUT_B, AVATAR_INPUT_RELEASED, 0);
                    Bind(self->inputs, AVATAR_INPUT_L_B, AVATAR_INPUT_RELEASED, 0);
                } else {
                    Bind(self->inputs, AVATAR_INPUT_B, AVATAR_INPUT_RELEASED, &self->onSwing);
                    Bind(self->inputs, AVATAR_INPUT_L_B, AVATAR_INPUT_RELEASED, &self->onSwing);
                    Bind(self->inputs, AVATAR_INPUT_B, AVATAR_INPUT_PRESSED, 0);
                    Bind(self->inputs, AVATAR_INPUT_L_B, AVATAR_INPUT_PRESSED, 0);
                }
            } else {
                Bind(self->inputs, AVATAR_INPUT_B, AVATAR_INPUT_PRESSED, &self->onAirAttack);
                Bind(self->inputs, AVATAR_INPUT_B, AVATAR_INPUT_RELEASED, &self->onReleaseAirAttack);
                Bind(self->inputs, AVATAR_INPUT_L_B, AVATAR_INPUT_PRESSED, &self->onAirAttack);
                Bind(self->inputs, AVATAR_INPUT_L_B, AVATAR_INPUT_RELEASED, &self->onReleaseAirAttack);
            }
        } else if (self->avatar->heldWeapon == WEAPON_BOLAS) {
            Bind(self->inputs, AVATAR_INPUT_B, AVATAR_INPUT_PRESSED, &self->onStartBolaThrow);
            Bind(self->inputs, AVATAR_INPUT_B, AVATAR_INPUT_RELEASED, &self->onBolaRelease);
            Bind(self->inputs, AVATAR_INPUT_L_B, AVATAR_INPUT_PRESSED, &self->onStartBolaThrow);
            Bind(self->inputs, AVATAR_INPUT_L_B, AVATAR_INPUT_RELEASED, &self->onBolaRelease);
            Bind(self->inputs, AVATAR_INPUT_B, AVATAR_INPUT_HELD, 0);
            Bind(self->inputs, AVATAR_INPUT_L_B, AVATAR_INPUT_HELD, 0);
        } else
            Bind(self->inputs, AVATAR_INPUT_B, AVATAR_INPUT_PRESSED, 0);
    } else if (self->avatar->inventory->handItem == ITEM_MAGIC_SPHERE) {
        Bind(self->inputs, AVATAR_INPUT_Y, AVATAR_INPUT_PRESSED, &self->onThrowMagicSphere);
        Bind(self->inputs, AVATAR_INPUT_L_Y, AVATAR_INPUT_PRESSED, &self->onThrowMagicSphere);
        Bind(self->inputs, AVATAR_INPUT_B, AVATAR_INPUT_PRESSED, &self->onThrowMagicSphere);
        Bind(self->inputs, AVATAR_INPUT_L_B, AVATAR_INPUT_PRESSED, &self->onThrowMagicSphere);
    } else {
        Bind(self->inputs, AVATAR_INPUT_Y, AVATAR_INPUT_PRESSED, 0);
        Bind(self->inputs, AVATAR_INPUT_L_Y, AVATAR_INPUT_PRESSED, 0);
        Bind(self->inputs, AVATAR_INPUT_B, AVATAR_INPUT_PRESSED, 0);
        Bind(self->inputs, AVATAR_INPUT_L_B, AVATAR_INPUT_PRESSED, 0);
    }
    if (!NoAttack()) {
        if (self->avatar->heldWeapon == WEAPON_MELEE || self->avatar->heldWeapon == WEAPON_BOLAS) {
            Bind(self->inputs, AVATAR_INPUT_R, AVATAR_INPUT_PRESSED, &self->onToggleBolas);
            Bind(self->inputs, AVATAR_INPUT_L_R, AVATAR_INPUT_PRESSED, &self->onToggleBolas);
        } else {
            Bind(self->inputs, AVATAR_INPUT_R, AVATAR_INPUT_PRESSED, 0);
            Bind(self->inputs, AVATAR_INPUT_L_R, AVATAR_INPUT_PRESSED, 0);
        }
    }
    // Z aims the flea, only while the avatar stands still.
    S16 upper = CurrentAnimation(self->avatar->ts, TS_THREAD_ANIM2);
    if (self->mode->onGround && LenSq(self->avatar->vel) < 0.0001f && !self->jumping
        && self->avatar->camera->stack.CurrentId() == kFollowCam && FleaIsReady(self->mode->flea) &&
            !AvatarRoamStandard__IsWeaponShown(self)
        && !HasGuise(self->avatar->inventory) && self->mode->surface != (int)gWorld->surfaceHot && upper != AVATAR_UPPER_BOLA_SWING)
        Bind(self->inputs, AVATAR_INPUT_Z, AVATAR_INPUT_PRESSED, &self->mode->onStartFlea);
    else
        Bind(self->inputs, AVATAR_INPUT_Z, AVATAR_INPUT_PRESSED, 0);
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

// Empty handlers.
void fn_8012B7A0(AvatarRoamStandard* self) {}

void fn_8012B7A4(AvatarRoamStandard* self) {}

// A: a jump, or a dash when the avatar can jump again in the air. Not on a steep slope or on sliding ice.
void AvatarRoamStandard__OnJump(AvatarRoamStandard* self)
{
    if (self->mode->OnSteepGround()) return;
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
    if (self->mode->OnSteepGround()) return;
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
    if (Avatar__GetThwarkState(self->avatar)) return;
    if (!self->canDoubleJump) return;
    AvatarModeRoam* mode = self->mode;
    int onGround = mode->onGround;
    if (onGround) return;
    CAvatar* avatar = self->avatar;
    if (avatar->ts->threads[TS_THREAD_ANIM]->label != AVATAR_ANIM_JUMP) return;
    if (avatar->vel.y <= mode->tuning.form->DoubleJumpYVelocityThreshold) return;
    SetScriptVar(avatar, "bIsMidAirDashing", 1, TS_THREAD_ANIM);
    CAvatar__StartAnimation(self->avatar, AVATAR_ANIM_DASH, self->mode->onGround ^ 1, 0, TS_THREAD_ANIM, 1);
    self->hopFrames = -1;
    self->jumpStartTime = 0.0f;
    self->strongJump = onGround;
    self->mode->dashes++;
    self->airJumpUsed = 1;
}

// Jumps. From the ground, also a moment after leaving it, the jump is a strong one if there is mana for it. In the air one more
// jump is possible: while the first one rises fast enough, after a trampoline (at least 0.5 above the floor) or after a rope.
void AvatarRoamStandard__Jump(AvatarRoamStandard* self, int alternative)
{
    if (self->avatar->healthState > 2) return;
    if (!self->jumping && !self->canDoubleJump &&
        !IsLate(self->mode->tuning.JumpLaunchWindow, gTime.prevTime, self->leftGroundTime) &&
        (self->avatar->ts->threads[TS_THREAD_ANIM]->label != AVATAR_ANIM_JUMP || !self->mode->onGround)) {
        if (alternative)
            CAvatar__StartAnimation(self->avatar, AVATAR_ANIM_JUMP_ALT, self->mode->onGround ^ 1, 0, TS_THREAD_ANIM, 1);
        else CAvatar__StartAnimation(self->avatar, AVATAR_ANIM_JUMP, self->mode->onGround ^ 1, 0, TS_THREAD_ANIM, 1);
        self->hopFrames = -1;
        self->jumpStartTime = 0.0f;
        self->jumpTime = 0.0f;
        self->jumping = 1;
        self->airJumpUsed = 0;
        self->mode->doubleJumping = 0;
        self->mode->dashes = 0;
        if (AvatarInventory__WantsPower(self->avatar->inventory) &&
            HasJuju(self->avatar->inventory, self->avatar->tuning.jujuJumpCost))
            self->strongJump = 1;
        else
            self->strongJump = 0;
    } else if (self->canDoubleJump && !OnGround(self->mode) &&
        self->avatar->ts->threads[TS_THREAD_ANIM]->label == AVATAR_ANIM_JUMP && !self->strongJump && !self->airJumpUsed) {
        if (self->avatar->vel.y <= self->mode->tuning.form->DoubleJumpYVelocityThreshold) return;
        if (alternative) CAvatar__StartAnimation(self->avatar, AVATAR_ANIM_JUMP_ALT, 1, 0, TS_THREAD_ANIM, 1);
        else CAvatar__StartAnimation(self->avatar, AVATAR_ANIM_JUMP, 1, 0, TS_THREAD_ANIM, 1);
        self->hopFrames = -1;
        self->jumpStartTime = 0.0f;
        self->jumpTime = 0.0f;
        self->strongJump = 0;
        self->jumping = 1;
        self->airJumpUsed = 1;
        self->mode->doubleJumping = 1;
    } else if (!self->mode->onGround && !self->airJumpUsed && (self->avatar->tripFlags & AVATAR_TRIP_TRAMPOLINE)) {
        F32 unused[16];                 // only reserves its stack space
        F32 floor;
        self->avatar->floorHeight->Get(&floor);
        if (self->avatar->pos.y - floor <= 0.5f) return;
        CAvatar__StartAnimation(self->avatar, AVATAR_ANIM_JUMP, self->mode->onGround ^ 1, 0, TS_THREAD_ANIM, 1);
        self->hopFrames = -1;
        self->jumpStartTime = 0.0f;
        self->jumpTime = 0.0f;
        self->strongJump = 0;
        self->jumping = 1;
        self->airJumpUsed = 1;
        self->mode->doubleJumping = 1;
    } else if ((self->avatar->tripFlags & AVATAR_TRIP_ROPE) && !self->mode->onGround && self->avatar->inventory->handItem != 1) {
        CAvatar__StartAnimation(self->avatar, AVATAR_ANIM_JUMP, 1, 0, TS_THREAD_ANIM, 1);
        self->hopFrames = -1;
        self->jumpStartTime = 0.0f;
        self->jumpTime = 0.0f;
        self->strongJump = 0;
        self->jumping = 1;
        self->airJumpUsed = 1;
        self->mode->doubleJumping = 1;
        self->avatar->tripFlags &= ~AVATAR_TRIP_ROPE;
    }
}

void fn_8012BEFC(AvatarRoamStandard* self) {}

void AvatarRoamStandard__StopItemEffects(AvatarRoamStandard* self)
{
    fn_8012BF34(self);
    AvatarRoamStandard__StopItemEffect(self);
}

void fn_8012BF34(AvatarRoamStandard* self) {}

// Releases the effect of the item in use.
void AvatarRoamStandard__StopItemEffect(AvatarRoamStandard* self)
{
    void* emitter = (void*)self->itemEmitter;
    if (emitter) {
        Attacher__FreeById((U32)emitter);
        self->itemEmitter = 0;
    }
}

// Selects the next item of the wheel and ends the effect of the last one.
void AvatarRoamStandard__SelectNextItem(AvatarRoamStandard* self)
{
    if (AvatarInventory__TurnWheel(self->avatar->inventory, 1)) {
        fn_8012BF34(self);
        AvatarRoamStandard__StopItemEffect(self);
    }
}

// Selects the previous item of the wheel.
void AvatarRoamStandard__SelectPreviousItem(AvatarRoamStandard* self)
{
    if (AvatarInventory__TurnWheel(self->avatar->inventory, -1)) {
        fn_8012BF34(self);
        AvatarRoamStandard__StopItemEffect(self);
    }
}

// B or L + Y with the bolas: starts to swing them for a throw (bolaMode 1), unless a throw is still running.
void AvatarRoamStandard__StartBolaThrow(AvatarRoamStandard* self)
{
    if (WasPressed(self->avatar->input, AVATAR_INPUT_Z)) return;
    S16 animation = CurrentAnimation(self->avatar->ts, TS_THREAD_ANIM);
    if (animation == AVATAR_ANIM_BOLA_THROW) return;
    if (animation == AVATAR_ANIM_BOLA_RUN_THROW) return;
    if (!HasControl(self->avatar)) return;
    int mode = GetScriptVar(self->avatar, "bolaMode", TS_THREAD_ANIM2);
    int state = GetScriptVar(self->avatar, "bolaState", TS_THREAD_ANIM2);
    if (mode) return;
    if (state) return;
    SetScriptVar(self->avatar, "bolaMode", 1, TS_THREAD_ANIM2);
    AvatarRoamStandard__StartBolaSwing(self);
}

// Y with the bolas: starts to swing them in bolaMode 2.
void AvatarRoamStandard__StartBolaMode2(AvatarRoamStandard* self)
{
    if (WasPressed(self->avatar->input, AVATAR_INPUT_Z)) return;
    if (TestFlags(self->avatar, 1)) return;
    int mode = GetScriptVar(self->avatar, "bolaMode", TS_THREAD_ANIM2);
    int state = GetScriptVar(self->avatar, "bolaState", TS_THREAD_ANIM2);
    if (!HasControl(self->avatar)) return;
    if (mode) return;
    if (state) return;
    SetScriptVar(self->avatar, "bolaMode", 2, TS_THREAD_ANIM2);
    AvatarRoamStandard__StartBolaSwing(self);
}

// Plays the swing of the bolas on the upper body.
void AvatarRoamStandard__StartBolaSwing(AvatarRoamStandard* self)
{
    if (!HasControl(self->avatar)) return;
    S16 animation = CurrentAnimation(self->avatar->ts, TS_THREAD_ANIM);
    if (animation == AVATAR_ANIM_KUNG_LAO || animation == AVATAR_ANIM_JUMP_ROLL) return;
    CurrentAnimation(self->avatar->ts, TS_THREAD_ANIM2);
    if (GetScriptVar(self->avatar, "bolaState", TS_THREAD_ANIM2)) return;
    AvatarRoamStandard__StartBolaTask(self);
    CAvatar__StartAnimation(self->avatar, AVATAR_UPPER_BOLA_SWING, 0, 1, TS_THREAD_ANIM2, 1);
}

// B released with the bolas, then L + Y released.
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
        SetScriptVar(self->avatar, "bolaState", 0, TS_THREAD_ANIM2);
        SetScriptVar(self->avatar, "bolaMode", 0, TS_THREAD_ANIM2);
        return;
    }
    CurrentAnimation(self->avatar->ts, TS_THREAD_ANIM);
    S16 upper = CurrentAnimation(self->avatar->ts, TS_THREAD_ANIM2);
    if (GetScriptVar(self->avatar, "bolaMode", TS_THREAD_ANIM2) == 1) {
        int state = GetScriptVar(self->avatar, "bolaState", TS_THREAD_ANIM2);
        float speed = GetScriptVarFloat(self->avatar, "longitudinalSpeed", TS_THREAD_ANIM);
        switch (state) {
        case 0:
            break;
        case 1:
        case 2:
        case 3:
            if (upper == AVATAR_UPPER_BOLA_RUN_THROW || upper == AVATAR_UPPER_BOLA_RUN_THROW_JUJU) break;
            if (speed < 0.002) {
                if (AvatarInventory__WantsPower(self->avatar->inventory) &&
                    HasJuju(self->avatar->inventory, self->avatar->tuning.jujuBolaThrowCost)
                    && self->avatar->powerLevel > 4) {
                    AvatarInventory__PayJuju(self->avatar->inventory, 0, self->avatar->tuning.jujuBolaThrowCost);
                    if (alternative == 0)
                        CAvatar__StartAnimation(self->avatar, AVATAR_ANIM_BOLA_THROW_JUJU, 1, 1, TS_THREAD_ANIM, 1);
                    else CAvatar__StartAnimation(self->avatar, AVATAR_ANIM_BOLA_THROW_JUJU_ALT, 1, 1, TS_THREAD_ANIM, 1);
                } else
                    CAvatar__StartAnimation(self->avatar, AVATAR_ANIM_BOLA_THROW, 1, 1, TS_THREAD_ANIM, 1);
                CAvatar__StartAnimation(self->avatar, AVATAR_UPPER_BOLA_THROW, 1, 1, TS_THREAD_ANIM2, 1);
            } else {
                if (AvatarInventory__WantsPower(self->avatar->inventory) &&
                    HasJuju(self->avatar->inventory, self->avatar->tuning.jujuBolaThrowCost)
                    && self->avatar->powerLevel > 4) {
                    AvatarInventory__PayJuju(self->avatar->inventory, 0, self->avatar->tuning.jujuBolaThrowCost);
                    CAvatar__StartAnimation(self->avatar, AVATAR_UPPER_BOLA_RUN_THROW_JUJU, 1, 1, TS_THREAD_ANIM2, 1);
                    if (alternative == 0)
                        CAvatar__StartAnimation(self->avatar, AVATAR_ANIM_BOLA_RUN_THROW_JUJU, 1, 1, TS_THREAD_ANIM, 1);
                    else CAvatar__StartAnimation(self->avatar, AVATAR_ANIM_BOLA_RUN_THROW_JUJU_ALT, 1, 1, TS_THREAD_ANIM, 1);
                } else {
                    CAvatar__StartAnimation(self->avatar, AVATAR_UPPER_BOLA_RUN_THROW, 1, 1, TS_THREAD_ANIM2, 1);
                    CAvatar__StartAnimation(self->avatar, AVATAR_ANIM_BOLA_RUN_THROW, 1, 1, TS_THREAD_ANIM, 1);
                }
            }
        }
    }
}

// Y released: throws the bolas that swing in bolaMode 2. The swing is dropped when the game is paused, or without control or health.
void AvatarRoamStandard__ReleaseBolaMode2(AvatarRoamStandard* self)
{
    if (TestFlags(self->avatar, 1)) {
        CAvatar__ClearFlags(self->avatar, 1);
        return;
    }
    if (gTime.mode == Clock::kPaused || !HasControl(self->avatar)) {
        SetScriptVar(self->avatar, "bolaState", 0, TS_THREAD_ANIM2);
        SetScriptVar(self->avatar, "bolaMode", 0, TS_THREAD_ANIM2);
        return;
    }
    CAvatar* avatar = self->avatar;
    if (avatar->health == 0.0f) {
        SetScriptVar(avatar, "bolaState", 0, TS_THREAD_ANIM2);
        SetScriptVar(self->avatar, "bolaMode", 0, TS_THREAD_ANIM2);
        return;
    }
    CurrentAnimation(avatar->ts, TS_THREAD_ANIM);
    int state = GetScriptVar(self->avatar, "bolaState", TS_THREAD_ANIM2);
    if (GetScriptVar(self->avatar, "bolaMode", TS_THREAD_ANIM2) == 2 && state != 0 && state >= 0 && state <= 3) {
        CAvatar__StartAnimation(self->avatar, AVATAR_ANIM_BOLA_MODE_2_THROW, 1, 1, TS_THREAD_ANIM, 1);
        CAvatar__StartAnimation(self->avatar, AVATAR_UPPER_BOLA_THROW, 1, 1, TS_THREAD_ANIM2, 1);
    }
}
}
