// The squirrel form of the avatar: jumps, glides and flaps, climbs along the paths of the group "squirrel" and throws acorns.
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

// Rows, by the keys of the default mapping, and columns of AvatarInputMap::handlers.
enum { INPUT_A = 4, INPUT_X = 5 };
enum { INPUT_PRESSED = 0, INPUT_RELEASED = 1 };

enum { USES_ACORNS = 2 };                   // CAvatar::heldWeapon, the weapon in use

// What the squirrel form writes to a saved game.
struct SquirrelRecord {
    char unk_00[0xC];                       // left as it is
    F32 liftGoal;
    F32 liftNow;                            // 0x10
    F32 lift;
    F32 minDescentDrag;
    F32 glideDrag;
    F32 flapTimer;                          // 0x20
    S32 gliding;
    char unk_28[4];
    S32 wasOnGround;
    S32 unk_200;                            // 0x30
    char unk_34[0xC];
};
SIZE_CHECK(SquirrelRecord, 0x40);

extern "C" {
PathManager* GetPathManager() asm("GetPathMgr");
int FindTarget(CAvatar* avatar, const TypeId* type, int kind, GP(CActor)* out, float range, float angle, int attach, float height)
    asm("CAvatar__FindTarget");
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
      animalForm(avatar, &inputs),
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

// The A button jumps and glides. What the X button does depends on the place, see AvatarRoamSquirrel__UpdateUseAction.
void AvatarRoamSquirrel::Init()
{
    AvatarInputMap& map = inputs;
    map.handlers[INPUT_A][INPUT_PRESSED] = &on_180;
    map.handlers[INPUT_A][INPUT_RELEASED] = &on_170;
    map.handlers[INPUT_X][INPUT_RELEASED] = &on_1B0;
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
    minDescentDrag = body->Gravity / roam->MinSquirrelDescentSpeed;
    glideDrag = body->Gravity / roam->SquirrelGlideDescentSpeed;
}

extern "C" {
// Starts the attack, with an invisible weapon.
void AvatarRoamSquirrel__StartAttack(AvatarRoamSquirrel* self)
{
    CAvatar__StartAnimation(self->avatar, ANIM_ATTACK, 0, 0, 0, 1);
    self->gliding = 0;
    WeaponInventory__Add(&self->avatar->weapons.inventory, WEAPON_ATTACK);
    SelectWeapon(&self->avatar->weapons, WEAPON_ATTACK, 4);
    AvatarWeapons__Show(&self->avatar->weapons, 1);
    AvatarWeapons__SetCollisionEnabled(&self->avatar->weapons, 1);
}

// Ends the attack.
void AvatarRoamSquirrel__EndAttack(AvatarRoamSquirrel* self)
{
    AvatarWeapons__SetCollisionEnabled(&self->avatar->weapons, 0);
    CAvatar__StartAnimation(self->avatar, ANIM_STAND, 0, 0, 0, 1);
}

void fn_80160B14(AvatarRoamSquirrel* self) {}

// One flap: raises the lift by a step. From 0.7 of the greatest lift on, feathers fall off.
void AvatarRoamSquirrel__Flap(AvatarRoamSquirrel* self)
{
    if (self->gliding) {
        self->gliding = 0;
        self->flapTimer = 0.0f;
    }
    CActor__SetAnimScriptVarInt(self->avatar, "squirrelFlap", 1, 0);
    float lift = self->liftGoal;
    if (lift <= 0.0f) {
        self->liftGoal = self->mode->tuning.LiftTargetStep;
    } else {
        AvatarRoamTuning* tuning = &self->mode->tuning;
        float raised = lift + tuning->LiftTargetStep;
        self->liftGoal = raised;
        if (raised >= tuning->LiftTargetMax * 0.7f && !self->effect) {
            CAvatar* avatar = self->avatar;
            self->effect = (char*)ParticleEmitter__Create("FeatherTrail", &avatar->pos, &avatar->vel, 0, 0, 0, 0, 0, -1);
        }
    }
    if (self->liftGoal > self->mode->tuning.LiftTargetMax) self->liftGoal = self->mode->tuning.LiftTargetMax;
}

// The A button is released.
void AvatarRoamSquirrel__OnJumpReleased(AvatarRoamSquirrel* self) { self->flapTimer = self->mode->tuning.FlapTime; }

// The A button: jumps from the ground, or begins to glide in the air. The glide is an updraft without strength from the floor up,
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
        self->liftGoal = lift;
        self->liftNow = lift;
        self->lift = lift;
        self->flapTimer = tuning->FlapTime;
        CActor__SetAnimScriptVarInt(self->avatar, "squirrelFlap", 1, 0);
    } else {
        CAvatar__StartAnimation(avatar, ANIM_GLIDE, 0, 0, 0, 1);
        self->gliding = 1;
        F32 floor;
        self->avatar->floorHeight->Get(&floor);
        CAvatar* glider = self->avatar;
        CAvatar__SetUpdraft(glider, 0.0f, floor, 10000.0f, &glider->pos);
        CAvatar__UseGlideCamera(self->avatar, 1);
    }
}

