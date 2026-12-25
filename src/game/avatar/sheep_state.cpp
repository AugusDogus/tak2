// The roam state in which the avatar picks up a sheep, carries it and throws it away, with its script functions.
#include "game/functions.h"
#include "game/actor_types.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/camera.h"
#include "game/engine.h"
#include "game/events.h"
#include "game/floater.h"
#include "game/list.h"
#include "game/script.h"
#include "math/geom.h"

extern "C" {
extern F32 lbl_80406F8C;                                // 180 / pi
extern const S32 lbl_8040706C;                          // CProtagonist::pushHint: 1, does not push others
extern GP(Task) lbl_80405F20;                           // the task that runs

Vec3f BoneWorldPosition(CActor* actor, int bone) asm("CActor__GetBoneStartPos");
FollowCamera* FindFollowCamera(CameraStack* stack, int type) asm("CameraList__Find");
void SendEvent(CEventDispatcher* events, int id, void* data, void* sender, EventHandler* to) asm("CEventDispatcher__Send");
Task* StartTask(void (*run)(), int, int id, int, int, int, int) asm("Task__Create");
}

// AvatarRoamSheep::flags
enum {
    SHEEP_TO_HANDS = 0x1,           // moves to the avatar and stays there, MoveSheepToTarget
    SHEEP_STARTED = 0x2,
    SHEEP_IS_ON = 0x4,              // SheepIsOn
    SHEEP_THIN_SPINE = 0x8,         // SheepWearShrinkDave
    SHEEP_FROM_HANDS = 0x10,        // moves to a point in front of the avatar, MoveSheepFromTarget
    SHEEP_LET_GO = 0x200            // the button that puts it down was pressed
};

// ts_Actor::scriptFlags of a sheep: it does not fall.
enum { SHEEP_SCRIPT_FLOATS = 0x20 };

// CAvatar::nearbyKinds
enum { NEARBY_SHEEP = 1 };

// Event numbers without a name in game/events.h.
enum {
    EVENT_SHEEP_PICKED_UP = 0x019,
    EVENT_SHEEP_PUT_DOWN = 0x01A,
    EVENT_SHEEP_GONE = 0x02B,
    EVENT_SHEEP_IS_ON = 0x0A6
};

// Argument of the task that throws the sheep.
struct SheepThrow {
    GP(CMover) sheep;
    F32 x, y, z;                    // velocity
};

// Record of AvatarRoamSheep::Save.
struct SheepRecord {
    S32 unk_0;
    S32 flags;
    F32 distance;
    S32 unk_C;
};

// Rows, by the keys of the default mapping, and a column of AvatarInputMap::handlers.
enum { INPUT_B = 0, INPUT_Y = 2, INPUT_A = 4, INPUT_X = 5, INPUT_11 = 11 };
enum { INPUT_PRESSED = 0 };

// Animations of the avatar with a sheep.
enum {
    ANIM_SHEEP_PICK_UP = 0x1800,
    ANIM_SHEEP_PUT_DOWN = 0x1801,
    ANIM_SHEEP_WALK = 0x1802
};

static inline CMover* Sheep(CAvatar* avatar) { return (CMover*)(CActor*)avatar->held; }

// AvatarRoamSheep::Init: X puts the sheep down, B, Y, A and input 11 make it bleat. Not a member, because that would put the
// vtable into this file.
extern "C" void AvatarRoamSheep__Init(AvatarRoamSheep* self)
{
    AvatarInputMap& map = self->inputs;
    self->flags = 0;
    map.handlers[INPUT_X][INPUT_PRESSED] = &self->on_110;
    map.handlers[INPUT_B][INPUT_PRESSED] = &self->on_120;
    map.handlers[INPUT_Y][INPUT_PRESSED] = &self->on_120;
    map.handlers[INPUT_A][INPUT_PRESSED] = &self->on_120;
    map.handlers[INPUT_11][INPUT_PRESSED] = &self->on_120;
    map.stick = &self->on_F4;
}

