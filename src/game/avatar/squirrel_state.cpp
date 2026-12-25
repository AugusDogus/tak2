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
#include "game/inline/avatar_helpers.h"

// Animations of the avatar.
enum {
    ANIM_JUMP_SquirrelState = 0x300,
    ANIM_THROW_ACORN = 0x400,
    ANIM_ATTACK_SquirrelState = 0x1B00,
    ANIM_CLIMB_SquirrelState = 0x5800
};

enum { WEAPON_ATTACK = 0x34 };               // hit area of the attack, its model is null.dbl

// Hints by number.
enum {
    HINT_CLIMB = 19,                        // "Press @ to climb"
    HINT_ACORNS = 45                        // "Press @ to perform acorn frenzy"
};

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

// The avatar stands, and the ground is too steep.
static inline int OnSteepGround_SquirrelState(AvatarModeRoam* mode)
{
    int steep = 0;
    if (mode->onGround && mode->steep) steep = 1;
    return steep;
}

AvatarRoamSquirrel::AvatarRoamSquirrel(CAvatar* avatar, AvatarModeRoam* mode)
    : AvatarRoamState(avatar, mode),
      animalForm(avatar, &inputs),
      onStick(this, &AvatarRoamSquirrel::OnStick),
      onUnusedHandler(this, &AvatarRoamSquirrel::UnusedHandler),
      onStartAttack(this, &AvatarRoamSquirrel::StartAttack),
      onEndAttack(this, &AvatarRoamSquirrel::EndAttack),
      onFlap(this, &AvatarRoamSquirrel::Flap),
      onJumpReleased(this, &AvatarRoamSquirrel::OnJumpReleased),
      onJumpPressed(this, &AvatarRoamSquirrel::OnJumpPressed),
      onStartClimb(this, &AvatarRoamSquirrel::StartClimb),
      onStartAcornThrow(this, &AvatarRoamSquirrel::StartAcornThrow),
      onEndAcornThrow(this, &AvatarRoamSquirrel::EndAcornThrow)
{
}