// The X button at a path: climbs along it, without control by the player.
void AvatarRoamSquirrel__StartClimb(AvatarRoamSquirrel* self)
{
    self->onPath = 1;
    CAvatar__EnableControl(self->avatar, 0);
    CAvatar__StartAnimation(self->avatar, ANIM_CLIMB, 0, 0, 0, 1);
}

// The X button at a pile of acorns: turns to the target that the AI script of the pile gives and throws.
void AvatarRoamSquirrel__StartAcornThrow(AvatarRoamSquirrel* self)
{
    self->acornTarget.x = ScriptGetVariableFloat(self->acornPile->ts, TS_THREAD_AI, "acornTargetX");
    self->acornTarget.y = ScriptGetVariableFloat(self->acornPile->ts, TS_THREAD_AI, "acornTargetY");
    self->acornTarget.z = ScriptGetVariableFloat(self->acornPile->ts, TS_THREAD_AI, "acornTargetZ");
    self->throwing = 1;
    self->savedWeapon = self->avatar->heldWeapon;
    self->avatar->heldWeapon = USES_ACORNS;
    AvatarSetScriptVarFloat(self->avatar, "acornTargetX", self->acornTarget.x, 0);
    AvatarSetScriptVarFloat(self->avatar, "acornTargetY", self->acornTarget.y, 0);
    AvatarSetScriptVarFloat(self->avatar, "acornTargetZ", self->acornTarget.z, 0);
    CAvatar__StartAnimation(self->avatar, ANIM_THROW_ACORN, 0, 0, 0, 1);
    Vec3f target(self->acornTarget.x, self->acornTarget.y, self->acornTarget.z);
    float yaw = Yaw(target - self->avatar->pos);
    AvatarModeRoam* mode = self->mode;
    mode->yawMode = 0;
    mode->goalYaw = yaw;
    mode->goalYawRate = 0.5f;
    mode->yawTimeScale = 1.0f;
}

// The X button is released: ends the throw.
void AvatarRoamSquirrel__EndAcornThrow(AvatarRoamSquirrel* self)
{
    if (self->throwing) {
        self->throwing = 0;
        CAvatar__StartAnimation(self->avatar, ANIM_STAND, 1, 1, 0, 1);
        self->avatar->heldWeapon = self->savedWeapon;
    }
}
}

void AvatarRoamSquirrel::Begin()
{
    AvatarItemUse__Begin(&animalForm, "AnmlBoundSq");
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
    gliding = 0;
    AvatarRoamTuning__SetForm(&mode->tuning, &mode->tuning.Squirrel);
    AvatarRoamTuning__SetAir(&mode->tuning, &mode->tuning.SquirrelAir);
    avatar->squirrelMeter->Get(&liftGoal);
    float now = liftGoal;
    liftNow = now;
    onPath = 0;
    path = 0;
    lift = now;
    throwing = 0;
    if (mode->onGround) {
        wasOnGround = 1;
        CActor__SetAnimScriptVarInt(avatar, "squirrelFlap", 0, 0);
        flapTimer = 0.0f;
    } else {
        wasOnGround = 0;
        if (ControllerMap__IsHeld((ControllerMap*)CAvatar__GetControllerMap(avatar), 0, 0)) {
            flapTimer = 0.0f;
            CActor__SetAnimScriptVarInt(avatar, "squirrelFlap", 1, 0);
        } else {
            flapTimer = mode->tuning.FlapTime;
            CActor__SetAnimScriptVarInt(avatar, "squirrelFlap", 1, 0);
        }
    }
    CAvatar__SetInputMap(avatar, &inputs);
    CActor__SetAnimScriptVarInt(avatar, "underControl", 1, 0);
    CAvatar__StartAnimation(avatar, ANIM_STAND, 1, 1, 0, 1);
    {
        LazyValueBase* control = avatar->control;
        S32 on = 1;
        control->Set(&on);
    }
    CGameMgr__ShowHint(&gGame->hints, HINT_NONE, 0.0f, 0);
}