// Puts the sheep 0.75 in front of the avatar and starts to pick it up.
void AvatarRoamSheep::Begin()
{
    sound = 0;
    savedPushHint = Sheep(avatar)->pushHint;
    Sheep(avatar)->pushHint = lbl_8040706C;
    Sheep(avatar)->ignoreGroundCol = 1;
    CAvatar__SetInputMap(avatar, &inputs);
    CAvatar__StartAnimation(avatar, ANIM_SHEEP_PICK_UP, 0, 0, 0, 1);
    SendEvent(&gEvents, EVENT_TO_ACTORS | EVENT_SHEEP_PICKED_UP, 0, avatar, Sheep(avatar));
    Vec3f pos = Sheep(avatar)->CActor::pos;
    MathUtil__OffsetPointXZByAngle(avatar->yaw * lbl_80406F8C, 0.75f, &avatar->CActor::pos, &pos);
    CFloater__SetPosition(avatar->held, &pos);
    Sheep(avatar)->vel.Zero();
    flags |= SHEEP_STARTED;
    AvatarRoamTuning__SetForm(&mode->tuning, &mode->tuning.Sheep);
    AvatarRoamTuning__SetAir(&mode->tuning, &mode->tuning.StandardAir);
    Sheep(avatar)->allowDisplace = 0;
    CFloater__SetStationary(avatar->held, 1);
    CCameraMgr* view = avatar->camera;
    if (view->stack.CurrentId() == kFollowCam) {
        FollowCamera* camera = FindFollowCamera(&view->stack, kFollowCam);
        savedCameraDistance = camera->defaultDistance;
        FollowCamera__SetDistance(camera, 0, -3.5f, 3.39e+38f);
    }
}

// Lets go of the sheep, if there still is one.
void AvatarRoamSheep::End()
{
    Bone* spine;
    Skeleton__FindBoneByName(avatar->ts->skeleton, &spine, "spine1");
    Bone__SetScale(spine, 1.0f);
    if (sound) SfxLoop__Stop((S32*)&sound);
    if (avatar->held) {
        Sheep(avatar)->pushHint = savedPushHint;
        if ((flags & (SHEEP_LET_GO | SHEEP_IS_ON)) != SHEEP_LET_GO)
            SendEvent(&gEvents, EVENT_TO_ACTORS | EVENT_AVATAR_RELEASED, 0, avatar, Sheep(avatar));
        if (!Sheep(avatar)->ballistic.active) {
            CSimple__ClearRotateToAngle((CSimple*)(void*)avatar->held);
            CSimple__SetRotVelY((CSimple*)(void*)avatar->held, 0.0f);
        }
        CMover* sheep = Sheep(avatar);
        if (!(sheep->ts->scriptFlags & SHEEP_SCRIPT_FLOATS)) {
            sheep->allowDisplace = 1;
            Sheep(avatar)->ignoreGroundCol = 0;
        } else {
            sheep->gravity = 0.0f;
            AddY(avatar->held->pos, 0.02f);
        }
    }
    flags = 0;
    avatar->held = 0;
}