// The A button jumps and glides. No button has the handlers onFlap, onStartAttack and onEndAttack. What the X button does depends on the place, see AvatarRoamSquirrel__UpdateUseAction.
void AvatarRoamSquirrel::Init()
{
    AvatarInputMap& map = inputs;
    map.handlers[AVATAR_INPUT_A][AVATAR_INPUT_PRESSED] = &onJumpPressed;
    map.handlers[AVATAR_INPUT_A][AVATAR_INPUT_RELEASED] = &onJumpReleased;
    map.handlers[AVATAR_INPUT_X][AVATAR_INPUT_RELEASED] = &onEndAcornThrow;
    map.stick = &onStick;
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

// Starts the attack, with an invisible weapon.
void AvatarRoamSquirrel::StartAttack()
{
    CAvatar__StartAnimation(avatar, ANIM_ATTACK_SquirrelState, 0, 0, 0, 1);
    gliding = 0;
    WeaponInventory__Add(&avatar->weapons.inventory, WEAPON_ATTACK);
    SelectWeapon(&avatar->weapons, WEAPON_ATTACK, 4);
    AvatarWeapons__Show(&avatar->weapons, 1);
    AvatarWeapons__SetCollisionEnabled(&avatar->weapons, 1);
}

// Ends the attack.
void AvatarRoamSquirrel::EndAttack()
{
    AvatarWeapons__SetCollisionEnabled(&avatar->weapons, 0);
    CAvatar__StartAnimation(avatar, ANIM_STAND, 0, 0, 0, 1);
}

void AvatarRoamSquirrel::UnusedHandler() {}

// One flap: raises the lift by a step. From 0.7 of the greatest lift on, feathers fall off.
void AvatarRoamSquirrel::Flap()
{
    if (gliding) {
        gliding = 0;
        flapTimer = 0.0f;
    }
    CActor__SetAnimScriptVarInt(this->avatar, "squirrelFlap", 1, 0);
    float lift = liftGoal;
    if (lift <= 0.0f) {
        liftGoal = mode->tuning.LiftTargetStep;
    } else {
        AvatarRoamTuning* tuning = &mode->tuning;
        float raised = lift + tuning->LiftTargetStep;
        liftGoal = raised;
        if (raised >= tuning->LiftTargetMax * 0.7f && !effect) {
            CAvatar* avatar = this->avatar;
            effect = ParticleEmitter__Create("FeatherTrail", &avatar->pos, &avatar->vel, 0, 0, 0, 0, 0, -1);
        }
    }
    if (liftGoal > mode->tuning.LiftTargetMax) liftGoal = mode->tuning.LiftTargetMax;
}

// The A button is released.
void AvatarRoamSquirrel::OnJumpReleased() { flapTimer = mode->tuning.FlapTime; }

// The A button: jumps from the ground, or begins to glide in the air. The glide is an updraft without strength from the floor up,
// which switches to the updraft mode.
void AvatarRoamSquirrel::OnJumpPressed()
{
    if (OnSteepGround_SquirrelState(mode)) return;
    CAvatar* avatar = this->avatar;
    if (avatar->inventory->guise != AVATAR_ITEM_SQUIRREL) return;
    if (mode->onGround) {
        CAvatar__StartAnimation(avatar, ANIM_JUMP_SquirrelState, 0, 0, 0, 1);
        AvatarRoamTuning* tuning = &mode->tuning;
        float lift = tuning->LiftTargetMax;
        liftGoal = lift;
        liftNow = lift;
        this->lift = lift;
        flapTimer = tuning->FlapTime;
        CActor__SetAnimScriptVarInt(this->avatar, "squirrelFlap", 1, 0);
    } else {
        CAvatar__StartAnimation(avatar, ANIM_GLIDE, 0, 0, 0, 1);
        gliding = 1;
        F32 floor;
        this->avatar->floorHeight->Get(&floor);
        CAvatar* glider = this->avatar;
        CAvatar__SetUpdraft(glider, 0.0f, floor, 10000.0f, &glider->pos);
        CAvatar__UseGlideCamera(this->avatar, 1);
    }
}

// The X button at a path: climbs along it, without control by the player.
void AvatarRoamSquirrel::StartClimb()
{
    onPath = 1;
    CAvatar__EnableControl(avatar, 0);
    CAvatar__StartAnimation(avatar, ANIM_CLIMB_SquirrelState, 0, 0, 0, 1);
}

// The X button at a pile of acorns: turns to the target that the AI script of the pile gives and throws.
void AvatarRoamSquirrel::StartAcornThrow()
{
    acornTarget.x = ScriptGetVariableFloat(acornPile->ts, TS_THREAD_AI, "acornTargetX");
    acornTarget.y = ScriptGetVariableFloat(acornPile->ts, TS_THREAD_AI, "acornTargetY");
    acornTarget.z = ScriptGetVariableFloat(acornPile->ts, TS_THREAD_AI, "acornTargetZ");
    throwing = 1;
    savedWeapon = avatar->heldWeapon;
    avatar->heldWeapon = AVATAR_HOLDS_ACORNS;
    AvatarSetScriptVarFloat(avatar, "acornTargetX", acornTarget.x, 0);
    AvatarSetScriptVarFloat(avatar, "acornTargetY", acornTarget.y, 0);
    AvatarSetScriptVarFloat(avatar, "acornTargetZ", acornTarget.z, 0);
    CAvatar__StartAnimation(avatar, ANIM_THROW_ACORN, 0, 0, 0, 1);
    Vec3f target(acornTarget.x, acornTarget.y, acornTarget.z);
    float yaw = Yaw(target - avatar->pos);
    AvatarModeRoam* mode = this->mode;
    mode->yawMode = 0;
    mode->goalYaw = yaw;
    mode->goalYawRate = 0.5f;
    mode->yawTimeScale = 1.0f;
}

// The X button is released: ends the throw.
void AvatarRoamSquirrel::EndAcornThrow()
{
    if (throwing) {
        throwing = 0;
        CAvatar__StartAnimation(avatar, ANIM_STAND, 1, 1, 0, 1);
        avatar->heldWeapon = savedWeapon;
    }
}

void AvatarRoamSquirrel::Begin()
{
    AvatarAnimalForm__Begin(&animalForm, "AnmlBoundSq");
    CAvatar* owner = avatar;
    savedFootBones[1] = owner->rightFootBone;
    savedFootBones[0] = owner->leftFootBone;
    CActor__FindBoneId(owner, "footLeft", &owner->leftFootBone);
    CActor__FindBoneId(avatar, "footRight", &avatar->rightFootBone);
    AvatarModeRoam* roam = mode;
    CAvatar* feet = avatar;
    savedFootBones[2] = roam->toesLeftBone;
    savedFootBones[3] = roam->toesRightBone;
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
    HintTable__Show(&gGame->hints, HINT_NONE, 0.0f, 0);
}

void AvatarRoamSquirrel::BeginStep()
{
    mode->fallDrag = 0.0f;
    AvatarModeRoam__BeginStep(mode);
    AvatarAnimalForm__BeginStep(&animalForm);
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
    AvatarAnimalForm__AfterSteps(&animalForm, 1.0f);
    AvatarRoamSquirrel__UpdateUseAction(this);
    if (onPath) {
        DrawCurve(path);
        pathDistance += dt * 3.0f;
        if (pathDistance > CPath__GetLength(path)) {
            onPath = 0;
            mode->onGround = 0;
            Vec3f end = EndOf(path);
            ZeroVec(avatar->vel);
            avatar->pos = end;
            mode->groundPos = end;
            avatar->OnMoved();
            CAvatar__EnableControl(avatar, 1);
            CAvatar__StartAnimation(avatar, ANIM_STAND, 0, 0, 0, 1);
        } else {
            mode->onGround = 0;
            Vec3f place = path->EvaluateAtDistance(pathDistance);
            {
                Vec3f d = place - avatar->pos;
                avatar->vel = d;
            }
            avatar->pos = place;
            mode->groundPos = place;
            Vec3f direction = path->GetTangentAtDistance(pathDistance);
            Matrix3__FromUnitDirection(&avatar->rot, &direction, 2, 1, 1);
            avatar->OnMoved();
        }
    } else if ((S16)ts_GetCurrentScript(avatar->ts, TS_THREAD_ANIM) != ANIM_ATTACK_SquirrelState) {
        if (mode->onGround == 0) {
            if (wasOnGround) {
                flapTimer = mode->tuning.FlapTime;
                wasOnGround = 0;
            } else {
                float smoothDt = gTime.smoothDt;
                flapTimer = 0.0f;
                if (avatar->GetVelocity()->y < 0.0f) {
                    if (AvatarInput__IsHeld(avatar->input, AVATAR_INPUT_A)) {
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
                map->handlers[AVATAR_INPUT_A][AVATAR_INPUT_PRESSED] = &onJumpPressed;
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
            ParticleEmitter__Kill(effect);
            effect = 0;
        }
    }
}

// The lift is kept for the next state. The camera goes back to its normal distance if there is no updraft.
void AvatarRoamSquirrel::End()
{
    AvatarAnimalForm__End(&animalForm);
    avatar->rightFootBone = savedFootBones[1];
    avatar->leftFootBone = savedFootBones[0];
    SetToes(mode, savedFootBones[2], savedFootBones[3]);
    if (avatar->heldWeapon == AVATAR_HOLDS_ACORNS) avatar->heldWeapon = savedWeapon;
    SelectWeapon(&avatar->weapons, kWeaponNone, 1);
    mode->fallDrag = 0.0f;
    avatar->squirrelMeter->Set(&lift);
    AvatarUpdraft updraft;
    avatar->updraft->Get(&updraft);
    if (updraft.strength < 0.0f) CAvatar__UseGlideCamera(avatar, 0);
    if (gliding) gliding = 0;
    if (effect) {
        ParticleEmitter__Kill(effect);
        effect = 0;
    }
}

// The stick: at most SquirrelMaxFlapSpeed in the air while the squirrel glides, else SquirrelMaxGlideSpeed. Ignored during a throw.
void AvatarRoamSquirrel::OnStick(float x, float y)
{
    if (throwing) return;
    AvatarModeRoam* mode = this->mode;
    if (mode->onGround) {
        AvatarRoamState::OnStick(x, y);
    } else if (gliding) {
        stickX = x;
        AvatarRoamState__SteerFromStick(this, x, y, mode->tuning.SquirrelMaxFlapSpeed);
    } else {
        AvatarRoamState__SteerFromStick(this, x, y, mode->tuning.SquirrelMaxGlideSpeed);
    }
}

// The meter is only ever stored, so any value is valid.
void AvatarRoamSquirrel::ComputeGlide() { glide.valid = 1; }

// Looks for a path of the group "squirrel" less than 1 unit from the avatar. Returns 1, the path and the distance along it.
int AvatarRoamSquirrel__FindClimbPath(AvatarRoamSquirrel* self, GP(Path)* out, F32* distance)
{
    if (PathManager__FindFirstPath(GetPathMgr(), "squirrel")) {
        Path* path = PathManager__FindNearestPath(GetPathMgr(), self->avatar->pos, PathManager__GetGroupMask(GetPathMgr(), "squirrel"));
        if (path) {
            DrawCurve(path);
            Path__SetMeasureHeight(path, 1);
            *distance = path->GetNearestDistance(self->avatar->pos);
            Vec3f place = path->EvaluateAtDistance(*distance);
            DebugDraw__Point(place, 6, 0.2f);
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
    if (CAvatar__FindTarget(self->avatar, kClass_Simple, ACTOR_ACORNPILE, &self->acornPile, 1.5f, Rad(360.0f), 0, 1.0f) && self->mode->onGround) {
        self->inputs.handlers[AVATAR_INPUT_X][AVATAR_INPUT_PRESSED] = &self->onStartAcornThrow;
        hint = HINT_ACORNS;
    } else if (!self->onPath && AvatarRoamSquirrel__FindClimbPath(self, &self->path, &self->pathDistance) && self->mode->onGround) {
        self->inputs.handlers[AVATAR_INPUT_X][AVATAR_INPUT_PRESSED] = &self->onStartClimb;
        hint = HINT_CLIMB;
    }
    if (hint) HintTable__Show(&gGame->hints, hint, seconds, 0);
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
