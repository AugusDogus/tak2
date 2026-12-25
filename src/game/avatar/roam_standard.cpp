// AvatarRoamStandard, on foot: its frame, the button combinations, the attacks of the spirit animals, and saving.
#define OWNS_8012C6E0
#include "game/functions.h"
#include "game/avatar.h"
#include "game/engine.h"
#include "game/level.h"
#include "game/menu.h"
#include "game/script.h"
#include "game/world.h"
#include "math/geom.h"

// Animations of the avatar: script labels, the entry in the high byte. The names are descriptive.
enum {
    ANIM_STAND = 0x100,
    ANIM_STANDING = 0x101,
    ANIM_JAGUAR_ATTACK = 0x6F00,
    ANIM_PIRANHA_START = 0x7000,
    ANIM_PIRANHA_ATTACK = 0x7001,
    ANIM_DRAGON_START = 0x7100,
    ANIM_DRAGON_ATTACK = 0x7101,
    ANIM_EAGLE_ATTACK = 0x7200,
    ANIM_EAGLE_ATTACK_2 = 0x7201,
    ANIM_EAGLE_ATTACK_END = 0x7202
};

// CGameMgr::guise, the spirit animal of the avatar. The attack costs (AvatarTuning) have the names of the animals.
enum { SPIRIT_NONE = 0, SPIRIT_JAGUAR = 1, SPIRIT_DRAGON = 2, SPIRIT_PIRANHA = 4, SPIRIT_EAGLE = 8 };

// Buttons in the combination history: B, Y, X.
enum { COMBO_NONE = 0, COMBO_SWING = 1, COMBO_THROW = 2, COMBO_ACTION = 3, COMBO_ANY = 0xFF };
enum { COMBO_LENGTH = 5 };

enum { ITEM_CLAWS = 28 };               // more items of the avatar (AvatarItem)

// A button that was pressed and the time when it is forgotten, 0 for none.
struct ComboEntry {
    S32 button;
    F32 endTime;
};

// What is saved of the state.
struct RoamStandardSave {
    F32 unk_2E4;                        // written, but not read
    F32 leftGroundTime;
    F32 jumpStartTime;
    S32 unk_2F0;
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
extern ComboEntry lbl_803A2BC4[COMBO_LENGTH];   // newest first, for all avatars
extern S32 lbl_8040512C[2];                     // COMBO_ACTION after COMBO_SWING

void SetScriptVar(CAvatar* avatar, const char* name, int value, int thread) asm("CActor_SetAnimScriptVarInt");
void StartDragonBreath(CAvatar* avatar, Vec3f* pos, Vec3f* velocity) asm("fn_801194EC");
Vec3f BoneWorldPosition(CActor* actor, int bone) asm("fn_8023BF5C");

void fn_8012D098(AvatarRoamStandard* self);
void fn_8012EC78(AvatarRoamStandard* self, int button);
int fn_8012ED18(AvatarRoamStandard* self, S32* buttons, int count);
void fn_8012EF84(AvatarRoamStandard* self);
void fn_8012F080(AvatarRoamStandard* self);
void fn_8012F2C8(AvatarRoamStandard* self);
void fn_8012F3AC(AvatarRoamStandard* self);
void fn_8012F48C(AvatarRoamStandard* self);
void fn_8012F490(AvatarRoamStandard* self);
void fn_8012F744(AvatarRoamStandard* self);
void fn_8012F870(AvatarRoamStandard* self);
void fn_8012F8C4(AvatarRoamStandard* self);
void fn_8012F8C8(AvatarRoamStandard* self);
void fn_8012F910(AvatarRoamStandard* self);
void fn_8012F958(AvatarRoamStandard* self);
}

static inline int Animation(CAvatar* avatar) { return (S16)ts_GetCurrentScript((char*)avatar->ts, TS_THREAD_ANIM); }
static inline bool HasJuju(CAvatar* avatar, float cost) { return fn_80182684(avatar->inventory, AVATAR_ITEM_JUJU) >= cost; }
static inline void SpendJuju(CAvatar* avatar, float cost) { fn_8011B0F8(avatar->inventory, 0, cost); }
static inline void SetControl(CAvatar* avatar, int on) { S32 v = on; avatar->control->Set(&v); }
static inline void SetForm(AvatarRoamTuning& tuning, AvatarRoamForm& form) { fn_80140B64((char*)&tuning, (char*)&form); }
static inline void SetAir(AvatarRoamTuning& tuning, AvatarAirTuning& air) { fn_80140BC0((char*)&tuning, (char*)&air); }
static inline int OnFlatGround(const AvatarModeRoam* mode) { return mode->onGround && !mode->steep; }

static inline bool IsPast(float now, float time) { return time < now; }