// Moves the sheep. On the way to the hands its place and heading approach those of the avatar at 0.45 units and
// 60 degrees per second; once it is on, it follows the pelvis. On the way back it moves at 3 units per second to a
// point 1.25 in front of the avatar.
void AvatarRoamSheep::Think()
{
    float dt = gTime.dt;
    float step;
    Vec3f to;
    Vec3f pos;
    Vec3f d;
    U8 bone;
    if (flags & SHEEP_TO_HANDS) {
        to = avatar->CActor::pos;
        pos = avatar->held->pos;
        step = dt * 0.45f;
        float rate = lbl_80406F88 * 60.0f;
        float turn = rate * dt;
        CActor__GetBoneMatrix(avatar, "pelvis", &bone);
        Vec3f pelvis = BoneWorldPosition(avatar, bone);
        SetY(to, pelvis.y - 0.25f);
        if (flags & SHEEP_IS_ON) {
            pos = to;
            CSimple__SetAngleY((CSimple*)avatar->held, avatar->yaw);
            if (mode->goalSpeed != 0.0f && mode->onGround && avatar->ts->threads[TS_THREAD_ANIM]->label != ANIM_SHEEP_WALK)
                CAvatar__StartAnimation(avatar, ANIM_SHEEP_WALK, 0, 0, 0, 1);
        } else {
            avatar->held->vel.Set(0.0f, 0.0f, 0.0f);
            d = pos - to;
            if (Abs(d.x) > 0.02f) {
                if (d.x > 0.0f) pos.x -= step;
                else pos.x += step;
            }
            if (Abs(d.z) > 0.02f) {
                if (d.z > 0.0f) pos.z -= step;
                else pos.z += step;
            }
            float goal = WrapPi(avatar->yaw);
            float yaw = WrapPi(Sheep(avatar)->angles.y);
            float diff = yaw - goal;
            if (Abs(diff) > lbl_80406F88 * 5.0f) {
                if (diff > 0.0f) yaw -= turn;
                else yaw += turn;
                CSimple__SetAngleY((CSimple*)avatar->held, yaw);
            }
        }
        CFloater__SetPosition(avatar->held, &pos);
        avatar->held->Actor_v20();
        avatar->held->Actor_v17();
    } else if (flags & SHEEP_FROM_HANDS) {
        to = avatar->CActor::pos;
        pos = avatar->held->pos;
        Vec3f goal;
        Vec3f zero;
        step = dt * 3.0f;
        MathUtil__OffsetPointXZByAngle(avatar->yaw * lbl_80406F8C, 1.25f, &to, &goal);
        d = pos - goal;
        ZeroVec(zero);
        if (Abs(d.x) > 0.2f) {
            if (d.x > 0.0f) pos.x -= step;
            else pos.x += step;
        }
        if (Abs(d.z) > 0.2f) {
            if (d.z > 0.0f) pos.z -= step;
            else pos.z += step;
        }
        if (Abs(d.x) < 0.2f && Abs(d.z) < 0.2f) flags &= ~SHEEP_FROM_HANDS;
        CFloater__SetPosition(avatar->held, &pos);
    } else if (!(flags & SHEEP_LET_GO)) {
        avatar->held->vel.Set(0.0f, 0.0f, 0.0f);
    }
    AvatarModeRoam__UpdateScriptLimits(mode);
}

static inline bool IsFrozen(CAvatar* avatar)
{
    int value = ts_GetVarInt(avatar->held->ts, TS_THREAD_AI, "bFrozen");
    bool frozen = true;
    if (!value) frozen = false;
    return frozen;
}

static inline bool HasAmount(AvatarInventory* inventory, int item, float amount)
{
    return !(AvatarInventory__GetAmount(inventory, item) < amount);
}

// Limits the speed to 2, or to 3 while the avatar runs with juju power and has enough of it.
void AvatarRoamSheep::BeginStep(F32 dt)
{
    if (avatar->mode == AVATAR_MODE_ROAM) {
        if (AvatarInventory__WantsPower(avatar->inventory) && HasAmount(avatar->inventory, AVATAR_ITEM_JUJU, avatar->tuning.jujuMoveCostPerSecond)
            && mode->goalSpeed > 3.0f)
            mode->goalSpeed = 3.0f;
        else if (mode->goalSpeed > 2.0f)
            mode->goalSpeed = 2.0f;
    }
    AvatarModeRoam__BeginStep(mode);
    if (flags & SHEEP_IS_ON) {
        if (IsFrozen(avatar)) mode->speedMode = 4;
    }
}

// Lifts the sheep with the avatar while it is in the air.
void AvatarRoamSheep::AfterSteps()
{
    AvatarModeRoam__AfterSteps(mode);
    if (mode->onGround) return;
    if ((flags & (SHEEP_IS_ON | SHEEP_TO_HANDS)) != (SHEEP_IS_ON | SHEEP_TO_HANDS)) return;
    Vec3f pos = avatar->CActor::pos;
    AddY(pos, 0.2f);
    CFloater__SetPosition(avatar->held, &pos);
    avatar->held->Actor_v20();
    avatar->held->Actor_v17();
}