void AvatarRoamSquirrel::BeginStep(F32 dt)
{
    mode->fallDrag = 0.0f;
    AvatarModeRoam__BeginStep(mode);
    AvatarItemUse__BeginStep(&animalForm);
}

static inline Vec3f EndOf(Path* path) { return path->EvaluateAtDistance(CPath__GetLength(path)); }
// DebugDrawCurve is a method of BezierPath.
static inline void DrawCurve(Path* path) { ((BezierPath*)path)->DebugDrawCurve(0.25f); }

// Moves the avatar along the path, 3 units per second, or follows the lift in the air: liftGoal falls to
// LiftTargetMin after a flap, liftNow lags behind it, and lift is what the avatar uses, 0 to 1.
void AvatarRoamSquirrel::AfterSteps()
{
    float dt = gTime.dt;
    AvatarModeRoam__AfterSteps(mode);
    AvatarItemUse__AfterSteps(&animalForm, 1.0f);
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
    } else if ((S16)ts_GetCurrentScript(avatar->ts, TS_THREAD_ANIM) != ANIM_ATTACK) {
        if (mode->onGround == 0) {
            if (wasOnGround) {
                flapTimer = mode->tuning.FlapTime;
                wasOnGround = 0;
            } else {
                float smoothDt = gTime.smoothDt;
                flapTimer = 0.0f;
                if (avatar->Protagonist_v41()->y < 0.0f) {
                    if (AvatarInput__IsHeld(avatar->input, INPUT_A)) {
                        CActor__SetAnimScriptVarInt(avatar, "squirrelFlap", 1, 0);
                    } else {
                        CActor__SetAnimScriptVarInt(avatar, "squirrelFlap", 0, 0);
                        gliding = 0;
                    }
                }
                if (gliding == 0) {
                    AvatarRoamTuning* tuning = &mode->tuning;
                    liftGoal = (tuning->LiftTargetReleasedTau * liftGoal + smoothDt * tuning->LiftTargetMin) /
                            (tuning->LiftTargetReleasedTau + smoothDt);
                    liftNow = (liftNow * tuning->LiftTau + liftGoal * smoothDt) / (tuning->LiftTau + smoothDt);
                    if (liftNow < 0.0f) liftNow = 0.0f;
                    if (liftNow < 1.0f) lift = liftNow;
                    else lift = 1.0f;
                } else {
                    // The stick to the side chooses the frame.
                    CActor__SetFrameFraction(avatar, 0, -stickX * 0.5f + 0.5f);
                }
            }
        } else if (mode->landed) {
            wasOnGround = 1;
            {
                AvatarInputMap* map = &inputs;
                map->handlers[INPUT_A][INPUT_PRESSED] = &on_180;
            }
            liftGoal = mode->tuning.LiftTargetMin;
            liftNow = 0.0f;
            lift = 0.0f;
            CActor__SetAnimScriptVarInt(avatar, "squirrelFlap", 0, 0);
            flapTimer = 0.0f;
            CAvatar__UseGlideCamera(avatar, 0);
            if (gliding) gliding = 0;
        }
    }
    if (mode->onGround) CAvatar__UseGlideCamera(avatar, 0);
    if (liftGoal < mode->tuning.LiftTargetMax * 0.7f) {
        if (effect) {
            ParticleEmitter__Kill((U32)effect);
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
    AvatarItemUse__End(&animalForm);
    avatar->rightFootBone = footBones[1];
    avatar->leftFootBone = footBones[0];
    SetToes(mode, footBones[2], footBones[3]);
    if (avatar->heldWeapon == USES_ACORNS) avatar->heldWeapon = savedWeapon;
    SelectWeapon(&avatar->weapons, kWeaponNone, 1);
    mode->fallDrag = 0.0f;
    avatar->squirrelMeter->Set(&lift);
    AvatarUpdraft updraft;
    avatar->updraft->Get(&updraft);
    if (updraft.strength < 0.0f) CAvatar__UseGlideCamera(avatar, 0);
    if (gliding) gliding = 0;
    if (effect) {
        ParticleEmitter__Kill((U32)effect);
        effect = 0;
    }
}

extern "C" {
// The stick: at most SquirrelMaxFlapSpeed in the air while unk_1F8 is set, else SquirrelMaxGlideSpeed. Ignored during a throw.
void AvatarRoamSquirrel__OnStick(AvatarRoamSquirrel* self, float x, float y)
{
    if (self->throwing) return;
    AvatarModeRoam* mode = self->mode;
    if (mode->onGround) {
        AvatarRoamState__OnStick(self, x, y);
    } else if (self->gliding) {
        self->stickX = x;
        AvatarRoamState__SteerFromStick(self, x, y, mode->tuning.SquirrelMaxFlapSpeed);
    } else {
        AvatarRoamState__SteerFromStick(self, x, y, mode->tuning.SquirrelMaxGlideSpeed);
    }
}

// The meter is only ever stored, so any value is valid.
void AvatarRoamSquirrel__ComputeGlide(AvatarRoamSquirrel* self) { self->glide.valid = 1; }

// Looks for a path of the group "squirrel" less than 1 unit from the avatar. Returns 1, the path and the distance along it.
int AvatarRoamSquirrel__FindClimbPath(AvatarRoamSquirrel* self, GP(Path)* out, F32* time)
{
    if (PathManager__FindFirstPath(GetPathManager(), "squirrel")) {
        Path* path;
        {
            Vec3f pos = self->avatar->pos;
            PathManager* paths = GetPathManager();
            path = PathManager__FindNearestPath(paths, &pos, PathManager__GetGroupMask(GetPathManager(), "squirrel"));
        }
        if (path) {
            DrawCurve(path);
            Path__SetMeasureHeight(path, 1);
            *time = path->GetNearestDistance(self->avatar->pos);
            Vec3f place = path->EvaluateAtDistance(*time);
            DebugDraw__Point_801BDB48(place, 6, 0.2f);
            if (LenSq(place - self->avatar->pos) < 1.0f) {
                *out = path;
                return 1;
            }
        }
    }
    *out = 0;
    return 0;
}

// What the X button does here: throws acorns at a pile within 1.5 units, or climbs a path nearby. Shows the hint for it.
void AvatarRoamSquirrel__UpdateUseAction(AvatarRoamSquirrel* self)
{
    float seconds = 0.0f;
    int hint = HINT_NONE;
    if (FindTarget(self->avatar, kClass_Simple, ACTOR_ACORNPILE, &self->acornPile, 1.5f, Rad(360.0f), 0, 1.0f) && self->mode->onGround) {
        self->inputs.handlers[INPUT_X][INPUT_PRESSED] = &self->on_1A0;
        hint = HINT_ACORNS;
    } else if (!self->onPath && AvatarRoamSquirrel__FindClimbPath(self, &self->path, &self->pathTime) && self->mode->onGround) {
        self->inputs.handlers[INPUT_X][INPUT_PRESSED] = &self->on_190;
        hint = HINT_CLIMB;
    }
    if (hint) CGameMgr__ShowHint(&gGame->hints, hint, seconds, 0);
}
}

int AvatarRoamSquirrel::GetSaveSize() { return sizeof(SquirrelRecord); }

int AvatarRoamSquirrel::Save(void* data, int save)
{
    SquirrelRecord* record = (SquirrelRecord*)data;
    if (save) {
        record->liftGoal = liftGoal;
        record->liftNow = liftNow;
        record->lift = lift;
        record->minDescentDrag = minDescentDrag;
        record->glideDrag = glideDrag;
        record->flapTimer = flapTimer;
        record->gliding = gliding;
        record->wasOnGround = wasOnGround;
        record->unk_200 = unk_200;
    } else {
        Begin();
        liftGoal = record->liftGoal;
        liftNow = record->liftNow;
        lift = record->lift;
        minDescentDrag = record->minDescentDrag;
        glideDrag = record->glideDrag;
        flapTimer = record->flapTimer;
        gliding = record->gliding;
        wasOnGround = record->wasOnGround;
        unk_200 = record->unk_200;
    }
    return AvatarRoamSquirrel::GetSaveSize();
}