// Bit 0 of the script flags of the flea.
static inline int IsFleaReady(const AvatarRoamFlea& state)
{
    if (!state.unk_18C) return 0;
    return state.flea->ts->scriptFlags & 1;
}

void AvatarRoamStandard::Begin()
{
    SetAir(mode->tuning, mode->tuning.StandardAir);
    unk_30C = 0;
    unk_310 = 0;
    unk_314 = 0;
    fn_8012BF00(this);
    fn_8012AA6C(this);
    SetScriptVar(avatar, "translationAllowed", 1, TS_THREAD_ANIM);
    SetScriptVar(avatar, "rotationAllowed", 1, TS_THREAD_ANIM);
    fn_8010F194(avatar, &inputs);
    CAvatar_StartAnimation(avatar, ANIM_STAND, 0, 1, TS_THREAD_ANIM, 1);
    jumpStartTime = 0.0f;
    leftGroundTime = mode->onGround ? (float)gTime.prevTime : 0.0f;
    unk_2F0 = -1;
    jumping = 0;
    canDoubleJump = 0;
    unk_320 = 0;
    mode->airborne = 0;
    unk_324 = 0;
    SetControl(avatar, 1);
    for (int i = 0; i < 3; i++) history[i] = avatar->yaw;
}

void AvatarRoamStandard::End() { fn_80119780(avatar, 1); }

// Remembers the heading, chooses the settings of the movement (others with enough juju), and jumps again if
// the jump button was pressed in the air at most JumpHopWindow seconds before the landing. That jump comes three frames later.
void AvatarRoamStandard::Think()
{
    fn_80131CCC(mode);
    fn_8012BEFC(this);
    history[2] = history[1];
    history[1] = history[0];
    history[0] = avatar->yaw;
    if (fn_8011A730(avatar->inventory) && HasJuju(avatar, avatar->tuning.jujuMoveCostPerSecond)) {
        SetForm(mode->tuning, mode->tuning.Juju);
        SetAir(mode->tuning, mode->tuning.JujuAir);
    } else {
        SetForm(mode->tuning, mode->tuning.Upright);
        SetAir(mode->tuning, mode->tuning.StandardAir);
    }
    if (OnFlatGround(mode)) {
        canDoubleJump = 0;
        if (mode->unk_28C0) {
            if (jumpStartTime + mode->tuning.JumpHopWindow >= gTime.prevTime) unk_2F0 = 2;
        } else if (unk_2F0 >= 0) {
            unk_2F0--;
            if (unk_2F0 < 0) fn_8012BB9C(this, 0);
        }
    }
    if (gWorld->setup->level == LEVEL_D_FLEA) {
        if (IsFleaReady(mode->flea) && lbl_8040641C[0] != -1.0f) fn_801307F8((char*)mode);
    }
}

