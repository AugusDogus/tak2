// AvatarRoamStandard, on foot: its frame, the button combinations, the attacks of the spirit animals, and saving.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/engine.h"
#include "game/level.h"
#include "game/menu.h"
#include "game/script.h"
#include "game/world.h"
#include "math/geom.h"

enum { ITEM_CLAWS = 28 };               // more items of the avatar (AvatarItem)

// What is saved of the state.
struct RoamStandardSave {
    F32 jumpTime;                       // written, but not read
    F32 leftGroundTime;
    F32 jumpStartTime;
    S32 hopFrames;
    Vec3f goal;                         // 0x10
    S32 unk_30C;                        // 0x1C
    S32 unk_310;
    U32 jumping : 1;                    // 0x24
    U32 canDoubleJump : 1;
    U32 unused : 30;
    S32 unk_28[2];
};
SIZE_CHECK(RoamStandardSave, 48);

extern "C" {
void SetScriptVar(CAvatar* avatar, const char* name, int value, int thread) asm("CActor__SetAnimScriptVarInt");
void StartDragonBreath(CAvatar* avatar, Vec3f* pos, Vec3f* velocity) asm("CAvatar__StartDragonAttack");
Vec3f BoneWorldPosition(CActor* actor, int bone) asm("CActor__GetBoneStartPos");
}

static inline int Animation(CAvatar* avatar) { return (S16)ts_GetCurrentScript(avatar->ts, TS_THREAD_ANIM); }
static inline bool HasJuju(CAvatar* avatar, float cost)
{
    return AvatarInventory__GetAmount(avatar->inventory, AVATAR_ITEM_JUJU) >= cost;
}
static inline void SpendJuju(CAvatar* avatar, float cost) { AvatarInventory__PayJuju(avatar->inventory, 0, cost); }
static inline void SetControl(CAvatar* avatar, int on) { S32 v = on; avatar->control->Set(&v); }
static inline void SetForm(AvatarRoamTuning& tuning, AvatarRoamForm& form)
{
    AvatarRoamTuning__SetForm(&tuning, &form);
}
static inline void SetAir(AvatarRoamTuning& tuning, AvatarAirTuning& air) { AvatarRoamTuning__SetAir(&tuning, &air); }
static inline int OnFlatGround(const AvatarModeRoam* mode) { return mode->onGround && !mode->steep; }

static inline bool IsPast(float now, float time) { return time < now; }

// Bit 0 of the script flags of the flea.
static inline int IsFleaReady(const AvatarRoamFlea& state)
{
    if (!state.hasFlea) return 0;
    return state.flea->ts->scriptFlags & 1;
}

void AvatarRoamStandard::Begin()
{
    SetAir(mode->tuning, mode->tuning.StandardAir);
    unk_30C = 0;
    unk_310 = 0;
    bolaTaskRunning = 0;
    fn_8012BF00(this);
    AvatarRoamStandard__BindInputs(this);
    SetScriptVar(avatar, "translationAllowed", 1, TS_THREAD_ANIM);
    SetScriptVar(avatar, "rotationAllowed", 1, TS_THREAD_ANIM);
    CAvatar__SetInputMap(avatar, &inputs);
    CAvatar__StartAnimation(avatar, AVATAR_ANIM_STAND, 0, 1, TS_THREAD_ANIM, 1);
    jumpStartTime = 0.0f;
    leftGroundTime = mode->onGround ? (float)gTime.prevTime : 0.0f;
    hopFrames = -1;
    jumping = 0;
    canDoubleJump = 0;
    airJumpUsed = 0;
    mode->doubleJumping = 0;
    strongJump = 0;
    SetControl(avatar, 1);
    for (int i = 0; i < 3; i++) yawHistory[i] = avatar->yaw;
}

void AvatarRoamStandard::End() { CAvatar__ClearFlags(avatar, 1); }

