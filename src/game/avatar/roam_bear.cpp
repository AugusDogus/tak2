// AvatarRoamBear, the bear form: pushes blocks, pushes notched trees over, shakes trees and slides down the ice along a path.
#define OWNS_8015810C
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

// Inputs of AvatarInputMap, by the keys of the default mapping, and the columns of its handlers.
enum { INPUT_B = 0, INPUT_L_B = 1, INPUT_A = 4, INPUT_X = 5 };
enum { PRESSED = 0, RELEASED = 1 };

// Script ids of the avatar.
enum {
    SCRIPT_STAND = 0x100,
    SCRIPT_JUMP = 0x300,
    SCRIPT_RATTLE = 0x4500,
    SCRIPT_ICE_SLIDE = 0x4900,
    SCRIPT_PUSH = 0x5700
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

void SetInputMap(CAvatar* avatar, AvatarInputMap* inputs) asm("CAvatar__SetInputMap");
void SetScriptVar(CAvatar* avatar, const char* name, int value, int thread) asm("CActor__SetAnimScriptVarInt");
int FindBone(CAvatar* avatar, const char* name, U8* bone) asm("CActor__GetBoneMatrix");
int FindNearby(CAvatar* avatar, const TypeId* type, int kind, GP(CActor)* found, float range, float angle, int attach, float height)
    asm("CAvatar__FindTarget");
int IsHeld(AvatarInput* input, int button) asm("AvatarInput__IsHeld");
int CurrentScript(ts_Actor* ts, int thread) asm("ts_GetCurrentScript");
void ShowHint(HintTable* hints, int hint, float seconds, int locked) asm("CGameMgr__ShowHint");
void SetRoamForm(AvatarRoamTuning* tuning, AvatarRoamForm* form) asm("AvatarRoamTuning__SetForm");
void SetAirTuning(AvatarRoamTuning* tuning, AvatarAirTuning* air) asm("AvatarRoamTuning__SetAir");
float SurfaceSpeed(AvatarRoamTuning* tuning, int surface, int onGround) asm("AvatarRoamTuning__GetMaxSpeed");
void BeginRoamStep(AvatarModeRoam* mode) asm("AvatarModeRoam__BeginStep");
void AfterRoamSteps(AvatarModeRoam* mode) asm("AvatarModeRoam__AfterSteps");
void EndRoamStep(AvatarModeRoam* mode) asm("AvatarModeRoam__EndStep");
void SetItemPath(AvatarItemUse* item, const char* path) asm("AvatarItemUse__Begin");
void UpdateItem(AvatarItemUse* item, float rate) asm("AvatarItemUse__AfterSteps");
void EndItem(AvatarItemUse* item) asm("AvatarItemUse__End");
PathManager* GetPathManager() asm("GetPathMgr");
int FindPathGroup(PathManager* paths, const char* name) asm("PathManager__GetGroupMask");
int HasPathGroup(PathManager* paths, const char* name) asm("PathManager__FindFirstPath");
Path* FindNearestPath(PathManager* paths, Vec3f* pos, int group) asm("PathManager__FindNearestPath");
void SetMeasureHeight(Path* path, int on) asm("Path__SetMeasureHeight");
void Steer(AvatarRoamState* state, float x, float y, float speed) asm("AvatarRoamState__SteerFromStick");

void AvatarRoamBear__FindPushTarget(AvatarRoamBear* self);
void AvatarRoamBear__AlignToGround(AvatarRoamBear* self, float dt);
void AvatarRoamBear__AddGroundNormal(AvatarRoamBear* self, const Vec3f* normal);
void AvatarRoamBear__ClearGroundNormals(AvatarRoamBear* self);
}

extern template struct FunctorA<AvatarRoamBear>;
extern template struct FunctorB<AvatarRoamBear>;

static inline bool OnSteepGround(const AvatarModeRoam* mode)
{
    bool steep = false;
    if (mode->onGround && mode->steep) steep = true;
    return steep;
}
static inline EventHandler* Handler(CActor* actor) { return (CSimple*)actor; }
static inline void SetFacing(AvatarModeRoam* mode, float yaw, float rate, float scale)
{
    mode->yawMode = 0;
    mode->goalYaw = yaw;
    mode->unk_27F0 = rate;
    mode->unk_27E8 = scale;
}
static inline void SetMove(AvatarModeRoam* mode, float speed, float heading)
{
    mode->speedMode = 1;
    mode->goalSpeed = speed;
    mode->unk_27FC = heading;
}

