// AvatarRoamStandard, the handlers of the attack buttons: swinging and throwing the thwark, the blowgun, the bolas.
#define OWNS_8012C6E0
#include "game/functions.h"
#include "game/actor_types.h"
#include "game/avatar.h"
#include "game/engine.h"
#include "game/events.h"
#include "game/level.h"
#include "game/list.h"
#include "game/script.h"
#include "game/simple.h"
#include "game/world.h"
#include "math/geom.h"

// Animations of the avatar: script labels, the entry in the high byte. The names are descriptive.
enum {
    ANIM_THROW_HELD = 0x500,            // what the avatar carries
    ANIM_BLOWGUN = 0x3000,
    ANIM_BLOWGUN_AIR = 0x3100,
    ANIM_RESPAWNED = 0x3700,
    ANIM_SWING = 0x3E00,                // the steps of the combination are 0x3E01 and up
    ANIM_SWING_1 = 0x3E01,
    ANIM_SWING_2 = 0x3E02,
    ANIM_KUNG_LAO = 0x4100,             // attack after a double jump
    ANIM_KUNG_LAO_JUJU = 0x4101,
    ANIM_SWING_BACK = 0x4200,           // turns to something behind the avatar
    ANIM_JUMP_ROLL = 0x4400,
    ANIM_JUMP_ROLL_JUJU = 0x4401,
    ANIM_CHARGE_SWING_A = 0x5500,
    ANIM_CHARGE_SWING_B = 0x5501,
    ANIM_SWING_CHARGED_A = 0x5502,      // fully charged
    ANIM_SWING_CHARGED_B = 0x5503,
    ANIM_CHARGED_SWING_B = 0x5600,
    ANIM_CHARGED_SWING_A = 0x5601,
    ANIM_CHARGED_SWING_JUJU_A = 0x5602,
    ANIM_CHARGED_SWING_JUJU_B = 0x5603,
    ANIM_CHARGE_THROW = 0x5B00,
    ANIM_THROW_CHARGED = 0x5B01,        // fully charged
    ANIM_CHARGED_THROW = 0x5C00,
    ANIM_CHARGED_THROW_JUJU = 0x5C01,
    ANIM_THROW = 0x6A00
};

// Script variable thwarkState (Avatar__GetThwarkState), what is done with the thwark while a button is held (descriptive names).
enum ThwarkState {
    THWARK_IDLE = 0,
    THWARK_CHARGE_SWING_A = 1,
    THWARK_CHARGE_SWING_B = 2,
    THWARK_CHARGE_THROW = 3,
    THWARK_RELEASE_SWING_B = 4,
    THWARK_RELEASE_SWING_A = 5,
    THWARK_RELEASE_THROW = 6,
    THWARK_RELEASE_THROW_JUJU = 7
};

// Buttons in the combination history (AvatarRoamStandard__PushComboButton): B, Y, X.
enum { COMBO_NONE = 0, COMBO_SWING = 1, COMBO_THROW = 2, COMBO_ACTION = 3 };

// More items of the avatar (AvatarItem).
enum { ITEM_THWARK = 5, ITEM_BOLAS = 6, ITEM_MAGIC_SPHERE = 13 };

// CAvatar::unk_6374, the weapon in use.
enum { WEAPON_MELEE = 0, WEAPON_BOLAS = 1 };

// Values of the script variable grenadeType.
enum { THROW_THWARK = 0x29, THROW_THWARK_JUJU = 0x2A, THROW_MAGIC_SPHERE = 0x35 };

// ts_Actor::scriptFlags of the avatar: the attack has the power of the juju.
enum { kScriptJujuAttack = 0x40000 };

// Seconds that a button is held until the attack starts to charge, and until it is charged.
#define CHARGE_START 0.25f
#define CHARGE_FULL 0.55f

// Arguments of the task AvatarRoamStandard__BolaTask.
struct BolaTaskArgs {
    GP(ts_Actor) ts;
    GP(CAvatar) avatar;
    GP(S32) running;                    // cleared at the end
};

extern "C" {
extern S32 lbl_80405124[2];             // COMBO_THROW after COMBO_SWING
extern S32 lbl_8040512C[2];             // COMBO_ACTION after COMBO_SWING
extern S32 lbl_80404E08;                // the thwark is used in the last level, instead of the dreamshaker
extern GP(Task) lbl_80405F20;           // the running task
extern Vec3f lbl_803D613C;              // zero
extern F32 lbl_80406F8C;                // 180 / pi

void SetScriptVar(CAvatar* avatar, const char* name, int value, int thread) asm("CActor__SetAnimScriptVarInt");
int GetScriptVar(CAvatar* avatar, const char* name, int thread) asm("AvatarGetScriptVarInt");
void SendEvent(CEventDispatcher* events, int id, void* data, void* sender, EventHandler* to) asm("CEventDispatcher__Send");
Task* StartTask(void (*run)(), int, int id, int priority, int stackSize, int argSize, int) asm("Task__Create");

void AvatarRoamStandard__SetThwarkState(AvatarRoamStandard* self, int state);
void AvatarRoamStandard__BolaTask();
void AvatarRoamStandard__PushComboButton(AvatarRoamStandard* self, int button);
int AvatarRoamStandard__MatchCombo(AvatarRoamStandard* self, S32* buttons, int count);
}