extern "C" {
// Finds a sheep that the avatar can pick up and stores it in CAvatar::held: at most 0.25 higher or lower, within 1.15,
// in front of the avatar, with headings that differ by less than 90 degrees.
int CAvatar__FindSheepToPickUp(CAvatar* avatar)
{
    if ((avatar->nearbyKinds & NEARBY_SHEEP) == 0) return 0;
    int n = avatar->nearby.count;
    for (int i = 0; i < n; i++) {
        CSimple* actor = (CSimple*)avatar->nearby[i];
        if (IsType(actor, kClass_Mover) && actor->actorType == ACTOR_SHEEP && !(actor->ts->scriptFlags & SHEEP_SCRIPT_FLOATS)) {
            Vec3f d;
            Vec3f pos = avatar->Pos();
            Vec3f sheepPos = actor->pos;
            float yaw = WrapPi(avatar->yaw);
            float sheepYaw = WrapPi(Y(actor->angles));
            d = pos - sheepPos;
            if (Abs(Y(d)) < 0.25f && LenSqXZ(d) < 1.3225f) {
                F32 heading;
                Camera__TryComputeHeadingBetweenXZPoints(&pos, sheepPos.x, sheepPos.z, &heading);
                heading = WrapPi(heading * lbl_80406F88 - yaw) * lbl_80406F8C;
                if (Abs(heading) < 90.0f && Abs(yaw - sheepYaw) < 90.0f * lbl_80406F88) {
                    avatar->held = actor;
                    return 1;
                }
            }
        }
    }
    return 0;
}
}

ActorInterface* AvatarRoamSheep::AvatarState_v19() { return (ActorInterface*)(CollisionInterface*)avatar->held->collision; }

// The sheep is gone or dies: ends the state.
void AvatarRoamSheep::HandleEvent(int id, void* data, CActor* sender)
{
    switch ((U16)id) {
    case EVENT_SHEEP_GONE:
        if (data != avatar->held) break;
        if (flags & SHEEP_THIN_SPINE) SheepWearShrinkDave(this);
        SheepIsOff(this);
        break;
    case EVENT_FALL_DEATH:
        if (data != avatar->held) break;
        if (flags & SHEEP_THIN_SPINE) SheepWearShrinkDave(this);
        SheepIsOff(this);
        CEventDispatcher__SendTo(&gEvents, EVENT_TO_AVATARS | EVENT_TO_ACTORS | EVENT_FALL_DEATH, 0, this, avatar->held);
        break;
    }
}