AvatarRoamBear::AvatarRoamBear(CAvatar* avatar, AvatarModeRoam* mode)
    : AvatarRoamState(avatar, mode),
      item(avatar, &inputs),
      on_120(this, &AvatarRoamBear::On_80159954),
      on_130(this, &AvatarRoamBear::On_801591CC),
      on_140(this, &AvatarRoamBear::On_8015A27C),
      on_150(this, &AvatarRoamBear::On_80159254),
      on_160(this, &AvatarRoamBear::On_801592C8),
      on_170(this, &AvatarRoamBear::On_8015935C),
      on_180(this, &AvatarRoamBear::On_801593E8)
{
}

// Registers a setting of the avatar with its default and its range.
#define SETTING(name, value, lo, hi, flag) \
    AvatarConfig__RegisterFloatSetting((char*)&avatar->tuning, (char*)&name, #name, value, lo, hi, flag)

void AvatarRoamBear::Init()
{
    AvatarInputMap& map = inputs;
    map.stick = &on_120;
    map.handlers[INPUT_B][PRESSED] = &on_140;
    map.handlers[INPUT_L_B][PRESSED] = &on_140;
    map.handlers[INPUT_X][RELEASED] = &on_180;
    SETTING(BearSlideSplinePull, 20.0f, 0.0f, 50.0f, 0);
    SETTING(BearSlideJoystickYEffect, 4.0f, 0.0f, 50.0f, 0);
    SETTING(BearSlideJoystickXEffect, 30.0f, 0.0f, 50.0f, 0);
}

void AvatarRoamBear::TuningChanged() {}

extern "C" {
// Input A: jumps, but not from a steep slope or the ice slide.
void AvatarRoamBear__Jump(AvatarRoamBear* self)
{
    if (OnSteepGround(self->mode)) return;
    AvatarModeRoam* mode = self->mode;
    if (mode->surface != (int)gWorld->surfaceIceSlide && mode->onGround)
        CAvatar__StartAnimation(self->avatar, SCRIPT_JUMP, 0, 0, 0, 1);
}

// Input X in front of a block: pushes it.
void AvatarRoamBear__PushBlock(AvatarRoamBear* self)
{
    AvatarModeRoam* mode = self->mode;
    if (mode->onGround && mode->goalSpeed > 0.01f) {
        CAvatar__StartAnimation(self->avatar, SCRIPT_PUSH, 0, 0, 0, 1);
        self->canPush = 1;
    }
}

// Input X in front of a notched tree: pushes it over.
void AvatarRoamBear__PushTreeOver(AvatarRoamBear* self)
{
    if (self->mode->onGround) {
        CAvatar__StartAnimation(self->avatar, SCRIPT_PUSH, 0, 1, 0, 1);
        CActor* tree = self->unk_1AC;
        self->unk_1A4 = 1;
        CEventDispatcher__Send((char*)&gEvents, EVENT_TO_ACTORS | EVENT_GO, 0, self, Handler(tree));
        self->unk_1B0 = self->unk_1AC;
    }
}

// Input X in front of a tree: shakes it until the button is released.
void AvatarRoamBear__StartShakeTree(AvatarRoamBear* self)
{
    if (self->mode->onGround) {
        CAvatar__StartAnimation(self->avatar, SCRIPT_PUSH, 0, 1, 0, 1);
        CActor* tree = self->unk_1AC;
        self->unk_1A8 = 1;
        CEventDispatcher__Send((char*)&gEvents, EVENT_TO_ACTORS | EVENT_GO, 0, self, Handler(tree));
    }
}

void AvatarRoamBear__StopShakeTree(AvatarRoamBear* self)
{
    if (self->unk_1A8) {
        CActor* tree = self->unk_1AC;
        self->unk_1A8 = 0;
        CEventDispatcher__Send((char*)&gEvents, EVENT_TO_ACTORS | EVENT_STOP, 0, self, Handler(tree));
    }
}
}

// The bones of the feet are looked up again, because the model is another one. End puts the old ones back.
void AvatarRoamBear::Begin()
{
    SetItemPath(&item, "AnmlBoundBe");
    CAvatar* a = avatar;
    footBones[1] = a->rightFootBone;
    footBones[0] = a->leftFootBone;
    FindBone(a, "footLeft", &a->leftFootBone);
    FindBone(avatar, "footRight", &avatar->rightFootBone);
    AvatarModeRoam* m = mode;
    CAvatar* b = avatar;
    footBones[2] = m->toesLeftBone;
    footBones[3] = m->toesRightBone;
    U8 left = b->leftFootBone, right = b->rightFootBone;
    m->toesLeftBone = left;
    m->toesRightBone = right;
    SetRoamForm(&mode->tuning, &mode->tuning.Bear);
    SetAirTuning(&mode->tuning, &mode->tuning.bearAir);
    AvatarInputMap* map = &inputs;
    map->handlers[INPUT_A][PRESSED] = &on_130;
    SetInputMap(avatar, map);
    SetScriptVar(avatar, "underControl", 1, 0);
    CAvatar__StartAnimation(avatar, SCRIPT_STAND, 1, 1, 0, 1);
    {
        LazyValueBase* control = avatar->control;
        S32 on = 1;
        control->Set(&on);
    }
    ShowHint(&gGame->hints, HINT_NONE, 0.0f, 0);
    canPush = 0;
    unk_1A4 = 0;
    unk_1A8 = 0;
    target = 0;
    unk_1AC = 0;
    unk_1B0 = 0;
    AvatarRoamBear__ClearGroundNormals(this);
}

void AvatarRoamBear::BeginStep(F32 dt)
{
    BeginRoamStep(mode);
    AvatarModeRoam* m = mode;
    unk_1B4 = m->onGround;
    unk_1B8 = m->surface;
}

void AvatarRoamBear::Think()
{
    AvatarModeRoam* m = mode;
    if (m->onGround && m->surface == (int)gWorld->surfaceIceSlide) CAvatar__StartAnimation(avatar, SCRIPT_ICE_SLIDE, 0, 0, 0, 1);
    AvatarModeRoam__UpdateScriptLimits(mode);
}

// Collects the normal of the ground. From the second step on the ice slide on, the body leans with the slope.
void AvatarRoamBear::EndStep(F32 dt)
{
    EndRoamStep(mode);
    S32 onGround = mode->onGround;
    if (onGround) {
        RayHit hit;
        avatar->groundHit->Get(&hit);
        AvatarRoamBear__AddGroundNormal(this, &hit.normal);
        if (mode->surface == (int)gWorld->surfaceIceSlide && unk_1BC) AvatarRoamBear__AlignToGround(this, dt);
    } else {
        AvatarRoamBear__ClearGroundNormals(this);
    }
    unk_1BC = onGround;
}

// While the avatar still wears the bear form: pushes the block in front of it as long as input X is held and the avatar
// walks. unk_1A4 (pushes a tree over) and unk_1A8 (shakes a tree) end with the animation.
void AvatarRoamBear::AfterSteps()
{
    AfterRoamSteps(mode);
    UpdateItem(&item, 1.0f);
    if (avatar->inventory->guise == AVATAR_ITEM_BEAR) {
        AvatarRoamBear__FindPushTarget(this);
        GP(CActor) block;
        if (mode->onGround && IsHeld(avatar->input, INPUT_X) && mode->goalSpeed > 0.01f &&
            FindNearby(avatar, kClass_Mover, ACTOR_PUSHABLE_BLOCK, &block, 2.5f, Rad(90.0f), 0, 1.0f) &&
            block == target && mode->ground != block)
            canPush = 1;
        else
            canPush = 0;
        SetScriptVar(avatar, "isPushing", canPush || unk_1A8, 0);
        if (unk_1A4 && (S16)CurrentScript(avatar->ts, TS_THREAD_ANIM) != SCRIPT_PUSH) unk_1A4 = 0;
        if (unk_1A8 && (S16)CurrentScript(avatar->ts, TS_THREAD_ANIM) != SCRIPT_PUSH) unk_1A8 = 0;
        if (canPush) CAvatar__StartAnimation(avatar, SCRIPT_PUSH, 0, 0, 0, 1);
    }
}

void AvatarRoamBear::End()
{
    EndItem(&item);
    avatar->rightFootBone = footBones[1];
    avatar->leftFootBone = footBones[0];
    U8 left = footBones[2];
    U8 right = footBones[3];
    AvatarModeRoam* m = mode;
    m->toesLeftBone = left;
    m->toesRightBone = right;
}

extern "C" {
// The stick (x, y). On the ice slide the avatar follows the nearest path of the group "bear": BearSlideSplinePull is its
// speed along the path, the stick adds to it. While it pushes a block it faces the block, at a tree it stands still.
void AvatarRoamBear__Stick(AvatarRoamBear* self, float x, float y)
{
    float speed = SurfaceSpeed(&self->mode->tuning, self->mode->surface, self->mode->onGround);
    if (self->unk_1A4 || self->unk_1A8) {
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
                SetMeasureHeight(path, 1);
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
                SetMove(self->mode, length, yaw);
                SetFacing(self->mode, yaw, 0.0f, 1.0f);
            }
        }
    } else {
        Steer(self, x, y, speed);
    }
    if (self->canPush) {
        Vec3f d;
        d = self->target->pos - self->avatar->CActor::pos;
        float yaw = WrapPi(Yaw(d));
        SetFacing(self->mode, yaw, 0.0f, 1.0f);
    }
}