static inline int Animation(CAvatar* avatar, int thread) { return (S16)ts_GetCurrentScript((char*)avatar->ts, thread); }
static inline int HasControl(CAvatar* avatar) { return CAvatar__IsControlEnabled((char*)avatar); }
static inline int GetThwarkState(CAvatar* avatar) { return Avatar__GetThwarkState((char*)avatar); }

static inline bool HasJuju(CAvatar* avatar, float cost) { return AvatarInventory__GetAmount(avatar->inventory, AVATAR_ITEM_JUJU) >= cost; }
static inline void SpendJuju(CAvatar* avatar, float cost) { AvatarInventory__PayJuju(avatar->inventory, 0, cost); }

// Does the avatar carry a nightmare puffer? A macro, since an inline function gives other code.
#define HOLDS_PUFFER(avatar) \
    ((avatar)->held && IsType((avatar)->held, kClass_Enemy) && \
     ((CSimple*)(CActor*)(avatar)->held)->actorType == ACTOR_NIGHTMAREPUFFER)

// Gives the avatar the thwark if it has none, and puts it into the hand.
static inline void TakeThwark(AvatarRoamStandard* self)
{
    AvatarInventory__AddItem(self->avatar->inventory, ITEM_THWARK, 0, 1.0f);
    AvatarInventory__TakeInHand(self->avatar->inventory, ITEM_THWARK, 0);
}

static inline int OnGround(const AvatarModeRoam* mode) { return mode->onGround; }

static inline void TurnTo(AvatarModeRoam* mode, int yawMode, float a, float b, float yaw)
{
    mode->yawMode = yawMode;
    mode->goalYaw = yaw;
    mode->unk_27F0 = a;
    mode->unk_27E8 = b;
}

