// AvatarRoamBear, the bear form: pushes blocks, pushes notched trees over, shakes trees and slides down the ice along a path.
#include "game/functions.h"
#include "game/actor_types.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/events.h"
#include "game/floater.h"
#include "game/path.h"
#include "game/script.h"
#include "game/world.h"
#include "math/geom.h"

// Animations of the avatar.
enum {
    ANIM_ATTACK = 0x4500,
    ANIM_ICE_SLIDE = 0x4900,
    ANIM_PUSH = 0x5700
};

// Hints by number, with their texts.
enum {
    HINT_NONE = 0,
    HINT_PUSH = 18,                     // "Press @ to push"
    HINT_PUSH_TREE_OVER = 43,           // "Press @ to push tree over"
    HINT_SHAKE_TREE = 44                // "Press @ to shake tree"
};

extern "C" {
extern F32 lbl_80406F8C;                // 180 / pi
extern S32 lbl_80407070;                // CProtagonist::pushHint: 2, cannot be pushed
extern S32 lbl_80407084;                // result of Protagonist_v31: 0, no reaction

void SetScriptVar(CAvatar* avatar, const char* name, int value, int thread) asm("CActor__SetAnimScriptVarInt");
int FindNearby(CAvatar* avatar, const TypeId* type, int kind, GP(CActor)* found, float range, float angle, int attach, float height)
    asm("CAvatar__FindTarget");
int IsHeld(AvatarInput* input, int button) asm("AvatarInput__IsHeld");
int CurrentAnimation(ts_Actor* ts, int thread) asm("ts_GetCurrentScript");
void ShowHint(HintTable* hints, int hint, float seconds, int locked) asm("CGameMgr__ShowHint");
void SetRoamForm(AvatarRoamTuning* tuning, AvatarRoamForm* form) asm("AvatarRoamTuning__SetForm");
void SetAirTuning(AvatarRoamTuning* tuning, AvatarAirTuning* air) asm("AvatarRoamTuning__SetAir");
float SurfaceSpeed(AvatarRoamTuning* tuning, int surface, int onGround) asm("AvatarRoamTuning__GetMaxSpeed");
void BeginForm(AvatarItemUse* form, const char* boundary) asm("AvatarItemUse__Begin");
void UpdateForm(AvatarItemUse* form, float costScale) asm("AvatarItemUse__AfterSteps");
void EndForm(AvatarItemUse* form) asm("AvatarItemUse__End");
PathManager* GetPathManager() asm("GetPathMgr");
int FindPathGroup(PathManager* paths, const char* name) asm("PathManager__GetGroupMask");
int HasPathGroup(PathManager* paths, const char* name) asm("PathManager__FindFirstPath");
Path* FindNearestPath(PathManager* paths, Vec3f* pos, int group) asm("PathManager__FindNearestPath");
void Steer(AvatarRoamState* state, float x, float y, float speed) asm("AvatarRoamState__SteerFromStick");
}

extern template struct FunctorA<AvatarRoamBear>;
extern template struct FunctorB<AvatarRoamBear>;

static inline EventHandler* Handler(CActor* actor) { return (CSimple*)actor; }

AvatarRoamBear::AvatarRoamBear(CAvatar* avatar, AvatarModeRoam* mode)
    : AvatarRoamState(avatar, mode),
      animalForm(avatar, &inputs),
      onStick(this, &AvatarRoamBear::OnStick),
      onJump(this, &AvatarRoamBear::OnJump),
      onAttack(this, &AvatarRoamBear::OnAttack),
      onPushBlock(this, &AvatarRoamBear::OnPushBlock),
      onPushTreeOver(this, &AvatarRoamBear::OnPushTreeOver),
      onStartShakeTree(this, &AvatarRoamBear::OnStartShakeTree),
      onStopShakeTree(this, &AvatarRoamBear::OnStopShakeTree)
{
}

