// The squirrel form of the avatar: jumps, glides and flaps, climbs along the paths of the group "squirrel" and throws acorns.
#define OWNS_8015E00C
#include "game/functions.h"
#include "game/actor_types.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/engine.h"
#include "game/path.h"
#include "game/script.h"
#include "game/weapons.h"
#include "game/world.h"
#include "math/geom.h"

// Animations of the avatar.
enum {
    ANIM_STAND = 0x100,
    ANIM_JUMP = 0x300,
    ANIM_THROW_ACORN = 0x400,
    ANIM_ATTACK = 0x1B00,
    ANIM_GLIDE = 0x5400,
    ANIM_CLIMB = 0x5800
};

enum { WEAPON_ATTACK = 0x34 };               // hit area of the attack, its model is null.dbl

// Hints by number.
enum {
    HINT_NONE = 0,
    HINT_CLIMB = 19,                        // "Press @ to climb"
    HINT_ACORNS = 45                        // "Press @ to perform acorn frenzy"
};

enum { INPUT_JUMP = 4, INPUT_USE = 5 };     // indices in AvatarInputMap::handlers

enum { USES_ACORNS = 2 };                   // CAvatar::unk_6374, the weapon in use

// What the squirrel form writes to a saved game.
struct SquirrelRecord {
    char unk_00[0xC];                       // left as it is
    F32 meter;
    F32 shownMeter;                         // 0x10
    F32 savedMeter;
    F32 minDescentDrag;
    F32 glideDrag;
    F32 unk_1F0;                            // 0x20
    S32 unk_1F8;
    char unk_28[4];
    S32 unk_1FC;
    S32 unk_200;                            // 0x30
    char unk_34[0xC];
};
SIZE_CHECK(SquirrelRecord, 0x40);

extern "C" {
PathManager* GetPathManager() asm("GetPathMgr");
int FindTarget(CAvatar* avatar, const TypeId* type, int kind, GP(char)* out, float range, float angle, int attach, float height)
    asm("CAvatar__FindTarget");

void AvatarRoamSquirrel__ComputeGlide(AvatarRoamSquirrel* self);
int AvatarRoamSquirrel__FindClimbPath(AvatarRoamSquirrel* self, GP(Path)* out, F32* time);
void AvatarRoamSquirrel__UpdateUseAction(AvatarRoamSquirrel* self);
}

extern template struct FunctorA<AvatarRoamSquirrel>;
extern template struct FunctorB<AvatarRoamSquirrel>;
extern template struct LazyValue<AvatarRoamSquirrel, F32>;

// The avatar stands, and the ground is too steep.
static inline int OnSteepGround(AvatarModeRoam* mode)
{
    int steep = 0;
    if (mode->onGround && mode->steep) steep = 1;
    return steep;
}
static inline void SelectWeapon(AvatarWeapons* weapons, int type, int hand)
{
    WeaponInventory__Select(&weapons->inventory, type);
    weapons->hand = hand;
}

AvatarRoamSquirrel::AvatarRoamSquirrel(CAvatar* avatar, AvatarModeRoam* mode)
    : AvatarRoamState(avatar, mode),
      item(avatar, &inputs),
      on_120(this, &AvatarRoamSquirrel::On_801618D0),
      on_130(this, &AvatarRoamSquirrel::On_80160B14),
      on_140(this, &AvatarRoamSquirrel::On_80160A28),
      on_150(this, &AvatarRoamSquirrel::On_80160AC0),
      on_160(this, &AvatarRoamSquirrel::On_80160B18),
      on_170(this, &AvatarRoamSquirrel::On_80160C28),
      on_180(this, &AvatarRoamSquirrel::On_80160C38),
      on_190(this, &AvatarRoamSquirrel::On_80160D74),
      on_1A0(this, &AvatarRoamSquirrel::On_80160DCC),
      on_1B0(this, &AvatarRoamSquirrel::On_80160F88)
{
}