// Remembers the heading, chooses the settings of the movement (others with enough juju), and jumps again if
// the jump button was pressed in the air at most JumpHopWindow seconds before the landing. That jump comes three frames later.
void AvatarRoamStandard::Think()
{
    AvatarModeRoam__UpdateScriptLimits(mode);
    fn_8012BEFC(this);
    yawHistory[2] = yawHistory[1];
    yawHistory[1] = yawHistory[0];
    yawHistory[0] = avatar->yaw;
    if (AvatarInventory__WantsPower(avatar->inventory) && HasJuju(avatar, avatar->tuning.jujuMoveCostPerSecond)) {
        SetForm(mode->tuning, mode->tuning.Juju);
        SetAir(mode->tuning, mode->tuning.JujuAir);
    } else {
        SetForm(mode->tuning, mode->tuning.Upright);
        SetAir(mode->tuning, mode->tuning.StandardAir);
    }
    if (OnFlatGround(mode)) {
        canDoubleJump = 0;
        if (mode->landed) {
            if (jumpStartTime + mode->tuning.JumpHopWindow >= gTime.prevTime) hopFrames = 2;
        } else if (hopFrames >= 0) {
            hopFrames--;
            if (hopFrames < 0) AvatarRoamStandard__Jump(this, 0);
        }
    }
    if (gWorld->setup->level == LEVEL_D_FLEA) {
        if (IsFleaReady(mode->flea) && lbl_8040641C[0] != -1.0f) AvatarModeRoam__StartFlea(mode);
    }
}

// Follows the jump, at most 3 seconds, and installs the input handlers for the next frame.
void AvatarRoamStandard::AfterSteps()
{
    if (avatar->healthState > 2) {
        AvatarModeRoam__AfterSteps(mode);
        return;
    }
    if (mode->jumpStarted) {
        jumping = 0;
        if (!mode->onGround) canDoubleJump = 1;
    } else if (jumping) {
        jumpTime += gTime.dt;
        if (jumpTime > 3.0f) jumping = 0;
    }
    AvatarModeRoam__AfterSteps(mode);
    AvatarRoamStandard__BindInputs(this);
    if (mode->onGround) leftGroundTime = gTime.time;
}

// Adds a button to the combination history. It counts for 0.75 seconds.
static inline void PushButton(int button, float duration)
{
    float endTime = gTime.prevTime + duration;
    lbl_803A2BC4[4] = lbl_803A2BC4[3];
    lbl_803A2BC4[3] = lbl_803A2BC4[2];
    lbl_803A2BC4[2] = lbl_803A2BC4[1];
    lbl_803A2BC4[1] = lbl_803A2BC4[0];
    lbl_803A2BC4[0].button = button;
    lbl_803A2BC4[0].endTime = endTime;
}