extern "C" {
void MoveSheepToTarget(AvatarRoamSheep* self) { self->flags |= SHEEP_TO_HANDS; }

// Throws the sheep forwards and up.
void MoveSheepFromTarget(AvatarRoamSheep* self)
{
    self->flags = (self->flags & ~SHEEP_TO_HANDS) | SHEEP_FROM_HANDS;
    Vec3f vel;
    Vec3f zero;
    zero.Zero();
    MathUtil__OffsetPointXZByAngle(self->avatar->yaw * lbl_80406F8C, 0.5f, &zero, &vel);
    Sheep(self->avatar)->gravity = -20.0f;
    Sheep(self->avatar)->ignoreGroundCol = 0;
    Task* task = StartTask(SheepThrow__Task, 0, 0x1B000004, 1, 0x1000, 0xC0, 0);
    ((SheepThrow*)task->buf)->sheep = Sheep(self->avatar);
    float x = vel.x;
    ((SheepThrow*)task->buf)->x = x;
    ((SheepThrow*)task->buf)->y = 6.5f;
    ((SheepThrow*)task->buf)->z = vel.z;
}

void SheepIsOn(AvatarRoamSheep* self)
{
    self->flags |= SHEEP_IS_ON;
    CCameraMgr* view = self->avatar->camera;
    if (view->stack.CurrentId() == kFollowCam)
        FollowCamera__SetDistance(FindFollowCamera(&view->stack, kFollowCam), 0, self->savedCameraDistance, 3.39e+38f);
    CAvatar* avatar = self->avatar;
    SendEvent(&gEvents, EVENT_TO_LEVEL | EVENT_SHEEP_IS_ON, avatar->held, avatar, 0);
}

// Goes back to the standard state.
void SheepIsOff(AvatarRoamSheep* self)
{
    AvatarModeRoam__StartStandard(self->mode);
    self->flags &= ~SHEEP_IS_ON;
}

// Shrinks the upper body of the avatar to a fifth, the next call brings it back.
void SheepWearShrinkDave(AvatarRoamSheep* self)
{
    Bone* spine;
    Skeleton__FindBoneByName(self->avatar->ts->skeleton, &spine, "spine1");
    if (!(self->flags & SHEEP_THIN_SPINE)) {
        Bone__SetScale(spine, 0.2f);
        self->flags |= SHEEP_THIN_SPINE;
    } else {
        Bone__SetScale(spine, 1.0f);
        self->flags &= ~SHEEP_THIN_SPINE;
    }
}

// The X button: puts the sheep down.
void AvatarRoamSheep__OnPutDown(AvatarRoamSheep* self)
{
    U32 flags = self->flags;
    if (!(flags & SHEEP_IS_ON)) return;
    if (flags & SHEEP_LET_GO) return;
    Sheep(self->avatar)->pushHint = self->savedPushHint;
    self->flags |= SHEEP_LET_GO;
    Sheep(self->avatar)->allowDisplace = 1;
    CAvatar__StartAnimation(self->avatar, ANIM_SHEEP_PUT_DOWN, 1, 0, 0, 1);
    SendEvent(&gEvents, EVENT_TO_ACTORS | EVENT_SHEEP_PUT_DOWN, 0, self->avatar, Sheep(self->avatar));
}

// The other buttons: the sheep bleats, unless it still does.
void AvatarRoamSheep__OnBleat(AvatarRoamSheep* self)
{
    U32 flags = self->flags;
    if (!(flags & SHEEP_IS_ON)) return;
    if (flags & SHEEP_LET_GO) return;
    int sound = (int)(char*)self->sound;
    if (!sound || !Sound__IsHandlePlaying(sound)) Sfx__Play3D("bleet_button", self->avatar, 1.0f, 1.0f, (int*)&self->sound);
}

static inline bool IsRemoved(CActor* actor)
{
    bool removed = false;
    if (actor->dying && !(actor->holdCount > 0)) removed = true;
    return removed;
}

// Task that throws the sheep: gives it the velocity, waits until it is on the ground and stops it there.
void SheepThrow__Task()
{
    SheepThrow* args = (SheepThrow*)lbl_80405F20->buf;
    CMover* sheep = args->sheep;
    Vec3f start(args->x, args->y, args->z);
    if (sheep->ballistic.active == 1) {
        Task__Exit();
        return;
    }
    Vec3f* vel = &sheep->vel;
    *vel = start;
    while (sheep->onGround == 0 && !IsRemoved(sheep)) Task__SleepSteps(0);
    if (!IsRemoved(sheep)) {
        if (!(sheep->ts->scriptFlags & SHEEP_SCRIPT_FLOATS)) {
            sheep->gravity = -9.8f;
        } else {
            Vec3f* pos = &sheep->CActor::pos;
            vel->y = 0.0f;
            pos->y += 0.02f;
            sheep->gravity = 0.0f;
        }
        vel->x = 0.0f;
        vel->z = 0.0f;
        CSimple__ClearRotateToAngle(sheep);
        CSimple__SetRotVelY(sheep, 0.0f);
    }
    Task__Exit();
}
}

int AvatarRoamSheep::GetSaveSize() { return sizeof(SheepRecord); }

int AvatarRoamSheep::Save(void* data, int save)
{
    SheepRecord* record = (SheepRecord*)data;
    if (save) {
        record->flags = flags;
        record->distance = savedCameraDistance;
    } else {
        flags = record->flags;
        savedCameraDistance = record->distance;
        CAvatar__SetInputMap(avatar, &inputs);
        U32 f = flags;
        if (f & SHEEP_THIN_SPINE) {
            flags = f & ~SHEEP_THIN_SPINE;
            SheepWearShrinkDave(this);
        }
    }
    return AvatarRoamSheep::GetSaveSize();
}