// The jump input jumps and glides. What the use input does when it is pressed depends on the place, see AvatarRoamSquirrel__UpdateUseAction.
void AvatarRoamSquirrel::Init()
{
    AvatarInputMap& map = inputs;
    map.handlers[INPUT_JUMP][0] = &on_180;
    map.handlers[INPUT_JUMP][1] = &on_170;
    map.handlers[INPUT_USE][1] = &on_1B0;
    map.stick = &on_120;
    glide.Init(this, &AvatarRoamSquirrel::ComputeGlide);
    avatar->squirrelMeter = &glide;
    effect = 0;
    for (int i = 0; i < 15; i++) avatar->squirrelCounts[i] = 0;
    unk_200 = 0;
}

// The drag that gives the two descent speeds.
void AvatarRoamSquirrel::TuningChanged()
{
    AvatarTuning* body = &avatar->tuning;
    AvatarRoamTuning* roam = &mode->tuning;
    unk_1E8 = body->Gravity / roam->MinSquirrelDescentSpeed;
    unk_1EC = body->Gravity / roam->SquirrelGlideDescentSpeed;
}

extern "C" {
// Starts the attack, with an invisible weapon.
void AvatarRoamSquirrel__StartAttack(AvatarRoamSquirrel* self)
{
    CAvatar__StartAnimation(self->avatar, ANIM_ATTACK, 0, 0, 0, 1);
    self->unk_1F8 = 0;
    WeaponInventory__Add((char*)&self->avatar->weapons.inventory, WEAPON_ATTACK);
    SelectWeapon(&self->avatar->weapons, WEAPON_ATTACK, 4);
    AvatarWeapons__Show(&self->avatar->weapons, 1);
    AvatarWeapons__SetCollisionEnabled((char*)&self->avatar->weapons, 1);
}

// Ends it.
void AvatarRoamSquirrel__EndAttack(AvatarRoamSquirrel* self)
{
    AvatarWeapons__SetCollisionEnabled((char*)&self->avatar->weapons, 0);
    CAvatar__StartAnimation(self->avatar, ANIM_STAND, 0, 0, 0, 1);
}

void fn_80160B14(AvatarRoamSquirrel* self) {}

// One flap: raises the lift by a step. From 0.7 of the greatest lift on, feathers fall off.
void AvatarRoamSquirrel__Flap(AvatarRoamSquirrel* self)
{
    if (self->unk_1F8) {
        self->unk_1F8 = 0;
        self->unk_1F0 = 0.0f;
    }
    CActor__SetAnimScriptVarInt((char*)self->avatar, "squirrelFlap", 1, 0);
    float lift = self->meter;
    if (lift <= 0.0f) {
        self->meter = self->mode->tuning.LiftTargetStep;
    } else {
        AvatarRoamTuning* tuning = &self->mode->tuning;
        float raised = lift + tuning->LiftTargetStep;
        self->meter = raised;
        if (raised >= tuning->LiftTargetMax * 0.7f && !self->effect) {
            CAvatar* avatar = self->avatar;
            self->effect = (char*)ParticleEmitter__Create("FeatherTrail", &avatar->pos, (int)&avatar->vel, 0, 0, 0, 0, 0, -1);
        }
    }
    if (self->meter > self->mode->tuning.LiftTargetMax) self->meter = self->mode->tuning.LiftTargetMax;
}

// Jump released.
void AvatarRoamSquirrel__OnJumpReleased(AvatarRoamSquirrel* self) { self->unk_1F0 = self->mode->tuning.FlapTime; }

// Jump pressed: jumps from the ground, or begins to glide in the air. The glide is an updraft without strength from the floor up,
// which switches to the updraft mode.
void AvatarRoamSquirrel__OnJumpPressed(AvatarRoamSquirrel* self)
{
    if (OnSteepGround(self->mode)) return;
    CAvatar* avatar = self->avatar;
    if (avatar->inventory->guise != AVATAR_ITEM_SQUIRREL) return;
    if (self->mode->onGround) {
        CAvatar__StartAnimation(avatar, ANIM_JUMP, 0, 0, 0, 1);
        AvatarRoamTuning* tuning = &self->mode->tuning;
        float lift = tuning->LiftTargetMax;
        self->meter = lift;
        self->shownMeter = lift;
        self->savedMeter = lift;
        self->unk_1F0 = tuning->FlapTime;
        CActor__SetAnimScriptVarInt((char*)self->avatar, "squirrelFlap", 1, 0);
    } else {
        CAvatar__StartAnimation(avatar, ANIM_GLIDE, 0, 0, 0, 1);
        self->unk_1F8 = 1;
        F32 floor;
        self->avatar->floorHeight->Get(&floor);
        CAvatar* glider = self->avatar;
        CAvatar__SetUpdraft((char*)glider, 0.0f, floor, 10000.0f, &glider->pos);
        CAvatar__UseGlideCamera(self->avatar, 1);
    }
}

// Use input at a path: climbs along it, without control by the player.
void AvatarRoamSquirrel__StartClimb(AvatarRoamSquirrel* self)
{
    self->onPath = 1;
    CAvatar__EnableControl(self->avatar, 0);
    CAvatar__StartAnimation(self->avatar, ANIM_CLIMB, 0, 0, 0, 1);
}

// Use input at a pile of acorns: turns to the target that the AI script of the pile gives and throws.
void AvatarRoamSquirrel__StartAcornThrow(AvatarRoamSquirrel* self)
{
    self->unk_228 = ScriptGetVariableFloat((char*)((CActor*)(void*)self->unk_220)->ts, TS_THREAD_AI, "acornTargetX");
    self->unk_22C = ScriptGetVariableFloat((char*)((CActor*)(void*)self->unk_220)->ts, TS_THREAD_AI, "acornTargetY");
    self->unk_230 = ScriptGetVariableFloat((char*)((CActor*)(void*)self->unk_220)->ts, TS_THREAD_AI, "acornTargetZ");
    self->unk_21C = 1;
    self->unk_224 = self->avatar->unk_6374;
    self->avatar->unk_6374 = USES_ACORNS;
    AvatarSetScriptVarFloat(self->avatar, "acornTargetX", self->unk_228, 0);
    AvatarSetScriptVarFloat(self->avatar, "acornTargetY", self->unk_22C, 0);
    AvatarSetScriptVarFloat(self->avatar, "acornTargetZ", self->unk_230, 0);
    CAvatar__StartAnimation(self->avatar, ANIM_THROW_ACORN, 0, 0, 0, 1);
    Vec3f target(self->unk_228, self->unk_22C, self->unk_230);
    float yaw = Yaw(target - self->avatar->pos);
    AvatarModeRoam* mode = self->mode;
    mode->yawMode = 0;
    mode->goalYaw = yaw;
    mode->unk_27F0 = 0.5f;
    mode->unk_27E8 = 1.0f;
}

// Use input released: ends the throw.
void AvatarRoamSquirrel__EndAcornThrow(AvatarRoamSquirrel* self)
{
    if (self->unk_21C) {
        self->unk_21C = 0;
        CAvatar__StartAnimation(self->avatar, ANIM_STAND, 1, 1, 0, 1);
        self->avatar->unk_6374 = self->unk_224;
    }
}
}