extern "C" {
// Adds a button to the combination history, COMBO_NONE clears it.
void AvatarRoamStandard__PushComboButton(AvatarRoamStandard* self, int button)
{
    if (!button) {
        for (int i = 0; i < COMBO_LENGTH; i++) {
            lbl_803A2BC4[i].button = COMBO_NONE;
            lbl_803A2BC4[i].endTime = 0.0f;
        }
        return;
    }
    PushButton(button, 0.75f);
}

// Were these the last buttons, newest first?
int AvatarRoamStandard__MatchCombo(AvatarRoamStandard* self, S32* buttons, int count)
{
    float now = gTime.prevTime;
    for (int i = 0; i < count; i++) {
        AvatarComboEntry* entry = &lbl_803A2BC4[i];
        if (!((now < entry->endTime || entry->endTime == 0.0f) && (buttons[i] == entry->button || buttons[i] == COMBO_ANY)))
            return 0;
    }
    return 1;
}

// L + X pressed: attacks with the spirit animal, after a swing it is the lightning.
void AvatarRoamStandard__PressSpiritAttack(AvatarRoamStandard* self)
{
    AvatarRoamStandard__PushComboButton(self, COMBO_ACTION);
    if (AvatarRoamStandard__MatchCombo(self, lbl_8040512C, 2)) {
        // AvatarRoamStandard__PressAction adds COMBO_ACTION itself.
        AvatarRoamStandard__PushComboButton(self, COMBO_NONE);
        AvatarRoamStandard__PushComboButton(self, COMBO_SWING);
        AvatarRoamStandard__PressAction(self);
        return;
    }
    switch (gGame->guise) {
    case SPIRIT_NONE: break;
    case SPIRIT_JAGUAR: AvatarRoamStandard__PressJaguar(self); break;
    case SPIRIT_DRAGON: AvatarRoamStandard__PressDragon(self); break;
    case SPIRIT_PIRANHA: AvatarRoamStandard__PressPiranha(self); break;
    case SPIRIT_EAGLE: AvatarRoamStandard__PressEagle(self); break;
    default: break;
    }
}

// L + X held.
void AvatarRoamStandard__HoldSpiritAttack(AvatarRoamStandard* self)
{
    S16 animation = ts_GetCurrentScript(self->avatar->ts, TS_THREAD_ANIM);
    if (animation == AVATAR_ANIM_LIGHTNING || animation == AVATAR_ANIM_LIGHTNING_2) return;
    switch (gGame->guise) {
    case SPIRIT_NONE: break;
    case SPIRIT_JAGUAR: AvatarRoamStandard__HoldJaguar(self); break;
    case SPIRIT_DRAGON: AvatarRoamStandard__HoldDragon(self); break;
    case SPIRIT_PIRANHA: AvatarRoamStandard__HoldPiranha(self); break;
    case SPIRIT_EAGLE: AvatarRoamStandard__HoldEagle(self); break;
    default: break;
    }
}

// L + X released.
void AvatarRoamStandard__ReleaseSpiritAttack(AvatarRoamStandard* self)
{
    switch (gGame->guise) {
    case SPIRIT_JAGUAR: AvatarRoamStandard__ReleaseJaguar(self); break;
    case SPIRIT_DRAGON: AvatarRoamStandard__ReleaseDragon(self); break;
    case SPIRIT_PIRANHA: AvatarRoamStandard__ReleasePiranha(self); break;
    case SPIRIT_EAGLE: AvatarRoamStandard__ReleaseEagle(self); break;
    case SPIRIT_NONE:
    default: break;
    }
}

// Jaguar, pressed: attacks with the claws.
void AvatarRoamStandard__PressJaguar(AvatarRoamStandard* self)
{
    if (Animation(self->avatar) == AVATAR_ANIM_JAGUAR_ATTACK) return;
    if (!AvatarInventory__WantsPower(self->avatar->inventory)) return;
    if (!HasJuju(self->avatar, self->avatar->tuning.SpiritJaguarAttackCost)) return;
    AvatarInventory__AddItem(self->avatar->inventory, ITEM_CLAWS, 0, 1.0f);
    AvatarInventory__TakeInHand(self->avatar->inventory, ITEM_CLAWS, 0);
    CAvatar__StartAnimation(self->avatar, AVATAR_ANIM_JAGUAR_ATTACK, 1, 1, TS_THREAD_ANIM, 1);
    SpendJuju(self->avatar, self->avatar->tuning.SpiritJaguarAttackCost);
    Sfx__Play3D("jaguar_call", self->avatar, 1.0f, 0.0f, 0);
}

// Dragon, pressed: starts to breathe fire. It needs 600 juju and costs 500.
void AvatarRoamStandard__PressDragon(AvatarRoamStandard* self)
{
    if (Animation(self->avatar) == AVATAR_ANIM_DRAGON_START) return;
    self->nextShotTime = gTime.prevTime + 0.1f;
    if (!self->mode->onGround) return;
    if (!AvatarInventory__WantsPower(self->avatar->inventory)) return;
    if (!HasJuju(self->avatar, 600.0f)) return;
    CAvatar__StartAnimation(self->avatar, AVATAR_ANIM_DRAGON_START, 1, 1, TS_THREAD_ANIM, 1);
    SpendJuju(self->avatar, 500.0f);
    ZeroVec(self->shotDirection);
    SetZ(self->shotDirection, 4.5f);
    self->shotDirection = self->shotDirection * self->avatar->rot;
    Vec3f offset(0.0f, -0.4f, 0.25f);
    offset = offset * self->avatar->rot;
    int head = CActor__GetBoneMatrixAlt(self->avatar, "head");
    self->shotPos = CActor__GetBonePosOffset(self->avatar, head, &offset);
    StartDragonBreath(self->avatar, &self->shotPos, &self->shotDirection);
}

// Piranha, pressed. It needs 600 juju and takes all of them.
void AvatarRoamStandard__PressPiranha(AvatarRoamStandard* self)
{
    S16 animation = ts_GetCurrentScript(self->avatar->ts, TS_THREAD_ANIM);
    if (animation == AVATAR_ANIM_PIRANHA_START || animation == AVATAR_ANIM_PIRANHA_ATTACK) return;
    self->nextShotTime = gTime.prevTime + 2.0f;
    if (!self->mode->onGround) return;
    if (!AvatarInventory__WantsPower(self->avatar->inventory)) return;
    float cost = 600.0f;
    if (!HasJuju(self->avatar, cost)) return;
    CAvatar__StartPiranhaAttack(self->avatar);
    CAvatar__StartAnimation(self->avatar, AVATAR_ANIM_PIRANHA_START, 1, 1, TS_THREAD_ANIM, 1);
    SpendJuju(self->avatar, cost);
}

// Eagle, pressed.
void AvatarRoamStandard__PressEagle(AvatarRoamStandard* self)
{
    if (Animation(self->avatar) == AVATAR_ANIM_EAGLE_ATTACK) return;
    if (Animation(self->avatar) == AVATAR_ANIM_EAGLE_ATTACK_2) return;
    if (!self->mode->onGround) return;
    if (!AvatarInventory__WantsPower(self->avatar->inventory)) return;
    if (!HasJuju(self->avatar, self->avatar->tuning.SpiritEagleAttackCost)) return;
    CAvatar__StartAnimation(self->avatar, AVATAR_ANIM_EAGLE_ATTACK, 1, 1, TS_THREAD_ANIM, 1);
    SpendJuju(self->avatar, self->avatar->tuning.SpiritEagleAttackCost);
    CAvatar__StartEagleAttack(self->avatar);
}

// Jaguar, held.
void AvatarRoamStandard__HoldJaguar(AvatarRoamStandard* self) {}

// Dragon, held: keeps the fire in front of the head and pays for it every 0.1 seconds, until the juju is used up.
void AvatarRoamStandard__HoldDragon(AvatarRoamStandard* self)
{
    int animation = Animation(self->avatar);
    if (animation == AVATAR_ANIM_DRAGON_ATTACK) {
        ZeroVec(self->shotDirection);
        SetZ(self->shotDirection, 4.0f);
        self->shotDirection = self->shotDirection * self->avatar->rot;
        Vec3f offset(0.0f, 0.025f, 0.3f);
        offset = offset * self->avatar->rot;
        int head = CActor__GetBoneMatrixAlt(self->avatar, "head");
        self->shotPos = BoneWorldPosition(self->avatar, head);
        self->shotPos += offset;
        if (IsPast(gTime.prevTime, self->nextShotTime)) {
            if (self->mode->onGround && AvatarInventory__WantsPower(self->avatar->inventory) &&
                HasJuju(self->avatar, self->avatar->tuning.SpiritDragonAttackCost)) {
                SetScriptVar(self->avatar, "iSpiritAminalAttackState", 0, TS_THREAD_ANIM);
                SpendJuju(self->avatar, self->avatar->tuning.SpiritDragonAttackCost);
                self->nextShotTime = gTime.prevTime + 0.1f;
            } else {
                AvatarRoamStandard__ReleaseDragon(self);
            }
        }
    } else if (animation == AVATAR_ANIM_STANDING) {
        AvatarRoamStandard__PressDragon(self);
    }
}

// Piranha, held: pays every 0.35 seconds, until the juju is used up.
void AvatarRoamStandard__HoldPiranha(AvatarRoamStandard* self)
{
    int animation = Animation(self->avatar);
    if (animation == AVATAR_ANIM_PIRANHA_ATTACK) {
        if (self->nextShotTime < gTime.prevTime) {
            if (self->mode->onGround && AvatarInventory__WantsPower(self->avatar->inventory) &&
                HasJuju(self->avatar, self->avatar->tuning.SpiritPiranhaAttackCost)) {
                SetScriptVar(self->avatar, "iSpiritAminalAttackState", 0, TS_THREAD_ANIM);
                SpendJuju(self->avatar, self->avatar->tuning.SpiritPiranhaAttackCost);
                self->nextShotTime = gTime.prevTime + 0.35f;
            } else {
                SetScriptVar(self->avatar, "iSpiritAminalAttackState", 1, TS_THREAD_ANIM);
            }
        } else {
            SetScriptVar(self->avatar, "iSpiritAminalAttackState", 0, TS_THREAD_ANIM);
        }
    } else if (animation == AVATAR_ANIM_STANDING) {
        AvatarRoamStandard__PressPiranha(self);
    }
}

// Eagle, held: attacks again.
void AvatarRoamStandard__HoldEagle(AvatarRoamStandard* self)
{
    int animation = Animation(self->avatar);
    if (animation == AVATAR_ANIM_STANDING || animation == AVATAR_ANIM_EAGLE_ATTACK_END) AvatarRoamStandard__PressEagle(self);
}

// Jaguar, released.
void AvatarRoamStandard__ReleaseJaguar(AvatarRoamStandard* self) {}

// Dragon, released: ends the fire.
void AvatarRoamStandard__ReleaseDragon(AvatarRoamStandard* self)
{
    CAvatar__StopDragonAttack(self->avatar);
    SetScriptVar(self->avatar, "iSpiritAminalAttackState", 1, TS_THREAD_ANIM);
}

// Piranha, released.
void AvatarRoamStandard__ReleasePiranha(AvatarRoamStandard* self)
{
    CAvatar__StopPiranhaAttack(self->avatar);
    SetScriptVar(self->avatar, "iSpiritAminalAttackState", 1, TS_THREAD_ANIM);
}

// Eagle, released.
void AvatarRoamStandard__ReleaseEagle(AvatarRoamStandard* self) {}

// Is the thwark, the bolas or the dreamshaker shown in the hand?
int AvatarRoamStandard__IsWeaponShown(AvatarRoamStandard* self)
{
    int bone = self->avatar->thwarkBone;
    if (bone != 0xFF && CActor__IsBoneRenderable(self->avatar, bone)) return 1;
    bone = self->avatar->bolasBone;
    if (bone != 0xFF && CActor__IsBoneRenderable(self->avatar, bone)) return 1;
    bone = self->avatar->dreamshakerBone;
    if (bone != 0xFF && CActor__IsBoneRenderable(self->avatar, bone)) return 1;
    return 0;
}
}

int AvatarRoamStandard::GetSaveSize() { return sizeof(RoamStandardSave); }

// A mistake of the original: reading sets jumpTime to `jumping` and not to the value that was written.
int AvatarRoamStandard::Save(void* data, int save)
{
    RoamStandardSave* record = (RoamStandardSave*)data;
    if (save) {
        record->jumpTime = jumpTime;
        record->leftGroundTime = leftGroundTime;
        record->jumpStartTime = jumpStartTime;
        record->hopFrames = hopFrames;
        record->unk_30C = unk_30C;
        record->unk_310 = unk_310;
        record->jumping = jumping;
        record->canDoubleJump = canDoubleJump;
        record->goal = goal;
    } else {
        jumpTime = (float)record->jumping;
        leftGroundTime = record->leftGroundTime;
        jumpStartTime = record->jumpStartTime;
        hopFrames = record->hopFrames;
        unk_30C = record->unk_30C;
        unk_310 = record->unk_310;
        jumping = record->jumping;
        canDoubleJump = record->canDoubleJump;
        goal = record->goal;
    }
    return AvatarRoamStandard::GetSaveSize();
}