extern "C" {
// B, on the ground: swings the thwark. After a long press it is the charged swing. If the avatar turned by more than 150 degrees within the
// last three frames during a swing, it hits backwards, at the target that answers the event.
void AvatarRoamStandard__Swing(AvatarRoamStandard* self)
{
    int animation = Animation(self->avatar, TS_THREAD_ANIM);
    int state = GetThwarkState(self->avatar);
    ts_GetCurrentScript((char*)self->avatar->ts, TS_THREAD_ANIM2);
    if (state > THWARK_CHARGE_SWING_B) return;
    if (self->avatar->healthState > 2) return;
    if (!HasControl(self->avatar)) return;
    TakeThwark(self);
    if (self->mode->onGround) {
        AvatarRoamStandard__PushComboButton(self, COMBO_SWING);
        if (HOLDS_PUFFER(self->avatar)) {
            CAvatar__StartAnimation(self->avatar, ANIM_THROW_HELD, 0, 1, TS_THREAD_ANIM2, 1);
            return;
        }
        if (self->avatar->charge > CHARGE_FULL) {
            self->avatar->charge = 0.0f;
            if (self->avatar->powerLevel > 1 && AvatarInventory__WantsPower(self->avatar->inventory) &&
                HasJuju(self->avatar, self->avatar->tuning.jujuChargeThwarkSwingCost)) {
                self->avatar->ts->scriptFlags |= kScriptJujuAttack;
                SpendJuju(self->avatar, self->avatar->tuning.jujuChargeThwarkSwingCost);
                AvatarRoamStandard__SetThwarkState(self, THWARK_CHARGE_SWING_B);
                if (animation == ANIM_SWING_CHARGED_A)
                    CAvatar__StartAnimation(self->avatar, ANIM_CHARGED_SWING_JUJU_A, 0, 1, TS_THREAD_ANIM, 1);
                else
                    CAvatar__StartAnimation(self->avatar, ANIM_CHARGED_SWING_JUJU_B, 0, 1, TS_THREAD_ANIM, 1);
            } else {
                AvatarRoamStandard__SetThwarkState(self, THWARK_CHARGE_SWING_B);
                self->avatar->ts->scriptFlags &= ~kScriptJujuAttack;
                if (state == THWARK_CHARGE_SWING_B) CAvatar__StartAnimation(self->avatar, ANIM_CHARGED_SWING_B, 0, 1, TS_THREAD_ANIM, 1);
                else CAvatar__StartAnimation(self->avatar, ANIM_CHARGED_SWING_A, 0, 1, TS_THREAD_ANIM, 1);
            }
            return;
        }
        SetScriptVar(self->avatar, "rattleSwingRequest", 1, TS_THREAD_ANIM);
        float yaw = self->mode->goalYaw;
        float turn;
        for (int i = 0; i < 3; i++) {
            turn = Abs(WrapPi(yaw - self->history[i]) * lbl_80406F8C);
            if (turn > 100.0f) break;
        }
        if (turn > 150.0f && (animation & 0xFF00) == ANIM_SWING) {
            if (self->avatar->powerLevel > 1 && AvatarInventory__WantsPower(self->avatar->inventory) &&
                HasJuju(self->avatar, self->avatar->tuning.jujuThwarkSwingCost)) {
                SpendJuju(self->avatar, self->avatar->tuning.jujuThwarkSwingCost);
                self->avatar->ts->scriptFlags |= kScriptJujuAttack;
            } else {
                self->avatar->ts->scriptFlags &= ~kScriptJujuAttack;
            }
            float back = yaw + lbl_80406F68;
            FindTargetEvent find;
            find.pos = self->avatar->CActor::pos;
            find.range = 3.0f;
            find.unk_14 = -70.0f;
            find.unk_18 = back;
            find.kind = 0;
            find.found = 0;
            find.unk_C = 0.0f;
            find.unk_24 = 0.0f;
            find.unk_28 = 0.0f;
            SendEvent(&gEvents, EVENT_TO_ACTORS | EVENT_FIND_TARGET, &find, self, 0);
            ZeroVec(self->avatar->angVel);
            if (find.found) {
                Vec3f direction;
                direction = find.found->pos - find.pos;
                direction.Normalize();          // not used
                F32 heading;
                Camera__TryComputeHeadingBetweenXZPoints(&find.pos, find.found->pos.x, find.found->pos.z, &heading);
                heading *= lbl_80406F88;
                self->avatar->yaw = heading + lbl_80406F68;
            } else {
                self->avatar->yaw = back;
            }
            TurnTo(self->mode, 1, 0.0f, 1.0f, self->avatar->yaw);
            self->avatar->ts->scriptFlags |= 0x1000;
            CAvatar__StartAnimation(self->avatar, ANIM_SWING_BACK, 0, 1, TS_THREAD_ANIM, 1);
        } else if ((animation & 0xFF00) != ANIM_SWING) {
            if (animation == ANIM_CHARGE_SWING_B) SetScriptVar(self->avatar, "thwarkSwingState", 1, TS_THREAD_ANIM);
            else SetScriptVar(self->avatar, "thwarkSwingState", 0, TS_THREAD_ANIM);
            if (self->avatar->powerLevel > 1 && AvatarInventory__WantsPower(self->avatar->inventory) &&
                HasJuju(self->avatar, self->avatar->tuning.jujuThwarkSwingCost)) {
                SpendJuju(self->avatar, self->avatar->tuning.jujuThwarkSwingCost);
                self->avatar->ts->scriptFlags |= kScriptJujuAttack;
                CAvatar__StartAnimation(self->avatar, ANIM_SWING, 0, 1, TS_THREAD_ANIM, 1);
            } else {
                self->avatar->ts->scriptFlags &= ~kScriptJujuAttack;
                CAvatar__StartAnimation(self->avatar, ANIM_SWING, 0, 1, TS_THREAD_ANIM, 1);
            }
        } else {
            // The script goes on with the next swing of the combination.
            if (AvatarInventory__WantsPower(self->avatar->inventory) && HasJuju(self->avatar, self->avatar->tuning.jujuThwarkSwingCost)) {
                self->avatar->ts->scriptFlags |= kScriptJujuAttack;
                SpendJuju(self->avatar, self->avatar->tuning.jujuThwarkSwingCost);
            } else {
                self->avatar->ts->scriptFlags &= ~kScriptJujuAttack;
            }
        }
    }
    AvatarRoamStandard__SetThwarkState(self, THWARK_IDLE);
    self->avatar->charge = 0.0f;
}

// Y was pressed: after a swing it is the ground pound.
void AvatarRoamStandard__PressThrow(AvatarRoamStandard* self)
{
    int animation = Animation(self->avatar, TS_THREAD_ANIM);
    if (CAvatar__HasFlags((char*)self->avatar, 1)) return;
    if (self->avatar->healthState > 2) return;
    if (!HasControl(self->avatar)) return;
    if (HOLDS_PUFFER(self->avatar)) return;
    AvatarRoamStandard__PushComboButton(self, COMBO_THROW);
    if (!AvatarRoamStandard__MatchCombo(self, lbl_80405124, 2)) return;
    if (self->avatar->powerLevel > 3 && AvatarInventory__WantsPower(self->avatar->inventory) &&
        HasJuju(self->avatar, self->avatar->tuning.jujuGroundPoundCost)) {
        self->avatar->ts->scriptFlags |= kScriptJujuAttack;
        SpendJuju(self->avatar, self->avatar->tuning.jujuGroundPoundCost);
    } else {
        self->avatar->ts->scriptFlags &= ~kScriptJujuAttack;
    }
    TakeThwark(self);
    SetScriptVar(self->avatar, "rattleSwingRequest", 2, TS_THREAD_ANIM);
    if (animation == ANIM_SWING_2) SetScriptVar(self->avatar, "thwarkSwingState", 5, TS_THREAD_ANIM);
    else if (animation == ANIM_SWING_1) SetScriptVar(self->avatar, "thwarkSwingState", 6, TS_THREAD_ANIM);
    else SetScriptVar(self->avatar, "thwarkSwingState", 5, TS_THREAD_ANIM);
    if (animation == ANIM_SWING_1 || animation == ANIM_SWING_2) CAvatar__StartAnimation(self->avatar, ANIM_SWING, 1, 1, TS_THREAD_ANIM, 1);
    AvatarRoamStandard__PushComboButton(self, COMBO_NONE);
}

// X was pressed: after a swing it is the lightning.
void AvatarRoamStandard__PressAction(AvatarRoamStandard* self)
{
    int animation = Animation(self->avatar, TS_THREAD_ANIM);
    if (self->avatar->healthState > 2) return;
    if (!HasControl(self->avatar)) return;
    AvatarRoamStandard__PushComboButton(self, COMBO_ACTION);
    if (!AvatarRoamStandard__MatchCombo(self, lbl_8040512C, 2)) return;
    if (self->avatar->powerLevel > 6 && AvatarInventory__WantsPower(self->avatar->inventory) &&
        HasJuju(self->avatar, self->avatar->tuning.jujuLightningCost)) {
        self->avatar->ts->scriptFlags |= kScriptJujuAttack;
        SpendJuju(self->avatar, self->avatar->tuning.jujuLightningCost);
    } else {
        self->avatar->ts->scriptFlags &= ~kScriptJujuAttack;
    }
    TakeThwark(self);
    SetScriptVar(self->avatar, "rattleSwingRequest", 2, TS_THREAD_ANIM);
    if (animation == ANIM_SWING_1) SetScriptVar(self->avatar, "thwarkSwingState", 8, TS_THREAD_ANIM);
    else if (animation == ANIM_SWING_2) SetScriptVar(self->avatar, "thwarkSwingState", 10, TS_THREAD_ANIM);
    else SetScriptVar(self->avatar, "thwarkSwingState", 8, TS_THREAD_ANIM);
    if (animation == ANIM_SWING_1 || animation == ANIM_SWING_2) CAvatar__StartAnimation(self->avatar, ANIM_SWING, 1, 1, TS_THREAD_ANIM, 1);
    AvatarRoamStandard__PushComboButton(self, COMBO_NONE);
}

// B in the air: the jump roll, after a double jump the Kung Lao.
void AvatarRoamStandard__AirAttack(AvatarRoamStandard* self)
{
    int animation = Animation(self->avatar, TS_THREAD_ANIM);
    ts_GetCurrentScript((char*)self->avatar->ts, TS_THREAD_ANIM2);
    if (self->avatar->healthState > 2) return;
    if (!HasControl(self->avatar)) return;
    if (GetThwarkState(self->avatar)) return;
    if (animation == ANIM_CHARGED_SWING_B || animation == ANIM_CHARGED_SWING_A || animation == ANIM_CHARGED_SWING_JUJU_A ||
        animation == ANIM_CHARGED_SWING_JUJU_B || animation == ANIM_CHARGED_THROW || animation == ANIM_THROW ||
        animation == ANIM_RESPAWNED) return;
    if (HOLDS_PUFFER(self->avatar)) {
        CAvatar__StartAnimation(self->avatar, ANIM_THROW_HELD, 0, 1, TS_THREAD_ANIM2, 1);
        return;
    }
    TakeThwark(self);
    self->avatar->charge = 0.0f;
    if (!self->unk_320) {
        if (self->avatar->powerLevel > 1 && AvatarInventory__WantsPower(self->avatar->inventory) &&
            HasJuju(self->avatar, self->avatar->tuning.jujuJumpRollCost)) {
            self->avatar->ts->scriptFlags |= kScriptJujuAttack;
            SpendJuju(self->avatar, self->avatar->tuning.jujuJumpRollCost);
            CAvatar__StartAnimation(self->avatar, ANIM_JUMP_ROLL_JUJU, 0, 1, TS_THREAD_ANIM, 1);
        } else {
            self->avatar->ts->scriptFlags &= ~kScriptJujuAttack;
            CAvatar__StartAnimation(self->avatar, ANIM_JUMP_ROLL, 0, 1, TS_THREAD_ANIM, 1);
        }
    } else {
        if (self->avatar->powerLevel > 2 && AvatarInventory__WantsPower(self->avatar->inventory) &&
            HasJuju(self->avatar, self->avatar->tuning.jujuKungLaoCost)) {
            self->avatar->ts->scriptFlags |= kScriptJujuAttack;
            SpendJuju(self->avatar, self->avatar->tuning.jujuKungLaoCost);
            CAvatar__StartAnimation(self->avatar, ANIM_KUNG_LAO_JUJU, 0, 1, TS_THREAD_ANIM, 1);
        } else {
            self->avatar->ts->scriptFlags &= ~kScriptJujuAttack;
            CAvatar__StartAnimation(self->avatar, ANIM_KUNG_LAO, 0, 1, TS_THREAD_ANIM, 1);
        }
    }
}

// B was released in the air.
void AvatarRoamStandard__ReleaseAirAttack(AvatarRoamStandard* self) {}

// B is held: swings after 0.25 seconds, and goes on to charge the next swing.
void AvatarRoamStandard__HoldSwing(AvatarRoamStandard* self)
{
    int animation = Animation(self->avatar, TS_THREAD_ANIM);
    ts_GetCurrentScript((char*)self->avatar->ts, TS_THREAD_ANIM2);
    int state = GetThwarkState(self->avatar);
    self->avatar->charge += gTime.dt;
    if (state != THWARK_IDLE) return;
    if (!HasControl(self->avatar)) return;
    if (self->avatar->healthState > 2 || self->avatar->powerLevel <= 0) {
        self->avatar->charge = 0.0f;
        return;
    }
    if (HOLDS_PUFFER(self->avatar)) return;
    if (animation == ANIM_CHARGED_SWING_B || animation == ANIM_CHARGED_SWING_A || animation == ANIM_SWING_BACK ||
        animation == 0x3F00 || animation == 0x3F01 || animation == 0x3E04 || animation == 0x3E05 || animation == 0x3E06 ||
        animation == ANIM_CHARGED_THROW || animation == ANIM_THROW) {
        self->avatar->charge = 0.0f;
        return;
    }
    if (!self->mode->onGround) return;
    if (self->avatar->charge > CHARGE_FULL) {
        // The state is always 0 here, see above.
        if (state == THWARK_CHARGE_SWING_A || state == THWARK_CHARGE_SWING_B || animation == ANIM_CHARGE_SWING_A ||
            animation == ANIM_CHARGE_SWING_B) {
            if (animation == ANIM_CHARGE_SWING_B) ts_SetCurrentScript(self->avatar->ts, TS_THREAD_ANIM, ANIM_SWING_CHARGED_B);
            else if (animation == ANIM_CHARGE_SWING_A) ts_SetCurrentScript(self->avatar->ts, TS_THREAD_ANIM, ANIM_SWING_CHARGED_A);
        } else if (state == THWARK_IDLE) {
            self->avatar->charge = 0.0f;
        }
    } else if (state == THWARK_IDLE && self->avatar->charge > CHARGE_START) {
        if (!(animation == ANIM_CHARGE_SWING_A || animation == ANIM_CHARGE_SWING_B || animation == ANIM_SWING_1 ||
              animation == ANIM_SWING_2 || animation == 0x3E0A) && animation != 0x3E0B) {
            TakeThwark(self);
            if (AvatarInventory__WantsPower(self->avatar->inventory) && HasJuju(self->avatar, self->avatar->tuning.jujuThwarkSwingCost))
                self->avatar->ts->scriptFlags |= kScriptJujuAttack;
            else
                self->avatar->ts->scriptFlags &= ~kScriptJujuAttack;
            CAvatar__StartAnimation(self->avatar, ANIM_SWING, 0, 1, TS_THREAD_ANIM, 1);
        } else if (animation == 0x3E0B) {
            if (!(animation == ANIM_CHARGE_SWING_B || animation == ANIM_CHARGED_SWING_A || animation == ANIM_SWING_CHARGED_A ||
                  animation == ANIM_SWING_CHARGED_B)) AvatarRoamStandard__SetThwarkState(self, THWARK_CHARGE_SWING_A);
        }
        if (animation == 0x3E0A) AvatarRoamStandard__SetThwarkState(self, THWARK_CHARGE_SWING_B);
    }
}

// Changes the state of the thwark: starts to charge a swing or a throw, or releases it. THWARK_IDLE also ends the effect
// of the charge.
void AvatarRoamStandard__SetThwarkState(AvatarRoamStandard* self, int state)
{
    if (state == THWARK_IDLE) {
        Avatar__SetThwarkState(self->avatar, THWARK_IDLE);
        int emitter = GetScriptVar(self->avatar, "thwarkChargeEmitterHandle", TS_THREAD_ANIM);
        if (emitter != 0) {
            Attacher__FreeById((void*)emitter);
            SetScriptVar(self->avatar, "thwarkChargeEmitterHandle", 0, TS_THREAD_ANIM);
        }
        self->avatar->charge = 0.0f;
        return;
    }
    if (self->avatar->healthState > 2) return;
    if (!HasControl(self->avatar)) return;
    switch (GetThwarkState(self->avatar)) {
    case THWARK_IDLE:
        TakeThwark(self);
        if (state == THWARK_CHARGE_THROW) {
            Avatar__SetThwarkState(self->avatar, THWARK_CHARGE_THROW);
            CAvatar__StartAnimation(self->avatar, 0x602, 0, 1, TS_THREAD_ANIM2, 1);
            CAvatar__StartAnimation(self->avatar, ANIM_CHARGE_THROW, 0, 1, TS_THREAD_ANIM, 1);
        } else if (state == THWARK_CHARGE_SWING_B) {
            Avatar__SetThwarkState(self->avatar, THWARK_CHARGE_SWING_B);
            CAvatar__StartAnimation(self->avatar, 0x600, 0, 1, TS_THREAD_ANIM2, 1);
            CAvatar__StartAnimation(self->avatar, ANIM_CHARGE_SWING_B, 0, 1, TS_THREAD_ANIM, 1);
        } else {
            Avatar__SetThwarkState(self->avatar, THWARK_CHARGE_SWING_A);
            CAvatar__StartAnimation(self->avatar, 0x601, 0, 1, TS_THREAD_ANIM2, 1);
            CAvatar__StartAnimation(self->avatar, ANIM_CHARGE_SWING_A, 0, 1, TS_THREAD_ANIM, 1);
        }
        break;
    case THWARK_CHARGE_SWING_A:
        Avatar__SetThwarkState(self->avatar, THWARK_RELEASE_SWING_A);
        break;
    case THWARK_CHARGE_SWING_B:
        Avatar__SetThwarkState(self->avatar, THWARK_RELEASE_SWING_B);
        break;
    case THWARK_CHARGE_THROW:
        TakeThwark(self);
        if (state == THWARK_RELEASE_THROW) {
            CAvatar__StartAnimation(self->avatar, ANIM_CHARGED_THROW, 0, 1, TS_THREAD_ANIM, 1);
            Avatar__SetThwarkState(self->avatar, THWARK_RELEASE_THROW);
        } else {
            CAvatar__StartAnimation(self->avatar, ANIM_CHARGED_THROW_JUJU, 0, 1, TS_THREAD_ANIM, 1);
            Avatar__SetThwarkState(self->avatar, THWARK_RELEASE_THROW_JUJU);
        }
        break;
    }
}

// Y was released: throws the thwark, charged after a long press. Short throws are 0.5 seconds apart.
void AvatarRoamStandard__ReleaseThrow(AvatarRoamStandard* self)
{
    int animation = Animation(self->avatar, TS_THREAD_ANIM);
    int animation2 = Animation(self->avatar, TS_THREAD_ANIM2);
    int state = GetThwarkState(self->avatar);
    if (CAvatar__HasFlags((char*)self->avatar, 1)) {
        CAvatar__ClearFlags(self->avatar, 1);
        return;
    }
    if ((animation & 0xFF00) == ANIM_CHARGED_THROW) return;
    if (animation == ANIM_THROW) return;
    if (animation == ANIM_SWING_1 || animation == ANIM_SWING_2) return;
    if (animation == 0x3E04) return;
    if (animation == ANIM_SWING_BACK) return;
    if (animation == ANIM_JUMP_ROLL) return;
    if (HOLDS_PUFFER(self->avatar)) return;
    if (!HasControl(self->avatar) || (animation2 == 0x100 && state != THWARK_IDLE)) {
        AvatarRoamStandard__SetThwarkState(self, THWARK_IDLE);
        return;
    }
    SetScriptVar(self->avatar, "grenadeType", THROW_THWARK, TS_THREAD_ANIM);
    if (self->avatar->charge > CHARGE_FULL && state != THWARK_IDLE) {
        self->avatar->charge = 0.0f;
        if (AvatarInventory__WantsPower(self->avatar->inventory) && HasJuju(self->avatar, self->avatar->tuning.jujuChargeThwarkThrowCost)) {
            SpendJuju(self->avatar, self->avatar->tuning.jujuChargeThwarkThrowCost);
            AvatarRoamStandard__SetThwarkState(self, THWARK_RELEASE_THROW_JUJU);
        } else {
            AvatarRoamStandard__SetThwarkState(self, THWARK_RELEASE_THROW);
        }
    } else if (gTime.prevTime > self->unk_328) {
        self->avatar->charge = 0.0f;
        Avatar__SetThwarkState(self->avatar, THWARK_RELEASE_THROW);
        CAvatar__StartAnimation(self->avatar, 0x602, 1, 1, TS_THREAD_ANIM2, 1);
        CAvatar__StartAnimation(self->avatar, ANIM_THROW, 1, 1, TS_THREAD_ANIM, 1);
        Avatar__SetThwarkState(self->avatar, THWARK_IDLE);
        self->unk_328 = gTime.prevTime + 0.5f;
    }
}

// Y is held, with or without L: starts to charge the throw after 0.25 seconds; when it is charged, its effect is replaced.
void AvatarRoamStandard__HoldThrow(AvatarRoamStandard* self)
{
    int animation = Animation(self->avatar, TS_THREAD_ANIM);
    int animation2 = Animation(self->avatar, TS_THREAD_ANIM2);
    int state = GetThwarkState(self->avatar);
    self->avatar->charge += gTime.dt;
    if (CAvatar__HasFlags((char*)self->avatar, 1)) return;
    if (self->avatar->healthState > 2 || self->avatar->powerLevel <= 0) {
        AvatarRoamStandard__SetThwarkState(self, THWARK_IDLE);
        return;
    }
    if (HOLDS_PUFFER(self->avatar)) return;
    if (animation == ANIM_CHARGED_SWING_B || animation == ANIM_CHARGED_SWING_A || animation == ANIM_SWING_BACK ||
        animation == 0x3F00 || animation == 0x3F01 || animation == 0x3E04 || animation == 0x3E05 || animation == 0x3E06 ||
        animation == ANIM_CHARGED_THROW || animation == ANIM_THROW || !HasControl(self->avatar) ||
        (animation2 == 0x100 && state != THWARK_IDLE)) {
        AvatarRoamStandard__SetThwarkState(self, THWARK_IDLE);
        return;
    }
    if (!self->mode->onGround) return;
    if (self->avatar->charge > CHARGE_FULL && state != THWARK_IDLE) {
        ts_SetCurrentScript(self->avatar->ts, TS_THREAD_ANIM, ANIM_THROW_CHARGED);
        int emitter = GetScriptVar(self->avatar, "thwarkChargeEmitterHandle", TS_THREAD_ANIM);
        if (emitter) {
            Attacher__FreeById((void*)emitter);
            void* bone = Skeleton__GetBoneById(self->avatar->ts->skeleton, Avatar__GetThwarkBone(self->avatar));
            emitter = Attacher__AttachEmitterToBone("thwarkChargedUp", (char*)self->avatar, bone, 0.0f, 0.9f);
            SetScriptVar(self->avatar, "thwarkChargeEmitterHandle", emitter, TS_THREAD_ANIM);
        }
    } else if (self->avatar->charge > CHARGE_START && state == THWARK_IDLE && animation != ANIM_CHARGED_THROW &&
               animation != ANIM_THROW_CHARGED) {
        AvatarRoamStandard__SetThwarkState(self, THWARK_CHARGE_THROW);
    }
}

// L + Y was released, the same as AvatarRoamStandard__ReleaseThrow except that the short throw also uses juju, from power level 2 on.
void AvatarRoamStandard__ReleaseJujuThrow(AvatarRoamStandard* self)
{
    int animation = Animation(self->avatar, TS_THREAD_ANIM);
    int state = GetThwarkState(self->avatar);
    if (animation == ANIM_CHARGED_THROW || animation == 0x3E04 || animation == ANIM_JUMP_ROLL_JUJU) return;
    if (!HasControl(self->avatar)) return;
    if (CAvatar__HasFlags((char*)self->avatar, 1)) {
        CAvatar__ClearFlags(self->avatar, 1);
        return;
    }
    if (self->avatar->powerLevel <= 1) SetScriptVar(self->avatar, "grenadeType", THROW_THWARK, TS_THREAD_ANIM);
    else SetScriptVar(self->avatar, "grenadeType", THROW_THWARK_JUJU, TS_THREAD_ANIM);
    if (self->avatar->charge > CHARGE_FULL && state != THWARK_IDLE) {
        self->avatar->charge = 0.0f;
        if (AvatarInventory__WantsPower(self->avatar->inventory) && HasJuju(self->avatar, self->avatar->tuning.jujuChargeThwarkThrowCost)) {
            SpendJuju(self->avatar, self->avatar->tuning.jujuChargeThwarkThrowCost);
            AvatarRoamStandard__SetThwarkState(self, THWARK_RELEASE_THROW_JUJU);
        } else {
            AvatarRoamStandard__SetThwarkState(self, THWARK_RELEASE_THROW);
        }
        return;
    }
    if (AvatarInventory__WantsPower(self->avatar->inventory) && HasJuju(self->avatar, self->avatar->tuning.jujuChargeThwarkThrowCost))
        SpendJuju(self->avatar, self->avatar->tuning.jujuChargeThwarkThrowCost);
    else
        SetScriptVar(self->avatar, "grenadeType", THROW_THWARK, TS_THREAD_ANIM);
    if (gTime.prevTime > self->unk_328) {
        self->avatar->charge = 0.0f;
        Avatar__SetThwarkState(self->avatar, THWARK_RELEASE_THROW);
        CAvatar__StartAnimation(self->avatar, 0x602, 1, 1, TS_THREAD_ANIM2, 1);
        CAvatar__StartAnimation(self->avatar, ANIM_THROW, 1, 1, TS_THREAD_ANIM, 1);
        Avatar__SetThwarkState(self->avatar, THWARK_IDLE);
        self->unk_328 = gTime.prevTime + 0.5f;
    }
}

// Uses the blowgun, on the ground only when the avatar stands or stops. AvatarRoamStandard__BindInputs never installs this handler.
void AvatarRoamStandard__UseBlowgun(AvatarRoamStandard* self)
{
    int animation = Animation(self->avatar, TS_THREAD_ANIM);
    if (OnGround(self->mode) && Abs(LenSq(self->avatar->GetVel())) < 0.001f) {
        CAvatar__StartAnimation(self->avatar, ANIM_BLOWGUN, 0, 1, TS_THREAD_ANIM, 1);
    } else if (OnGround(self->mode)) {
        switch (animation) {
        case 0x101:
            CAvatar__StartAnimation(self->avatar, ANIM_BLOWGUN, 0, 1, TS_THREAD_ANIM, 1);
            break;
        case 0x700:
            self->avatar->vel = lbl_803D613C;
            CAvatar__StartAnimation(self->avatar, ANIM_BLOWGUN, 0, 1, TS_THREAD_ANIM, 1);
            break;
        }
    } else {
        switch (animation) {
        case 0x101:
        case 0x102:
        case 0x103:
        case 0x104:
        case 0x105:
        case 0x300:
        case 0x700:
            CAvatar__StartAnimation(self->avatar, ANIM_BLOWGUN_AIR, 0, 1, TS_THREAD_ANIM, 1);
            break;
        }
    }
    SetScriptVar(self->avatar, "blowgunSwingRequest", 1, TS_THREAD_ANIM);
}

// Throws the magic sphere, the only attack in levels without the thwark. Both branches are the same; the result is not used.
int AvatarRoamStandard__ThrowMagicSphere(AvatarRoamStandard* self)
{
    ts_GetCurrentScript((char*)self->avatar->ts, TS_THREAD_ANIM);
    SetScriptVar(self->avatar, "grenadeType", THROW_MAGIC_SPHERE, TS_THREAD_ANIM);
    if (self->mode->onGround) CAvatar__StartAnimation(self->avatar, ANIM_THROW, 0, 1, TS_THREAD_ANIM, 1);
    else return CAvatar__StartAnimation(self->avatar, ANIM_THROW, 0, 1, TS_THREAD_ANIM, 1);
}

// R: changes between the thwark and the bolas, and shows the picture of the new
// weapon in the HUD: 1 the dreamshaker, 2 the thwark, 3 the bolas.
void AvatarRoamStandard__ToggleBolas(AvatarRoamStandard* self)
{
    CAvatar* avatar = self->avatar;
    S32 weapon = avatar->unk_6374;
    if (weapon == WEAPON_MELEE) {
        if (GetThwarkState(avatar) != THWARK_IDLE) return;
        if (self->avatar->inventory->slots[ITEM_BOLAS].amount <= 0.0f) return;
        self->avatar->unk_6374 = WEAPON_BOLAS;
        ItemDisplay__ShowPicture(self->avatar, self->avatar->playerIndex, 3, 0, 0, 0);
    } else if (weapon == WEAPON_BOLAS) {
        SetScriptVar(avatar, "bolaState", 0, TS_THREAD_ANIM2);
        SetScriptVar(self->avatar, "bolaMode", 0, TS_THREAD_ANIM2);
        CAvatar__HideTether((char*)self->avatar);
        self->avatar->unk_6374 = WEAPON_MELEE;
        AvatarInventory__AddItem(self->avatar->inventory, ITEM_THWARK, 0, 1.0f);
        AvatarInventory__TakeInHand(self->avatar->inventory, ITEM_THWARK, 0);
        avatar = self->avatar;
        if (avatar->thwarkBone != 0xFF) CActor__ShowBone((char*)avatar, avatar->thwarkBone, 0);
        S32 level = gWorld->setup->level;
        if (level == LEVEL_HOLOJON || level == LEVEL_ST2MJINT || level == LEVEL_ANMLTMPL || level == LEVEL_ST2RWA ||
            level == LEVEL_ST2RAA || level == LEVEL_ST2RWB || level == LEVEL_ST2RAB || level == LEVEL_ST2RWC ||
            level == LEVEL_ANMLPZZL || level == LEVEL_ST2RR3 || level == LEVEL_DRMFORT ||
            (level == LEVEL_FINAL && !lbl_80404E08))
            ItemDisplay__ShowPicture(self->avatar, self->avatar->playerIndex, 1, 0, 0, 1);
        else
            ItemDisplay__ShowPicture(self->avatar, self->avatar->playerIndex, 2, 0, 0, 1);
    }
}

// X, when CAvatar::unk_5BA8 is set: sends it the event Go, once.
void AvatarRoamStandard__SendGo(AvatarRoamStandard* self)
{
    CSimple* target = (CSimple*)(CActor*)self->avatar->unk_5BA8;
    if (target) {
        EventHandler& handler = *target;
        SendEvent(&gEvents, EVENT_TO_ACTORS | EVENT_GO, 0, 0, &handler);
        self->avatar->unk_5BA8 = 0;
    }
}

// Starts the task that looks after the bolas, if it does not run yet.
void AvatarRoamStandard__StartBolaTask(AvatarRoamStandard* self)
{
    if (self->unk_314) return;
    ts_Actor* ts = self->avatar->ts;
    Task* task = StartTask(AvatarRoamStandard__BolaTask, 0, 0x1B000002, 1, 0x2000, 0x80, 0);
    if (task) {
        self->unk_314 = 1;
        ((BolaTaskArgs*)(void*)task->buf)->ts = ts;
        ((BolaTaskArgs*)(void*)task->buf)->avatar = self->avatar;
        ((BolaTaskArgs*)(void*)task->buf)->running = &self->unk_314;
    }
}

static inline bool HasThread(ts_Actor* ts, int thread)
{
    bool has = true;
    if (ts->threads[thread] == 0) has = false;
    return has;
}
static inline void PutAwayBolas(CAvatar* avatar)
{
    if (HasThread(avatar->ts, TS_THREAD_ANIM2)) {
        SetScriptVar(avatar, "bolaState", 0, TS_THREAD_ANIM2);
        SetScriptVar(avatar, "bolaMode", 0, TS_THREAD_ANIM2);
    }
}

// Task: puts the bolas away when an avatar without health leaves the standard state on foot or changes to the thwark. With
// health left it ends at once. In the end the sound of the bolas is stopped.
void AvatarRoamStandard__BolaTask()
{
    BolaTaskArgs* args = (BolaTaskArgs*)(void*)lbl_80405F20->buf;
    CAvatar* avatar = args->avatar;
    S32* running = args->running;
    int bolas = GetScriptVar(avatar, "bolaState", TS_THREAD_ANIM2);
    while (bolas && avatar->health == 0.0f) {
        bolas = GetScriptVar(avatar, "bolaState", TS_THREAD_ANIM2);
        switch (avatar->mode) {
        case AVATAR_MODE_ROAM:
            if (AvatarModeRoam__GetStateId(avatar->modes[AVATAR_MODE_ROAM])) {
                PutAwayBolas(avatar);           // and once more below
            } else {
                if (avatar->unk_6374 != WEAPON_BOLAS) {
                    PutAwayBolas(avatar);
                    bolas = 0;
                }
                break;
            }
        default:
            PutAwayBolas(avatar);
            bolas = 0;
            continue;
        }
        Task__SleepSteps(1);
    }
    *running = 0;
    AvatarStopLoopSfx(avatar, 0);
    Task__Exit();
}
}