void AvatarRoamSquirrel::Begin()
{
    AvatarItemUse__Begin((char*)&item, "AnmlBoundSq");
    CAvatar* owner = avatar;
    footBones[1] = owner->rightFootBone;
    footBones[0] = owner->leftFootBone;
    CActor__GetBoneMatrix(owner, "footLeft", &owner->leftFootBone);
    CActor__GetBoneMatrix(avatar, "footRight", &avatar->rightFootBone);
    AvatarModeRoam* roam = mode;
    CAvatar* feet = avatar;
    footBones[2] = roam->toesLeftBone;
    footBones[3] = roam->toesRightBone;
    U8 left = feet->leftFootBone, right = feet->rightFootBone;
    roam->toesLeftBone = left;
    roam->toesRightBone = right;
    startTime = gTime.prevTime;
    unk_1F8 = 0;
    AvatarRoamTuning__SetForm((char*)&mode->tuning, (char*)&mode->tuning.Squirrel);
    AvatarRoamTuning__SetAir((char*)&mode->tuning, (char*)&mode->tuning.SquirrelAir);
    avatar->squirrelMeter->Get(&meter);
    float lift = meter;
    shownMeter = lift;
    onPath = 0;
    path = 0;
    savedMeter = lift;
    unk_21C = 0;
    if (mode->onGround) {
        unk_1FC = 1;
        CActor__SetAnimScriptVarInt((char*)avatar, "squirrelFlap", 0, 0);
        unk_1F0 = 0.0f;
    } else {
        unk_1FC = 0;
        if (ControllerMap__IsHeld(CAvatar__GetControllerMap((char*)avatar), 0, 0)) {
            unk_1F0 = 0.0f;
            CActor__SetAnimScriptVarInt((char*)avatar, "squirrelFlap", 1, 0);
        } else {
            unk_1F0 = mode->tuning.FlapTime;
            CActor__SetAnimScriptVarInt((char*)avatar, "squirrelFlap", 1, 0);
        }
    }
    CAvatar__SetInputMap(avatar, &inputs);
    CActor__SetAnimScriptVarInt((char*)avatar, "underControl", 1, 0);
    CAvatar__StartAnimation(avatar, ANIM_STAND, 1, 1, 0, 1);
    {
        LazyValueBase* control = avatar->control;
        S32 on = 1;
        control->Set(&on);
    }
    CGameMgr__ShowHint((char*)&gGame->hints, HINT_NONE, 0.0f, 0);
}