// Looks for something to push and installs the handler of input X for it, with a hint: a block that the avatar does not
// stand on, a notched tree that it faces from the right side (within 22 degrees), or a tree to shake.
void AvatarRoamBear__FindPushTarget(AvatarRoamBear* self)
{
    int hint = HINT_NONE;
    float seconds = 0.0f;
    if (FindNearby(self->avatar, kClass_Mover, ACTOR_PUSHABLE_BLOCK, &self->target, 2.5f, Rad(90.0f), 0, 1.4f) &&
        self->mode->onGround && !self->canPush && self->mode->ground != self->target) {
        hint = HINT_PUSH;
        self->inputs.handlers[INPUT_X][PRESSED] = &self->on_150;
    } else if (FindNearby(self->avatar, kClass_Simple, ACTOR_NOTCHEDTREE, &self->unk_1AC, 3.0f, Rad(45.0f), 0, 1.5f) &&
               !self->unk_1A4 && self->unk_1B0 != self->unk_1AC && self->mode->onGround) {
        Vec3f forward = self->unk_1AC->rot.Fwd();
        Vec3f d = self->unk_1AC->Pos() - self->avatar->Pos();
        SetY(d, 0.0f);
        NormFast(d);
        if (Dot(d, forward) > cosf(Rad(22.0f))) {
            hint = HINT_PUSH_TREE_OVER;
            self->inputs.handlers[INPUT_X][PRESSED] = &self->on_160;
        }
    } else if (FindNearby(self->avatar, kClass_Simple, ACTOR_SHAKETREE, &self->unk_1AC, 2.0f, Rad(45.0f), 0, 1.5f) &&
               !self->unk_1A8 && self->mode->onGround) {
        hint = HINT_SHAKE_TREE;
        self->inputs.handlers[INPUT_X][PRESSED] = &self->on_170;
    }
    if (hint) ShowHint(&gGame->hints, hint, seconds, 0);
}

// Input B: attacks.
void AvatarRoamBear__Attack(AvatarRoamBear* self)
{
    S16 script = CurrentScript(self->avatar->ts, TS_THREAD_ANIM);
    if (self->mode->onGround) {
        if (script != SCRIPT_RATTLE) CAvatar__StartAnimation(self->avatar, SCRIPT_RATTLE, 0, 1, 0, 1);
        SetScriptVar(self->avatar, "rattleSwingRequest", 1, 0);
    }
}
}

// Contact with a block while the avatar pushes: lets the block be displaced. The class test looks inverted: blocks are movers
// (see AvatarRoamBear__FindPushTarget), so this returns 0 for all of them.
int AvatarRoamBear::AvatarState_v15(CActor* other, Contact* contact, U32* mine, U32* theirs)
{
    if (IsType(other, kClass_Mover)) return 0;
    CMover* block = (CMover*)other;
    if (block->actorType == ACTOR_PUSHABLE_BLOCK && canPush) {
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