// Registers a setting of the avatar with its default and its range.
#define SETTING(name, value, lo, hi, flag) \
    AvatarConfig__RegisterFloatSetting(&avatar->tuning, &name, #name, value, lo, hi, flag)

void AvatarRoamBear::Init()
{
    AvatarInputMap& map = inputs;
    map.stick = &onStick;
    map.handlers[AVATAR_INPUT_B][AVATAR_INPUT_PRESSED] = &onAttack;
    map.handlers[AVATAR_INPUT_L_B][AVATAR_INPUT_PRESSED] = &onAttack;
    map.handlers[AVATAR_INPUT_X][AVATAR_INPUT_RELEASED] = &onStopShakeTree;
    SETTING(BearSlideSplinePull, 20.0f, 0.0f, 50.0f, 0);
    SETTING(BearSlideJoystickYEffect, 4.0f, 0.0f, 50.0f, 0);
    SETTING(BearSlideJoystickXEffect, 30.0f, 0.0f, 50.0f, 0);
}

void AvatarRoamBear::TuningChanged() {}

extern "C" {
// A: jumps, but not from a steep slope or the ice slide.
void AvatarRoamBear__Jump(AvatarRoamBear* self)
{
    if (self->mode->OnSteepGround()) return;
    AvatarModeRoam* mode = self->mode;
    if (mode->surface != (int)gWorld->surfaceIceSlide && mode->onGround)
        CAvatar__StartAnimation(self->avatar, AVATAR_ANIM_JUMP, 0, 0, 0, 1);
}

// X in front of a block: pushes it.
void AvatarRoamBear__PushBlock(AvatarRoamBear* self)
{
    AvatarModeRoam* mode = self->mode;
    if (mode->onGround && mode->goalSpeed > 0.01f) {
        CAvatar__StartAnimation(self->avatar, ANIM_PUSH, 0, 0, 0, 1);
        self->pushing = 1;
    }
}

// X in front of a notched tree: pushes it over.
void AvatarRoamBear__PushTreeOver(AvatarRoamBear* self)
{
    if (self->mode->onGround) {
        CAvatar__StartAnimation(self->avatar, ANIM_PUSH, 0, 1, 0, 1);
        CActor* tree = self->tree;
        self->pushingTree = 1;
        CEventDispatcher__Send((char*)&gEvents, EVENT_TO_ACTORS | EVENT_GO, 0, self, Handler(tree));
        self->pushedTree = self->tree;
    }
}

// X in front of a tree: shakes it until the button is released.
void AvatarRoamBear__StartShakeTree(AvatarRoamBear* self)
{
    if (self->mode->onGround) {
        CAvatar__StartAnimation(self->avatar, ANIM_PUSH, 0, 1, 0, 1);
        CActor* tree = self->tree;
        self->shakingTree = 1;
        CEventDispatcher__Send((char*)&gEvents, EVENT_TO_ACTORS | EVENT_GO, 0, self, Handler(tree));
    }
}

// X released.
void AvatarRoamBear__StopShakeTree(AvatarRoamBear* self)
{
    if (self->shakingTree) {
        CActor* tree = self->tree;
        self->shakingTree = 0;
        CEventDispatcher__Send((char*)&gEvents, EVENT_TO_ACTORS | EVENT_STOP, 0, self, Handler(tree));
    }
}
}

// The bones of the feet are looked up again, because the model is another one. End puts the old ones back.
void AvatarRoamBear::Begin()
{
    BeginForm(&animalForm, "AnmlBoundBe");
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
    SetRoamForm(&mode->tuning, &mode->tuning.Bear);
    SetAirTuning(&mode->tuning, &mode->tuning.bearAir);
    AvatarInputMap* map = &inputs;
    map->handlers[AVATAR_INPUT_A][AVATAR_INPUT_PRESSED] = &onJump;
    CAvatar__SetInputMap(avatar, map);
    SetScriptVar(avatar, "underControl", 1, 0);
    CAvatar__StartAnimation(avatar, AVATAR_ANIM_STAND, 1, 1, 0, 1);
    {
        LazyValueBase* control = avatar->control;
        S32 on = 1;
        control->Set(&on);
    }
    ShowHint(&gGame->hints, HINT_NONE, 0.0f, 0);
    pushing = 0;
    pushingTree = 0;
    shakingTree = 0;
    block = 0;
    tree = 0;
    pushedTree = 0;
    AvatarRoamBear__ClearGroundNormals(this);
}

void AvatarRoamBear::BeginStep(F32 dt)
{
    AvatarModeRoam__BeginStep(mode);
    AvatarModeRoam* roam = mode;
    stepOnGround = roam->onGround;
    stepSurface = roam->surface;
}

void AvatarRoamBear::Think()
{
    AvatarModeRoam* roam = mode;
    if (roam->onGround && roam->surface == (int)gWorld->surfaceIceSlide)
        CAvatar__StartAnimation(avatar, ANIM_ICE_SLIDE, 0, 0, 0, 1);
    AvatarModeRoam__UpdateScriptLimits(mode);
}

// Collects the normal of the ground. From the second step on the ice slide on, the body leans with the slope.
void AvatarRoamBear::EndStep(F32 dt)
{
    AvatarModeRoam__EndStep(mode, dt);
    S32 onGround = mode->onGround;
    if (onGround) {
        RayHit hit;
        avatar->groundHit->Get(&hit);
        AvatarRoamBear__AddGroundNormal(this, &hit.normal);
        if (mode->surface == (int)gWorld->surfaceIceSlide && wasOnGround) AvatarRoamBear__AlignToGround(this, dt);
    } else {
        AvatarRoamBear__ClearGroundNormals(this);
    }
    wasOnGround = onGround;
}

// While the avatar still wears the bear form: pushes the block in front of it as long as X is held and the avatar walks. The
// moves at a tree end with their animation.
void AvatarRoamBear::AfterSteps()
{
    AvatarModeRoam__AfterSteps(mode);
    UpdateForm(&animalForm, 1.0f);
    if (avatar->inventory->guise == AVATAR_ITEM_BEAR) {
        AvatarRoamBear__FindPushTarget(this);
        GP(CActor) near;
        if (mode->onGround && IsHeld(avatar->input, AVATAR_INPUT_X) && mode->goalSpeed > 0.01f &&
            FindNearby(avatar, kClass_Mover, ACTOR_PUSHABLE_BLOCK, &near, 2.5f, Rad(90.0f), 0, 1.0f) &&
            near == block && mode->ground != near)
            pushing = 1;
        else
            pushing = 0;
        SetScriptVar(avatar, "isPushing", pushing || shakingTree, 0);
        if (pushingTree && (S16)CurrentAnimation(avatar->ts, TS_THREAD_ANIM) != ANIM_PUSH) pushingTree = 0;
        if (shakingTree && (S16)CurrentAnimation(avatar->ts, TS_THREAD_ANIM) != ANIM_PUSH) shakingTree = 0;
        if (pushing) CAvatar__StartAnimation(avatar, ANIM_PUSH, 0, 0, 0, 1);
    }
}

void AvatarRoamBear::End()
{
    EndForm(&animalForm);
    avatar->rightFootBone = footBones[1];
    avatar->leftFootBone = footBones[0];
    U8 left = footBones[2];
    U8 right = footBones[3];
    AvatarModeRoam* roam = mode;
    roam->toesLeftBone = left;
    roam->toesRightBone = right;
}

extern "C" {
// The stick (x, y). On the ice slide the avatar follows the nearest path of the group "bear": BearSlideSplinePull is its
// speed along the path, the stick adds to it. While it pushes a block it faces the block, at a tree it stands still.
void AvatarRoamBear__Stick(AvatarRoamBear* self, float x, float y)
{
    float speed = SurfaceSpeed(&self->mode->tuning, self->mode->surface, self->mode->onGround);
    if (self->pushingTree || self->shakingTree) {
        speed = 0.0f;
        x = 0.0f;
        y = 0.0f;
    }
    if (self->mode->onGround && self->mode->surface == (int)gWorld->surfaceIceSlide) {
        if (HasPathGroup(GetPathManager(), "bear")) {
            Path* path;
            {
                Vec3f pos = self->avatar->CActor::pos;
                PathManager* paths = GetPathManager();
                path = FindNearestPath(paths, &pos, FindPathGroup(GetPathManager(), "bear"));
            }
            if (path) {
                Path__SetMeasureHeight(path, 1);
                float distance = path->GetNearestDistance(self->avatar->CActor::pos);
                Vec3f at = path->EvaluateAtDistance(distance);
                Vec3f along = path->GetTangentAtDistance(distance);
                SetY(along, 0.0f);
                NormFast(along);
                float pathYaw = WrapPi(Yaw(along));
                y = y * self->BearSlideJoystickYEffect + self->BearSlideSplinePull;
                x *= self->BearSlideJoystickXEffect;
                Vec3f move(x, 0.0f, y);
                Vec3f n = move;
                NormFast(n);
                float turn = Avatar__GetInputAngleRadians(n.x, n.z);
                float length = move.Length();
                float s = sinf(turn);
                float c = cosf(turn);
                Vec3f direction(s, 0.0f, c);    // not used
                float yaw = pathYaw + turn;
                self->mode->SetSpeed(AVATAR_SPEED_WORLD, length, yaw);
                self->mode->SetYaw(AVATAR_YAW_SPRING, yaw, 0.0f, 1.0f);
            }
        }
    } else {
        Steer(self, x, y, speed);
    }
    if (self->pushing) {
        Vec3f d;
        d = self->block->pos - self->avatar->CActor::pos;
        float yaw = WrapPi(Yaw(d));
        self->mode->SetYaw(AVATAR_YAW_SPRING, yaw, 0.0f, 1.0f);
    }
}

// Looks for something to push and installs the handler of X for it, with a hint: a block that the avatar does not
// stand on, a notched tree that it faces from the right side (within 22 degrees), or a tree to shake.
void AvatarRoamBear__FindPushTarget(AvatarRoamBear* self)
{
    int hint = HINT_NONE;
    float seconds = 0.0f;
    if (FindNearby(self->avatar, kClass_Mover, ACTOR_PUSHABLE_BLOCK, &self->block, 2.5f, Rad(90.0f), 0, 1.4f) &&
        self->mode->onGround && !self->pushing && self->mode->ground != self->block) {
        hint = HINT_PUSH;
        self->inputs.handlers[AVATAR_INPUT_X][AVATAR_INPUT_PRESSED] = &self->onPushBlock;
    } else if (FindNearby(self->avatar, kClass_Simple, ACTOR_NOTCHEDTREE, &self->tree, 3.0f, Rad(45.0f), 0, 1.5f) &&
               !self->pushingTree && self->pushedTree != self->tree && self->mode->onGround) {
        Vec3f forward = self->tree->rot.Fwd();
        Vec3f d = self->tree->Pos() - self->avatar->Pos();
        SetY(d, 0.0f);
        NormFast(d);
        if (Dot(d, forward) > cosf(Rad(22.0f))) {
            hint = HINT_PUSH_TREE_OVER;
            self->inputs.handlers[AVATAR_INPUT_X][AVATAR_INPUT_PRESSED] = &self->onPushTreeOver;
        }
    } else if (FindNearby(self->avatar, kClass_Simple, ACTOR_SHAKETREE, &self->tree, 2.0f, Rad(45.0f), 0, 1.5f) &&
               !self->shakingTree && self->mode->onGround) {
        hint = HINT_SHAKE_TREE;
        self->inputs.handlers[AVATAR_INPUT_X][AVATAR_INPUT_PRESSED] = &self->onStartShakeTree;
    }
    if (hint) ShowHint(&gGame->hints, hint, seconds, 0);
}

// B: attacks.
void AvatarRoamBear__Attack(AvatarRoamBear* self)
{
    S16 animation = CurrentAnimation(self->avatar->ts, TS_THREAD_ANIM);
    if (self->mode->onGround) {
        if (animation != ANIM_ATTACK) CAvatar__StartAnimation(self->avatar, ANIM_ATTACK, 0, 1, 0, 1);
        SetScriptVar(self->avatar, "rattleSwingRequest", 1, 0);
    }
}
}

// Contact with a block while the avatar pushes: lets the block be displaced. A mistake of the original: the test of the class
// is inverted, blocks are movers, so this returns 0 for all of them.
int AvatarRoamBear::AvatarState_v15(CActor* other, Contact* contact, U32* mine, U32* theirs)
{
    if (IsType(other, kClass_Mover)) return 0;
    CMover* block = (CMover*)other;
    if (block->actorType == ACTOR_PUSHABLE_BLOCK && pushing) {
        if (block->pushedHint != lbl_80407070) {
            block->playerDisplace = 1;
            block->planeFitAlwaysVertical = 1;
            *mine = block->Protagonist_v31(avatar, contact, 0);
            block->playerDisplace = 0;
            *theirs = AvatarState_v16(other, contact, 1);
        } else {
            *mine = lbl_80407084;
            *theirs = AvatarState_v16(other, contact, 0);
        }
        return 1;
    }
    return 0;
}

int AvatarRoamBear::AvatarState_v16(CActor* other, Contact* contact, int arg)
{
    return AvatarRoamState::AvatarState_v16(other, contact, arg);
}

extern "C" {
// Turns the body to the slope of the ground: pitch and roll are the angles of the mean normal to the heading and to the
// direction at a right angle to it.
void AvatarRoamBear__AlignToGround(AvatarRoamBear* self, float dt)
{
    Vec3f v;
    Vec3f origin;
    Vec3f point;
    Vec3f normal;
    ZeroVec(normal);
    for (U32 i = 0; i < self->numNormals; i++) normal += self->normals[i];
    normal *= 1.0f / (float)self->numNormals;
    ZeroVec(origin);
    float heading = self->avatar->yaw * lbl_80406F8C;
    MathUtil__OffsetPointXZByAngle(heading, 1.0f, &origin, &point);
    SetY(point, 0.0f);
    v.Set(point.x, point.y, point.z);
    float pitch = 90.0f - ACos(Dot(normal, v)) * lbl_80406F8C;
    MathUtil__OffsetPointXZByAngle(heading + 90.0f, 1.0f, &origin, &point);
    SetY(point, 0.0f);
    v.Set(point.x, point.y, point.z);
    float roll = ACos(Dot(normal, v)) * lbl_80406F8C - 90.0f;
    v.Set(Rad(pitch), self->avatar->yaw, Rad(roll));
    self->avatar->rot.SetEuler(v);
}

// Adds a ground normal to the ring of the last six.
void AvatarRoamBear__AddGroundNormal(AvatarRoamBear* self, const Vec3f* normal)
{
    U32 i = self->nextNormal;
    self->normals[i] = *normal;
    i++;
    self->nextNormal = i;
    if (i > 5) self->nextNormal = 0;
    if (self->numNormals++ > 5) self->numNormals = 6;
}

// Forgets the ground normals.
void AvatarRoamBear__ClearGroundNormals(AvatarRoamBear* self)
{
    self->nextNormal = 0;
    self->numNormals = 0;
}
}

int AvatarRoamBear::GetSaveSize() { return 16; }

// Only two values are written, although the size is that of four.
int AvatarRoamBear::Save(void* data, int save)
{
    Vec2f* values = (Vec2f*)data;
    if (save) {
        values->x = unk_190;
        values->y = unk_194;
    } else {
        Begin();
        unk_190 = values->x;
        unk_194 = values->y;
    }
    return AvatarRoamBear::GetSaveSize();
}