void AvatarRoamSquirrel::BeginStep(F32 dt)
{
    mode->unk_2800 = 0.0f;
    AvatarModeRoam__BeginStep((char*)mode);
    AvatarItemUse__BeginStep((char*)&item);
}

static inline Vec3f EndOf(Path* path) { return path->EvaluateAtDistance(CPath__GetLength(path)); }
// Slot 9 only exists in this class.
static inline void DrawCurve(Path* path) { ((BezierPath*)path)->DebugDrawCurve(0.25f); }

// Moves the avatar along the path, 3 units per second, or follows the lift in the air: meter falls to
// LiftTargetMin after a flap, shownMeter lags behind it, and savedMeter is what the avatar uses, 0 to 1.
void AvatarRoamSquirrel::AfterSteps()
{
    float dt = gTime.dt;
    AvatarModeRoam__AfterSteps(mode);
    AvatarItemUse__AfterSteps((char*)&item, 1.0f);
    AvatarRoamSquirrel__UpdateUseAction(this);
    if (onPath) {
        DrawCurve(path);
        pathTime += dt * 3.0f;
        if (pathTime > CPath__GetLength(path)) {
            onPath = 0;
            mode->onGround = 0;
            Vec3f end = EndOf(path);
            ZeroVec(avatar->vel);
            avatar->pos = end;
            mode->groundPos = end;
            avatar->Actor_v17();
            CAvatar__EnableControl(avatar, 1);
            CAvatar__StartAnimation(avatar, ANIM_STAND, 0, 0, 0, 1);
        } else {
            mode->onGround = 0;
            Vec3f place = path->EvaluateAtDistance(pathTime);
            {
                Vec3f d = place - avatar->pos;
                avatar->vel = d;
            }
            avatar->pos = place;
            mode->groundPos = place;
            Vec3f direction = path->GetTangentAtDistance(pathTime);
            Matrix3__FromUnitDirection(&avatar->rot, &direction, 2, 1, 1);
            avatar->Actor_v17();
        }
    } else if ((S16)ts_GetCurrentScript((char*)avatar->ts, TS_THREAD_ANIM) != ANIM_ATTACK) {
        if (mode->onGround == 0) {
            if (unk_1FC) {
                unk_1F0 = mode->tuning.FlapTime;
                unk_1FC = 0;
            } else {
                float smoothDt = gTime.smoothDt;
                unk_1F0 = 0.0f;
                if (avatar->Protagonist_v41()->y < 0.0f) {
                    if (AvatarInput__IsHeld((char*)avatar->input, INPUT_JUMP)) {
                        CActor__SetAnimScriptVarInt((char*)avatar, "squirrelFlap", 1, 0);
                    } else {
                        CActor__SetAnimScriptVarInt((char*)avatar, "squirrelFlap", 0, 0);
                        unk_1F8 = 0;
                    }
                }
                if (unk_1F8 == 0) {
                    AvatarRoamTuning* tuning = &mode->tuning;
                    meter = (tuning->LiftTargetReleasedTau * meter + smoothDt * tuning->LiftTargetMin) /
                            (tuning->LiftTargetReleasedTau + smoothDt);
                    shownMeter = (shownMeter * tuning->LiftTau + meter * smoothDt) / (tuning->LiftTau + smoothDt);
                    if (shownMeter < 0.0f) shownMeter = 0.0f;
                    if (shownMeter < 1.0f) savedMeter = shownMeter;
                    else savedMeter = 1.0f;
                } else {
                    // The stick to the side chooses the frame.
                    CActor__SetFrameFraction(avatar, 0, -unk_1F4 * 0.5f + 0.5f);
                }
            }
        } else if (mode->unk_28C0) {
            unk_1FC = 1;
            {
                AvatarInputMap* map = &inputs;
                map->handlers[INPUT_JUMP][0] = &on_180;
            }
            meter = mode->tuning.LiftTargetMin;
            shownMeter = 0.0f;
            savedMeter = 0.0f;
            CActor__SetAnimScriptVarInt((char*)avatar, "squirrelFlap", 0, 0);
            unk_1F0 = 0.0f;
            CAvatar__UseGlideCamera(avatar, 0);
            if (unk_1F8) unk_1F8 = 0;
        }
    }
    if (mode->onGround) CAvatar__UseGlideCamera(avatar, 0);
    if (meter < mode->tuning.LiftTargetMax * 0.7f) {
        if (effect) {
            ParticleEmitter__Kill(effect);
            effect = 0;
        }
    }
}