// Follows the jump, at most 3 seconds, and installs the input handlers for the next frame.
void AvatarRoamStandard::AfterSteps()
{
    if (avatar->healthState > 2) {
        fn_80136478(mode);
        return;
    }
    if (mode->unk_28C8) {
        jumping = 0;
        if (!mode->onGround) canDoubleJump = 1;
    } else if (jumping) {
        unk_2E4 += gTime.dt;
        if (unk_2E4 > 3.0f) jumping = 0;
    }
    fn_80136478(mode);
    fn_8012AA6C(this);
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
void fn_8012EC78(AvatarRoamStandard* self, int button)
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
int fn_8012ED18(AvatarRoamStandard* self, S32* buttons, int count)
{
    float now = gTime.prevTime;
    for (int i = 0; i < count; i++) {
        ComboEntry* entry = &lbl_803A2BC4[i];
        if (!((now < entry->endTime || entry->endTime == 0.0f) && (buttons[i] == entry->button || buttons[i] == COMBO_ANY))) return 0;
    }
    return 1;
}

// L + X was pressed: attacks with the spirit animal, after a swing it is the lightning.
void fn_8012ED8C(AvatarRoamStandard* self)
{
    fn_8012EC78(self, COMBO_ACTION);
    if (fn_8012ED18(self, lbl_8040512C, 2)) {
        // fn_8012D098 adds COMBO_ACTION itself.
        fn_8012EC78(self, COMBO_NONE);
        fn_8012EC78(self, COMBO_SWING);
        fn_8012D098(self);
        return;
    }
    switch (gGame->guise) {
    case SPIRIT_NONE: break;
    case SPIRIT_JAGUAR: fn_8012EF84(self); break;
    case SPIRIT_DRAGON: fn_8012F080(self); break;
    case SPIRIT_PIRANHA: fn_8012F2C8(self); break;
    case SPIRIT_EAGLE: fn_8012F3AC(self); break;
    default: break;
    }
}

// L + X is held.
void fn_8012EE60(AvatarRoamStandard* self)
{
    S16 animation = ts_GetCurrentScript((char*)self->avatar->ts, TS_THREAD_ANIM);
    if (animation == 0x3E05 || animation == 0x3E06) return;
    switch (gGame->guise) {
    case SPIRIT_NONE: break;
    case SPIRIT_JAGUAR: fn_8012F48C(self); break;
    case SPIRIT_DRAGON: fn_8012F490(self); break;
    case SPIRIT_PIRANHA: fn_8012F744(self); break;
    case SPIRIT_EAGLE: fn_8012F870(self); break;
    default: break;
    }
}

// L + X was released.
void fn_8012EF10(AvatarRoamStandard* self)
{
    switch (gGame->guise) {
    case SPIRIT_JAGUAR: fn_8012F8C4(self); break;
    case SPIRIT_DRAGON: fn_8012F8C8(self); break;
    case SPIRIT_PIRANHA: fn_8012F910(self); break;
    case SPIRIT_EAGLE: fn_8012F958(self); break;
    case SPIRIT_NONE:
    default: break;
    }
}

// Jaguar, pressed: attacks with the claws.
void fn_8012EF84(AvatarRoamStandard* self)
{
    if (Animation(self->avatar) == ANIM_JAGUAR_ATTACK) return;
    if (!fn_8011A730(self->avatar->inventory)) return;
    if (!HasJuju(self->avatar, self->avatar->tuning.SpiritJaguarAttackCost)) return;
    fn_8011B9B8(self->avatar->inventory, ITEM_CLAWS, 0, 1.0f);
    fn_8011B814(self->avatar->inventory, ITEM_CLAWS, 0);
    CAvatar_StartAnimation(self->avatar, ANIM_JAGUAR_ATTACK, 1, 1, TS_THREAD_ANIM, 1);
    SpendJuju(self->avatar, self->avatar->tuning.SpiritJaguarAttackCost);
    Sfx_Play3D("jaguar_call", self->avatar, 1.0f, 0.0f, 0);
}

// Dragon, pressed: starts to breathe fire. It needs 600 juju and costs 500.
void fn_8012F080(AvatarRoamStandard* self)
{
    if (Animation(self->avatar) == ANIM_DRAGON_START) return;
    self->nextShotTime = gTime.prevTime + 0.1f;
    if (!self->mode->onGround) return;
    if (!fn_8011A730(self->avatar->inventory)) return;
    if (!HasJuju(self->avatar, 600.0f)) return;
    CAvatar_StartAnimation(self->avatar, ANIM_DRAGON_START, 1, 1, TS_THREAD_ANIM, 1);
    SpendJuju(self->avatar, 500.0f);
    ZeroVec(self->shotDirection);
    SetZ(self->shotDirection, 4.5f);
    self->shotDirection = self->shotDirection * self->avatar->rot;
    Vec3f offset(0.0f, -0.4f, 0.25f);
    offset = offset * self->avatar->rot;
    int head = CActor_GetBoneMatrixAlt(self->avatar, "head");
    self->shotPos = fn_8023BE1C(self->avatar, head, &offset);
    StartDragonBreath(self->avatar, &self->shotPos, &self->shotDirection);
}

// Piranha, pressed. It needs 600 juju and takes all of them.
void fn_8012F2C8(AvatarRoamStandard* self)
{
    S16 animation = ts_GetCurrentScript((char*)self->avatar->ts, TS_THREAD_ANIM);
    if (animation == ANIM_PIRANHA_START || animation == ANIM_PIRANHA_ATTACK) return;
    self->nextShotTime = gTime.prevTime + 2.0f;
    if (!self->mode->onGround) return;
    if (!fn_8011A730(self->avatar->inventory)) return;
    float cost = 600.0f;
    if (!HasJuju(self->avatar, cost)) return;
    fn_80119634((char*)self->avatar);
    CAvatar_StartAnimation(self->avatar, ANIM_PIRANHA_START, 1, 1, TS_THREAD_ANIM, 1);
    SpendJuju(self->avatar, cost);
}

// Eagle, pressed.
void fn_8012F3AC(AvatarRoamStandard* self)
{
    if (Animation(self->avatar) == ANIM_EAGLE_ATTACK) return;
    if (Animation(self->avatar) == ANIM_EAGLE_ATTACK_2) return;
    if (!self->mode->onGround) return;
    if (!fn_8011A730(self->avatar->inventory)) return;
    if (!HasJuju(self->avatar, self->avatar->tuning.SpiritEagleAttackCost)) return;
    CAvatar_StartAnimation(self->avatar, ANIM_EAGLE_ATTACK, 1, 1, TS_THREAD_ANIM, 1);
    SpendJuju(self->avatar, self->avatar->tuning.SpiritEagleAttackCost);
    fn_80119700((char*)self->avatar);
}

// Jaguar, held.
void fn_8012F48C(AvatarRoamStandard* self) {}

// Dragon, held: keeps the fire in front of the head and pays for it every 0.1 seconds, until the juju is used up.
void fn_8012F490(AvatarRoamStandard* self)
{
    int animation = Animation(self->avatar);
    if (animation == ANIM_DRAGON_ATTACK) {
        ZeroVec(self->shotDirection);
        SetZ(self->shotDirection, 4.0f);
        self->shotDirection = self->shotDirection * self->avatar->rot;
        Vec3f offset(0.0f, 0.025f, 0.3f);
        offset = offset * self->avatar->rot;
        int head = CActor_GetBoneMatrixAlt(self->avatar, "head");
        self->shotPos = BoneWorldPosition(self->avatar, head);
        self->shotPos += offset;
        if (IsPast(gTime.prevTime, self->nextShotTime)) {
            if (self->mode->onGround && fn_8011A730(self->avatar->inventory) &&
                HasJuju(self->avatar, self->avatar->tuning.SpiritDragonAttackCost)) {
                SetScriptVar(self->avatar, "iSpiritAminalAttackState", 0, TS_THREAD_ANIM);
                SpendJuju(self->avatar, self->avatar->tuning.SpiritDragonAttackCost);
                self->nextShotTime = gTime.prevTime + 0.1f;
            } else {
                fn_8012F8C8(self);
            }
        }
    } else if (animation == ANIM_STANDING) {
        fn_8012F080(self);
    }
}

// Piranha, held: pays every 0.35 seconds, until the juju is used up.
void fn_8012F744(AvatarRoamStandard* self)
{
    int animation = Animation(self->avatar);
    if (animation == ANIM_PIRANHA_ATTACK) {
        if (self->nextShotTime < gTime.prevTime) {
            if (self->mode->onGround && fn_8011A730(self->avatar->inventory) &&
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
    } else if (animation == ANIM_STANDING) {
        fn_8012F2C8(self);
    }
}

// Eagle, held: attacks again.
void fn_8012F870(AvatarRoamStandard* self)
{
    int animation = Animation(self->avatar);
    if (animation == ANIM_STANDING || animation == ANIM_EAGLE_ATTACK_END) fn_8012F3AC(self);
}

// Jaguar, released.
void fn_8012F8C4(AvatarRoamStandard* self) {}

// Dragon, released: ends the fire.
void fn_8012F8C8(AvatarRoamStandard* self)
{
    fn_801195CC((char*)self->avatar);
    SetScriptVar(self->avatar, "iSpiritAminalAttackState", 1, TS_THREAD_ANIM);
}

// Piranha, released.
void fn_8012F910(AvatarRoamStandard* self)
{
    fn_801196B0((char*)self->avatar);
    SetScriptVar(self->avatar, "iSpiritAminalAttackState", 1, TS_THREAD_ANIM);
}

// Eagle, released.
void fn_8012F958(AvatarRoamStandard* self) {}

// Is the thwark, the bolas or the dreamshaker shown in the hand?
int fn_8012F95C(AvatarRoamStandard* self)
{
    int bone = self->avatar->thwarkBone;
    if (bone != 0xFF && fn_8023BD8C(self->avatar, bone)) return 1;
    bone = self->avatar->bolasBone;
    if (bone != 0xFF && fn_8023BD8C(self->avatar, bone)) return 1;
    bone = self->avatar->dreamshakerBone;
    if (bone != 0xFF && fn_8023BD8C(self->avatar, bone)) return 1;
    return 0;
}
}

int AvatarRoamStandard::GetSaveSize() { return sizeof(RoamStandardSave); }

// Reading sets unk_2E4 to `jumping` and not to the value that was written.
int AvatarRoamStandard::Save(void* data, int save)
{
    RoamStandardSave* record = (RoamStandardSave*)data;
    if (save) {
        record->unk_2E4 = unk_2E4;
        record->leftGroundTime = leftGroundTime;
        record->jumpStartTime = jumpStartTime;
        record->unk_2F0 = unk_2F0;
        record->unk_30C = unk_30C;
        record->unk_310 = unk_310;
        record->jumping = jumping;
        record->canDoubleJump = canDoubleJump;
        record->goal = goal;
    } else {
        unk_2E4 = (float)record->jumping;
        leftGroundTime = record->leftGroundTime;
        jumpStartTime = record->jumpStartTime;
        unk_2F0 = record->unk_2F0;
        unk_30C = record->unk_30C;
        unk_310 = record->unk_310;
        jumping = record->jumping;
        canDoubleJump = record->canDoubleJump;
        goal = record->goal;
    }
    return AvatarRoamStandard::GetSaveSize();
}