static inline void SetToes(AvatarModeRoam* mode, U8 left, U8 right)
{
    mode->toesLeftBone = left;
    mode->toesRightBone = right;
}

// The lift is kept for the next state. The camera goes back to its normal distance if there is no updraft.
void AvatarRoamSquirrel::End()
{
    AvatarItemUse__End((char*)&item);
    avatar->rightFootBone = footBones[1];
    avatar->leftFootBone = footBones[0];
    SetToes(mode, footBones[2], footBones[3]);
    if (avatar->unk_6374 == USES_ACORNS) avatar->unk_6374 = unk_224;
    SelectWeapon(&avatar->weapons, kWeaponNone, 1);
    mode->unk_2800 = 0.0f;
    avatar->squirrelMeter->Set(&savedMeter);
    AvatarUpdraft updraft;
    avatar->updraft->Get(&updraft);
    if (updraft.strength < 0.0f) CAvatar__UseGlideCamera(avatar, 0);
    if (unk_1F8) unk_1F8 = 0;
    if (effect) {
        ParticleEmitter__Kill(effect);
        effect = 0;
    }
}

extern "C" {
// The stick.
void AvatarRoamSquirrel__OnStick(AvatarRoamSquirrel* self, float x, float y)
{
    if (self->unk_21C) return;
    AvatarModeRoam* mode = self->mode;
    if (mode->onGround) {
        AvatarRoamState__OnStick((char*)self, x, y);
    } else if (self->unk_1F8) {
        self->unk_1F4 = x;
        AvatarRoamState__SteerFromStick((char*)self, x, y, mode->tuning.SquirrelMaxFlapSpeed);
    } else {
        AvatarRoamState__SteerFromStick((char*)self, x, y, mode->tuning.SquirrelMaxGlideSpeed);
    }
}

// The meter is only ever stored, so any value is valid.
void AvatarRoamSquirrel__ComputeGlide(AvatarRoamSquirrel* self) { self->glide.valid = 1; }

// Looks for a path of the group "squirrel" less than 1 unit from the avatar. Returns 1, the path and the distance along it.
int AvatarRoamSquirrel__FindClimbPath(AvatarRoamSquirrel* self, GP(Path)* out, F32* time)
{
    if (PathManager__FindFirstPath((char*)GetPathManager(), "squirrel")) {
        Path* path;
        {
            Vec3f pos = self->avatar->pos;
            PathManager* paths = GetPathManager();
            path = (Path*)PathManager__FindNearestPath(paths, &pos, PathManager__GetGroupMask((char*)GetPathManager(), "squirrel"));
        }
        if (path) {
            DrawCurve(path);
            Path__SetMeasureHeight(path, 1);
            *time = path->GetNearestDistance(self->avatar->pos);
            Vec3f place = path->EvaluateAtDistance(*time);
            DebugDraw__Point_801BDB48(&place, 6, 0.2f);
            if (LenSq(place - self->avatar->pos) < 1.0f) {
                *out = path;
                return 1;
            }
        }
    }
    *out = 0;
    return 0;
}

// What the use input does here: throws acorns at a pile within 1.5 units, or climbs a path nearby. Shows the hint for it.
void AvatarRoamSquirrel__UpdateUseAction(AvatarRoamSquirrel* self)
{
    float seconds = 0.0f;
    int hint = HINT_NONE;
    if (FindTarget(self->avatar, kClass_Simple, ACTOR_ACORNPILE, &self->unk_220, 1.5f, Rad(360.0f), 0, 1.0f) && self->mode->onGround) {
        self->inputs.handlers[INPUT_USE][0] = &self->on_1A0;
        hint = HINT_ACORNS;
    } else if (!self->onPath && AvatarRoamSquirrel__FindClimbPath(self, &self->path, &self->pathTime) && self->mode->onGround) {
        self->inputs.handlers[INPUT_USE][0] = &self->on_190;
        hint = HINT_CLIMB;
    }
    if (hint) CGameMgr__ShowHint((char*)&gGame->hints, hint, seconds, 0);
}
}

int AvatarRoamSquirrel::GetSaveSize() { return sizeof(SquirrelRecord); }

int AvatarRoamSquirrel::Save(void* data, int save)
{
    SquirrelRecord* record = (SquirrelRecord*)data;
    if (save) {
        record->meter = meter;
        record->shownMeter = shownMeter;
        record->savedMeter = savedMeter;
        record->minDescentDrag = unk_1E8;
        record->glideDrag = unk_1EC;
        record->unk_1F0 = unk_1F0;
        record->unk_1F8 = unk_1F8;
        record->unk_1FC = unk_1FC;
        record->unk_200 = unk_200;
    } else {
        Begin();
        meter = record->meter;
        shownMeter = record->shownMeter;
        savedMeter = record->savedMeter;
        unk_1E8 = record->minDescentDrag;
        unk_1EC = record->glideDrag;
        unk_1F0 = record->unk_1F0;
        unk_1F8 = record->unk_1F8;
        unk_1FC = record->unk_1FC;
        unk_200 = record->unk_200;
    }
    return AvatarRoamSquirrel::GetSaveSize();
}
