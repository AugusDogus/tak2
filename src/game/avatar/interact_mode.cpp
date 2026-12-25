// The interact mode of the avatar: scripted moves in which it picks things up, puts them down, works devices, changes its
// costume or is pulled into a rift. The animation scripts of the avatar call the functions after ComputeSmoothTransition.
#define OWNS_80145D70
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/camera.h"
#include "game/devices.h"
#include "game/engine.h"
#include "game/events.h"
#include "game/model.h"
#include "game/offset.h"
#include "game/pickups.h"
#include "game/script.h"
#include "game/sound.h"
#include "game/texture.h"
#include "game/world.h"
#include "math/geom.h"

// AvatarInteractState::step
enum InteractStep {
    INTERACT_TAKE_TOUCHED = 1,          // a pickup that was touched
    INTERACT_TAKE_TOUCHED_2 = 2,
    INTERACT_STEP_3 = 3,
    INTERACT_USE_SHRINE = 4,
    INTERACT_STEP_5 = 5,
    INTERACT_STEP_6 = 6,
    INTERACT_TURN_DEVICE = 7,           // the device follows the animation
    INTERACT_STEP_8 = 8,
    INTERACT_PICK_UP = 9,               // a pickup in reach, with the action button
    INTERACT_STEP_10 = 10,
    INTERACT_STEP_11 = 11,
    INTERACT_STUMBLE = 12,              // to a point, StumbleToTarget
    INTERACT_TREADMILL = 13,            // on the partner, whose texture moves while the avatar walks
    INTERACT_STOP = 14,                 // ends the move
    INTERACT_STEP_15 = 15,
    INTERACT_AT_PARTNER = 16,           // at the position of the partner
    INTERACT_ON_NOSE = 17,              // on the bone "nose" of the partner
    INTERACT_CHANGE_COSTUME = 18,
    INTERACT_BOUNCE_OFF = 19,           // thrown back
    INTERACT_DAY_2 = 20,
    INTERACT_RIFT = 21,                 // flies into a rift
    INTERACT_LISTEN = 22                // to a voice-over, with black bars
};

// AvatarItemDef::flags that decide how the thing in the hand is put down.
enum HandItemFlags {
    HAND_ITEM_CARRIED = 0x4,            // a pickup that lies on the ground when it is put down
    HAND_ITEM_THROWN = 0x20,            // leaves the hand as a missile
    HAND_ITEM_IN_HAND = 0x40,           // the pickup shows up again at the hand
    HAND_ITEM_SPECIAL = 0x4000          // sets CPickup::unk_63C
};

extern "C" {
extern U32 kActorDeathEvents asm("lbl_80405708");     // EVENT_TO_ACTORS, set when the world starts
extern Vec3f kCameraUp asm("lbl_803D6148");

void SendEvent(CEventDispatcher* events, int id, void* data, void* sender, EventHandler* to) asm("CEventDispatcher__Send");
void SendEventTo(CEventDispatcher* events, int id, void* data, CActor* sender, CActor* to) asm("CEventDispatcher__SendTo");
int RegisterMethod(CAvatar* avatar, EventFunctor<AvatarInteractState>* method, const char* name, int)
    asm("AvatarRegisterScriptMethod");
int GetIntArgument(CAvatar* avatar, int thread) asm("AvatarPopInt");
float GetFloatArgument(CAvatar* avatar, int thread) asm("AvatarPopFloat");
void SetIntArgument(CAvatar* avatar, int value, int thread) asm("AvatarPushInt");
Vec3f GetBonePosition(CActor* actor, int bone) asm("CActor__GetBoneStartPos");
int FindBone(Skeleton* skeleton, GP(Bone)* bone, const char* name) asm("Skeleton__FindBoneByName");
void SetBoneSize(Bone* bone, float scale) asm("Bone__SetScale");
unsigned AnimationFrame(AnimPlayer* player) asm("AnimPlayer__GetTicks");
unsigned AnimationLength(Animation* animation) asm("Animation__GetLength");
GeneralCamera* FindGeneralCamera(CameraStack* stack, int type) asm("CameraList__Find");
void SetCameraEye(GeneralCamera* camera, const Vec3f& eye) asm("GeneralCamera__SetEye");
void SetCameraDirection(GeneralCamera* camera, const Vec3f& direction) asm("GeneralCamera__SetDir");
void SetCameraUp(GeneralCamera* camera, const Vec3f& up) asm("GeneralCamera__SetUp");
int DefaultTextureSet(void*) asm("TextureMgr__GetCurrentSet");
TextureAnim* CreateTextureAnim(int set) asm("TextureAnim__CreateForSet");
void RefreshUvFlag(TextureAnim* anim) asm("TextureAnim__RefreshUvFlag");
Vec3f HandPosition(AvatarWeapons* weapons) asm("AvatarWeapons__GetWeaponPos");
void PutAwayHandItem(AvatarInventory* inventory, int remove) asm("AvatarInventory__ClearHand");
int TakeItem(AvatarInventory* inventory, int item, U32 flags) asm("AvatarInventory__TakeInHand");
int KindOfItem(int item) asm("Pickup__KindFromInventoryId");
// The constructor of CPickup takes the position by value. The original gives it its own variable, without a copy.
CPickup* ConstructPickup(void* memory, int kind, const Vec3f& pos, int owner) asm("CPickup__ctorFromKind");

int AvatarInteractState__GetSaveSize();
int AvatarInteractState__Start(AvatarInteractState* self, int step);
void AvatarInteractState__StartWalking(AvatarInteractState* self);
void AvatarInteractState__StopWalking(AvatarInteractState* self);
}

extern template struct FunctorA<AvatarInteractState>;
extern template struct FunctorB<AvatarInteractState>;
extern template struct EventFunctor<AvatarInteractState>;

static inline GP(CActor)& Partner(AvatarModeInteract* mode) { return OFF(GP(CActor), &mode->state, 0x274); }
// Where the gremlin holds the avatar, and the seconds that are left of GremlinAttack.
static inline Vec3f& GrabPos(AvatarModeInteract* mode) { return OFF(Vec3f, &mode->state, 0x260); }
static inline F32& GrabHeading(AvatarModeInteract* mode) { return OFF(F32, &mode->state, 0x26C); }
static inline F32& GrabTime(AvatarModeInteract* mode) { return OFF(F32, &mode->state, 0x270); }

// The avatar does not collide with the actor and hears when it is removed.
static inline void Ignore(CAvatar* avatar, CActor* actor)
{
    avatar->ignoreActor = actor;
    if (actor) actor->deathEvents |= EVENT_TO_AVATARS;
}

static inline int CurrentAnimation(CAvatar* avatar) { return avatar->ts->threads[TS_THREAD_ANIM]->label; }

static inline int HasStep(AvatarInteractState* state)
{
    if (!state->active) state->step = 0;
    return state->step != 0;
}

static inline void ResetScale(GP(CAvatar)& avatar)
{
    GP(Bone) bone;
    FindBone(avatar->ts->skeleton, &bone, "main");
    SetBoneSize(bone, 1.0f);
    if (avatar->chains) BoneChainSet__ActivateAll((char*)(BoneChainSet*)avatar->chains);
}

AvatarModeInteract::AvatarModeInteract(CAvatar* avatar) : AvatarMode(avatar), state(avatar, this) {}

void AvatarModeInteract::Init()
{
    state.Init();
    Partner(this) = 0;
    state.unk_278 = -1;
}

void AvatarModeInteract::TuningChanged() {}
int AvatarModeInteract::AcceptsStart(Vec3f* pos, float heading) { return 0; }
void AvatarModeInteract::Place(Vec3f* pos, float heading) {}
int AvatarModeInteract::WantsControl() { return HasStep(&state); }

AvatarState* AvatarModeInteract::Begin()
{
    state.Begin();
    CAvatar* a = avatar;
    CActor* carried = a->carried;
    if (carried) Ignore(a, carried);
    else Ignore(a, a->unk_64DC);
    return &state;
}

void AvatarModeInteract::End()
{
    AvatarInteractState* s = &state;
    if (!s->active) s->step = 0;
    if (s->step == INTERACT_RIFT && state.unk_278) ResetScale(avatar);
    AvatarInteractState__Start(&state, INTERACT_STOP);
    CAvatar__SetNoCollideActor((char*)(CAvatar*)avatar, 0);
    avatar->ignoreActor = 0;
    Partner(this) = 0;
    state.unk_278 = -1;
}

AvatarState* AvatarModeInteract::Continue()
{
    if (avatar->carried) Ignore(avatar, avatar->carried);
    else Ignore(avatar, avatar->unk_64DC);
    return &state;
}

void AvatarModeInteract::Update(F32 dt) {}

// A running move is not saved.
extern "C" int AvatarInteractState__GetSaveSize() { return 0; }
int AvatarModeInteract::GetSaveSize() { return AvatarInteractState__GetSaveSize(); }
int AvatarModeInteract::Save(void* data, int save) { return AvatarModeInteract::GetSaveSize(); }

AvatarInteractState::AvatarInteractState(CAvatar* avatar, AvatarModeInteract* mode)
    : AvatarState(avatar),
      on_8(this, &AvatarInteractState::On_801475E8),
      on_18(this, &AvatarInteractState::On_80147678),
      on_28(this, &AvatarInteractState::On_801476C8),
      on_38(this, &AvatarInteractState::On_801477F4),
      mode(mode)
{
    step = 0;
    active = 0;
#define REGISTER(name) RegisterMethod(this->avatar, on##name.Set(this, &AvatarInteractState::name), #name, 0)
    REGISTER(ComputeSmoothTransition);
    REGISTER(SmoothTransition);
    REGISTER(SmoothTransitionFinish);
    REGISTER(SetPickupObjectVisibility);
    REGISTER(ShowPlaceObject);
    REGISTER(DoActionPickup);
    REGISTER(PickupObject);
    REGISTER(SetCamera);
    REGISTER(GremlinAttack);
    REGISTER(StumbleToTarget);
#undef REGISTER
}

void AvatarInteractState::Init()
{
    AvatarInputMap& map = inputs;
    map.handlers[2][1] = &on_8;
    map.handlers[2][0] = &on_18;
    map.handlers[4][0] = &on_28;
    map.stick = &on_38;
}

// Starts a move, or ends the one that runs (INTERACT_STOP). The mode takes control in the next frame.
extern "C" int AvatarInteractState__Start(AvatarInteractState* self, int step)
{
    switch (step) {
    case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 13:
    case 15: case 16: case 17: case 18: case 19: case 20: case 22:
        self->timer = 0.1f;
        self->active = 1;
        self->step = step;
        return 1;
    case INTERACT_RIFT:
        self->step = step;
        self->active = 1;
        return 1;
    case INTERACT_STOP:
        self->step = 0;
        self->active = 0;
        return 1;
    }
    return 0;
}

static inline void Play(AvatarInteractState* self, int animation) { CAvatar__StartAnimation(self->avatar, animation, 1, 1, 0, 1); }

// Takes the heading of the partner and stops.
static inline void AlignToPartner(AvatarInteractState* self)
{
    self->avatar->yaw = ((CSimple*)(CActor*)Partner(self->mode))->angles.y;
    self->avatar->vel.Zero();
    self->avatar->angVel.Zero();
}

static inline void SetLook(CAvatar* avatar, float a, float b)
{
    avatar->unk_64E8[0] = a;
    avatar->unk_64E8[1] = b;
}

// Returns by value like the operators of Vec3f.
static inline Vec3f Reverse(Vec3f& v) { Vec3f r = -v; v = r; return r; }

// Starts the animation of the move. Moves with an animation in `animation` end with it.
void AvatarInteractState::Begin()
{
    CAvatar__SetInputMap(avatar, &inputs);
    savedCameraMode = avatar->camera->stack.CurrentId();
    savedHeading = avatar->yaw;
    animation = 0;
    unk_FC = 0;
    CGameMgr__ShowHint((char*)&gGame->hints, 0, 0.0f, 0);
    switch (step) {
    case INTERACT_TAKE_TOUCHED:
        Play(this, 0xD00);
        animation = 0xD00;
        avatar->carried = avatar->unk_64D4;
        break;
    case INTERACT_TAKE_TOUCHED_2:
        Play(this, 0xD01);
        animation = 0xD01;
        avatar->carried = avatar->unk_64D4;
        break;
    case INTERACT_STUMBLE:
        Play(this, 0x2800);
        animation = 0x2800;
        break;
    case INTERACT_PICK_UP:
        Play(this, 0x1A00);
        animation = 0x1A00;
        avatar->carried = avatar->unk_64D4;
        CPickup__NotifyTaken(avatar->carried);
        break;
    case INTERACT_USE_SHRINE:
        CGameMgr__ShowHint((char*)&gGame->hints, 0, 0.0f, 0);
        Play(this, 0xE00);
        animation = 0xE00;
        break;
    case INTERACT_STEP_5:
        Play(this, 0xF00);
        animation = 0xF00;
        break;
    case INTERACT_STEP_11:
        Play(this, 0x2400);
        animation = 0x2400;
        break;
    case INTERACT_STEP_6:
        Play(this, 0x500);
        animation = 0x500;
        break;
    case INTERACT_TURN_DEVICE:
        SetLook(avatar, 43.9f, 91.6f);
        avatar->unk_64F0.Set(53.4f, 11.4f, -122.2f);
        Play(this, 0x1000);
        break;
    case INTERACT_STEP_8:
        Play(this, 0x1600);
        animation = 0x1600;
        PutAwayHandItem(avatar->inventory, 0);
        break;
    case INTERACT_STEP_10:
        Play(this, 0x2000);
        animation = 0;
        break;
    case INTERACT_TREADMILL:
        Play(this, 0x3400);
        animation = 0;
        break;
    case INTERACT_STEP_15:
        Play(this, 0x6000);
        animation = 0x6000;
        break;
    case INTERACT_AT_PARTNER:
        Play(this, 0x6100);
        animation = 0x6100;
        avatar->pos = Partner(mode)->pos;
        AlignToPartner(this);
        break;
    case INTERACT_ON_NOSE:
        Play(this, 0x200);
        animation = 0;
        CAvatar__AdjustHealth(avatar, 0.05f - avatar->health);    // leaves almost no health
        CActor__GetBoneMatrix(Partner(mode), "nose", &bone);
        avatar->pos = GetBonePosition(Partner(mode), bone);
        AlignToPartner(this);
        break;
    case INTERACT_CHANGE_COSTUME: {
        Play(this, 0x7800);
        CActor__SetLightSource(avatar, 0);
        avatar->ts->scriptFlags &= ~0x2000;
        unk_208 = 0;
        ParticleEffect__Spawn("CostumeChange", &avatar->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
        Sfx__Play2D("costume_change", 1.0f, 0, 0.0f);
        // The camera stays where it is.
        Vec3f eye(avatar->camera->pos);
        Vec3f direction(avatar->camera->rot.Fwd());
        Reverse(direction);
        avatar->camera->SetMode(kGeneralCam);
        GeneralCamera* camera = FindGeneralCamera(&avatar->camera->stack, kGeneralCam);
        SetCameraEye(camera, eye);
        SetCameraDirection(camera, direction);
        SetCameraUp(camera, kCameraUp);
        break;
    }
    case INTERACT_BOUNCE_OFF:
        Play(this, 0x7400);
        animation = 0x7400;
        break;
    case INTERACT_DAY_2:
        Play(this, 0x7500);
        animation = 0x7500;
        break;
    case INTERACT_RIFT:
        if (mode->state.unk_278 == 0) {
            Play(this, 0x7700);
            break;
        }
        if (mode->state.unk_278 == 1) {
            Play(this, 0x7701);
            rate = 1.0f;
            from = avatar->pos;
            distance = LenSqXZ(mode->state.goal - avatar->pos);
        } else {
            Play(this, 0x7702);
            rate = 1.0f;
            from = avatar->pos;
            distance = LenSqXZ(mode->state.goal - avatar->pos);
        }
        break;
    case INTERACT_LISTEN:
        Play(this, 0x7900);
        CutscenePlayer__AddBars((char*)(CutscenePlayer*)gGame->cutscenePlayer);
        break;
    }
}

extern "C" {
// Button handler, released.
void fn_801475E8(AvatarInteractState* self)
{
    switch (self->step) {
    case 1: case 2: case 3: case 4: case 5:
        break;
    case INTERACT_STEP_6:
        CAvatar__StartAnimation(self->avatar, 0x501, 1, 1, 0, 1);
        self->animation = 0x501;
        break;
    case INTERACT_TURN_DEVICE:
        CAvatar__StartAnimation(self->avatar, 0x1001, 1, 1, 0, 1);
        self->animation = 0x1001;
        break;
    case 8: case 9: case 11: case 12:
        break;
    }
}

// The same button, pressed.
void fn_80147678(AvatarInteractState* self)
{
    switch (self->step) {
    case 1: case 2:
        break;
    case 4: case 5: case 6: case 7: case 8:
        break;
    case 10: case 11: case 12: case 13: case 15:
        break;
    case INTERACT_STEP_3: case INTERACT_PICK_UP:
        if (self->unk_FC) self->active = 0;
        break;
    }
}

// Button handler: breaks off the moves that wait for the player.
void AvatarInteractState__Cancel(AvatarInteractState* self)
{
    switch (self->step) {
    case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 11: case 12:
    case 15: case 16: case 17: case 18: case 19: case 20: case 21:
        break;
    case INTERACT_STEP_10:
        self->active = 0;
        CAvatar__StartAnimation(self->avatar, 0x300, 1, 1, 0, 1);
        AddY(self->avatar->pos, 0.25f);
        break;
    case INTERACT_TREADMILL:
        AvatarInteractState__StopWalking(self);
        self->active = 0;
        CAvatar__StartAnimation(self->avatar, 0x300, 1, 1, 0, 1);
        break;
    case INTERACT_LISTEN:
        self->active = 0;
        SendEvent(&gEvents, EVENT_TO_LEVEL | 0x15B, 0, 0, 0);
        CutscenePlayer__RemoveBars((char*)(CutscenePlayer*)gGame->cutscenePlayer);
        StreamQueue__Kill(&gSound->dialog);
        break;
    default:
        break;
    }
}

// Stick handler: forward and not forward.
void AvatarInteractState__OnStick(AvatarInteractState* self, float x, float y)
{
    switch (self->step) {
    case INTERACT_STEP_10: {
        CAvatar* avatar = self->avatar;
        int current = CurrentAnimation(avatar);
        int next;
        if (current == 0x300) break;
        if (y > 0.25f) {
            if (current == 0x2001) break;
            next = 0x2001;
        } else {
            if (current != 0x2001) break;
            next = 0x2002;
        }
        CAvatar__StartAnimation(avatar, next, 1, 0, 0, 1);
        break;
    }
    case INTERACT_TREADMILL:
        if (y > 0.25f) AvatarInteractState__StartWalking(self);
        else AvatarInteractState__StopWalking(self);
        break;
    }
}
}

void AvatarInteractState::End()
{
    switch (step) {
    case INTERACT_TREADMILL:
        AvatarInteractState__StopWalking(this);
        break;
    case INTERACT_RIFT:
        ResetScale(avatar);
        break;
    }
    avatar->includeMask.v = kLayerAll.v;
}

void AvatarInteractState::Think() {}

// Min and Max of math/geom.h with the test the other way round, which gives other code.
static inline float MinB(float a, float b) { if (a > b) a = b; return a; }
static inline float MaxB(float a, float b) { if (a < b) a = b; return a; }

static inline int IsPlaying(StreamQueue& queue) { return queue.stream != 0; }

// Tells the device how far the animation is, as an angle in 1/1000 radians.
static inline void SendAnimationAngle(AvatarInteractState* self)
{
    unsigned frame = AnimationFrame(&self->avatar->ts->players[0]);
    float a = WrapPi((float)frame / (float)AnimationLength(self->avatar->ts->players[0].current) * lbl_80406F6C);
    S32 angle;
    angle = (int)(a * 1000.0f);
    SendEvent(&gEvents, EVENT_TO_ACTORS | EVENT_NEW_STATE, &angle, self, (CSimple*)(CActor*)self->avatar->unk_64DC);
}

// Every frame: the parts of the moves that are not in the animation. A move ends when its animation is over.
void AvatarInteractState::AfterSteps()
{
    switch (step) {
    case INTERACT_CHANGE_COSTUME:
        if (!unk_208) {
            // Turns to 20 degrees beside the camera, a full turn per second.
            float heading = Yaw(avatar->camera->pos - avatar->pos) - lbl_80406F88 * 20.0f;
            float d = Abs(WrapPi(avatar->yaw - heading));
            if (d > 0.01f) avatar->yaw += MinB(lbl_80406F6C * gTime.dt, d);
        }
        if (avatar->ts->scriptFlags & 0x2000) {
            SendEvent(&gEvents, EVENT_TO_LEVEL | 0x11A, 0, 0, 0);
            avatar->ts->scriptFlags &= ~0x2000;
            unk_208 = 1;
        }
        break;
    case INTERACT_TURN_DEVICE:
        SendAnimationAngle(this);
        break;
    case INTERACT_LISTEN:
        timer -= gTime.dt;
        if (timer <= 0.0f) {
            timer = 0.0f;
            if (!IsPlaying(gSound->dialog)) {
                active = 0;
                SendEvent(&gEvents, EVENT_TO_LEVEL | 0x15B, 0, 0, 0);
                CutscenePlayer__RemoveBars((char*)(CutscenePlayer*)gGame->cutscenePlayer);
            }
        }
        break;
    case 1: case 2: case 3: case 4: case 5: case 6: case 8: case 9: case 10: case 11: case 12: case 13:
    case 15: case 16: case 17: case 19: case 20: case 21:
        break;
    }
    if (animation && (S16)ts_GetCurrentScript((char*)(ts_Actor*)avatar->ts, TS_THREAD_ANIM) != animation) {
        switch (step) {
        case INTERACT_TAKE_TOUCHED: case INTERACT_TAKE_TOUCHED_2:
            if (mode->state.unk_278 == PICKUP_TIKI) SendEvent(&gEvents, EVENT_TO_LEVEL | 0xEB, 0, 0, 0);
            else if (mode->state.unk_278 == PICKUP_BOLA_HEAD) SendEvent(&gEvents, EVENT_TO_LEVEL | 0xEC, 0, 0, 0);
            break;
        case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 13:
        case 15: case 16: case 17: case 18: case 19: case 20: case 21: case 22:
            break;
        }
        active = 0;
    }
}

// Every frame, after AfterSteps: moves the avatar into the rift, where it shrinks and then disappears, and keeps it on the
// nose of the partner.
void AvatarInteractState::AvatarState_v13()
{
    Vec3f next, d, unusedA, unusedB;    // the last two only take room on the stack
    switch (step) {
    case INTERACT_RIFT: {
        AvatarModeInteract* m = mode;
        CAvatar* a = avatar;
        next = a->pos + m->state.goalVelocity * gTime.dt;
        d = m->state.goal - next;
        if (LenSq(d) > 0.45f * 0.45f) {
            if (m->state.unk_278) {
                rate = MaxB(rate - LenSq(from - next) / distance * 0.25f, 0.05f);
                GP(Bone) main;
                FindBone(a->ts->skeleton, &main, "main");
                SetBoneSize(main, rate);
            }
            avatar->pos = next;
        } else if (m->state.unk_278 == 0 && (a->ts->flags & 1) == 0) {
            a->Actor_v11(1);
        }
        break;
    }
    case INTERACT_TURN_DEVICE:
        SendAnimationAngle(this);
        avatar->unk_64DC->Actor_v16();
        break;
    case INTERACT_ON_NOSE:
        avatar->pos = GetBonePosition(Partner(mode), bone);
        AlignToPartner(this);
        break;
    case 1: case 2: case 3: case 4: case 5: case 6: case 8: case 9: case 10: case 11: case 12: case 13:
    case 15: case 16: case 18: case 19: case 20: case 22:
        break;
    }
}

extern "C" {
// Starts a smooth move to a place beside the target, looking the same way. Arguments: distance to the side, one that is not
// used, distance in front, and the duration in animation frames of 1/30 s.
void ComputeSmoothTransition_80148234(AvatarInteractState* self, int thread)
{
    float side = GetFloatArgument(self->avatar, thread);
    GetFloatArgument(self->avatar, thread);
    float front = GetFloatArgument(self->avatar, thread);
    self->transitionEnd = (float)GetIntArgument(self->avatar, thread) * 0.033333335f;
    Mtx33 rot;
    rot.Ref().SetRotY(self->avatar->targetYaw);
    Vec3f offset(side, 0.0f, front);
    Vec3f d = offset * rot;
    self->avatar->unk_64C8 = self->avatar->targetPos - d;
    self->avatar->unk_64C8.y = self->avatar->pos.y;
    self->transitionVelocity = (self->avatar->unk_64C8 - self->avatar->pos) * (1.0f / self->transitionEnd);
    SetY(self->transitionVelocity, 0.0f);
    self->transitionTurn = WrapPi(self->avatar->targetYaw - self->avatar->yaw) / self->transitionEnd;
    self->transitionLast = 0.0f;
}

// Moves on to the time of the animation, 300 ticks per second.
void SmoothTransition_80148510(AvatarInteractState* self, int thread)
{
    float t = (float)AnimationFrame(&self->avatar->ts->players[0]) * 0.0033333334f;
    if (!(t <= self->transitionEnd)) t = self->transitionEnd;
    float dt = t - self->transitionLast;
    self->transitionLast = t;
    self->avatar->pos += self->transitionVelocity * dt;
    self->avatar->yaw += self->transitionTurn * dt;
    self->avatar->Actor_v20();
}

void SmoothTransitionFinish_80148648(AvatarInteractState* self, int thread)
{
    self->avatar->pos.x = self->avatar->unk_64C8.x;
    self->avatar->pos.z = self->avatar->unk_64C8.z;
    self->avatar->yaw = self->avatar->targetYaw;
    self->avatar->Actor_v20();
}

// Argument: whether to show the pickup, and let go of it. Otherwise it is hidden and the others are told that it is taken.
void SetPickupObjectVisibility_801486A4(AvatarInteractState* self, int thread)
{
    if (GetIntArgument(self->avatar, thread)) {
        self->avatar->carried->Actor_v11(0);
        self->avatar->carried = 0;
    } else {
        CAvatar* avatar = self->avatar;
        GP(CActor) pickup = avatar->carried;
        SendEvent(&gEvents, EVENT_TO_LEVEL | EVENT_TO_ACTORS | 0x6, &pickup, avatar, 0);
        self->avatar->carried->Actor_v11(1);
    }
}

// Argument: 1 takes the item for the device into the hand, 0 puts it into the device.
void ShowPlaceObject_80148760(AvatarInteractState* self, int thread)
{
    if (GetIntArgument(self->avatar, thread)) {
        CAvatar* avatar = self->avatar;
        int flags = 0;
        CDevice* device = (CDevice*)(CActor*)avatar->unk_64DC;
        if (device) flags = device->id;
        TakeItem(avatar->inventory, avatar->inventory->unk_1C0, flags);
    } else {
        PutAwayHandItem(self->avatar->inventory, 0);
        CAvatar* avatar = self->avatar;
        CDevice__Use((CActor*)avatar->unk_64DC, (char*)avatar);
        GP(CActor) device = self->avatar->unk_64DC;
        SendEvent(&gEvents, EVENT_TO_ACTORS | 0x7, &device, self->avatar, (CSimple*)(CActor*)device);
    }
}

// Only takes its argument.
int DoActionPickup_80148810(AvatarInteractState* self, int thread) { return GetIntArgument(self->avatar, thread); }

static inline int HandItemFlagsOf(AvatarInventory* inventory) { return inventory->defs[inventory->handItem].flags; }
static inline void SetShotDirection(CAvatar* avatar, Vec3f v) { avatar->weapons.shotDirection = v; }

// The pickup does not collide with an actor.
static inline void IgnoreActor(CPickup* pickup, ActorInterface* other)
{
    pickup->ignoreInterface = other;
    if (other) {
        pickup->ignoreActor = other->ActorInterface_v05();
        CActor* actor = pickup->ignoreInterface->ActorInterface_v05();
        U32 events = kActorDeathEvents;
        pickup->ignoredActor = actor;
        if (events) actor->deathEvents |= events;
    } else {
        pickup->ignoreActor = 0;
        pickup->ignoredActor = 0;
    }
}

static inline ActorInterface* CollisionOf(CAvatar* avatar) { return (ActorInterface*)(CollisionInterface*)avatar->collision; }

// Argument of PickupObject.
enum HandStep {
    HAND_BEGIN = 0,
    HAND_TAKE = 1,                      // the pickup becomes the item in the hand
    HAND_RELEASE = 2,
    HAND_PUT_DOWN = 3,
    HAND_END = 4
};

// Argument: what to do with the thing in the hand, a HandStep. That is the pickup that the avatar carries; without one, a
// pickup is made from the item in the hand.
void PickupObject_80148834(AvatarInteractState* self, int thread)
{
    unsigned phase = GetIntArgument(self->avatar, thread);
    CActor* carried = self->avatar->carried;
    if (carried) {
        switch (phase) {
        case HAND_BEGIN:
            carried->Actor_v11(0);
            self->avatar->carried->Actor_v17();
            self->avatar->carried->Actor_v20();
            PutAwayHandItem(self->avatar->inventory, 0);
            break;
        case HAND_TAKE:
            AvatarInventory__TakeCarried(self->avatar->inventory);
            break;
        case HAND_RELEASE: {
            CGameMgr__ShowHint((char*)&gGame->hints, 0, 0.0f, 0);
            int flags = HandItemFlagsOf(self->avatar->inventory);
            if (flags & HAND_ITEM_THROWN) {
                { Vec3f zero(0.0f, 0.0f, 0.0f); SetShotDirection(self->avatar, zero); }
                self->avatar->weapons.hasTarget = 0;
                fn_8011E644((char*)&self->avatar->weapons);
            } else if (flags & HAND_ITEM_IN_HAND) {
                Vec3f& pos = self->avatar->carried->pos;
                pos = HandPosition(&self->avatar->weapons);
                self->avatar->carried->Actor_v11(0);
                PutAwayHandItem(self->avatar->inventory, 0);
            }
            break;
        }
        case HAND_PUT_DOWN: {
            CGameMgr__ShowHint((char*)&gGame->hints, 0, 0.0f, 0);
            int flags = HandItemFlagsOf(self->avatar->inventory);
            if (flags & HAND_ITEM_CARRIED) {
                CPickup* pickup = (CPickup*)(CActor*)self->avatar->carried;
                Vec3f offset(-0.2f, 0.0f, 0.3f);
                Vec3f pos = HandPosition(&self->avatar->weapons) + offset * self->avatar->rot;
                PutAwayHandItem(self->avatar->inventory, 0);
                pickup->CActor::pos = pos;
                pickup->vel.x = 0.0f;
                pickup->vel.z = 0.0f;
                pickup->Actor_v17();
                pickup->Actor_v20();
                IgnoreActor(pickup, CollisionOf(self->avatar));
            } else if (flags & HAND_ITEM_THROWN) {
                CActor__MarkForDeath(self->avatar->carried, 0.0f);
                PutAwayHandItem(self->avatar->inventory, 1);
            }
            break;
        }
        case HAND_END:
            break;
        }
    } else {
        switch (phase) {
        case HAND_BEGIN:
            if (HandItemFlagsOf(self->avatar->inventory) & HAND_ITEM_CARRIED) {
                Vec3f pos(HandPosition(&self->avatar->weapons));
                CPickup* pickup = ConstructPickup(operator new(sizeof(CPickup)), KindOfItem(self->avatar->inventory->handItem), pos, -2);
                CPickup__SetStationary(pickup, 0);
                if (HandItemFlagsOf(self->avatar->inventory) & HAND_ITEM_SPECIAL) pickup->unk_63C = 1;
                self->avatar->carried = pickup;
                PutAwayHandItem(self->avatar->inventory, 0);
            }
            break;
        case HAND_TAKE:
            break;
        case HAND_RELEASE: {
            CGameMgr__ShowHint((char*)&gGame->hints, 0, 0.0f, 0);
            int flags = HandItemFlagsOf(self->avatar->inventory);
            if (flags & HAND_ITEM_THROWN) {
                { Vec3f zero(0.0f, 0.0f, 0.0f); SetShotDirection(self->avatar, zero); }
                self->avatar->weapons.hasTarget = 0;
                fn_8011E644((char*)&self->avatar->weapons);
            } else if (flags & HAND_ITEM_IN_HAND) {
                PutAwayHandItem(self->avatar->inventory, 0);
            }
            break;
        }
        case HAND_PUT_DOWN: {
            CGameMgr__ShowHint((char*)&gGame->hints, 0, 0.0f, 0);
            int flags = HandItemFlagsOf(self->avatar->inventory);
            if (flags & HAND_ITEM_CARRIED) {
                Vec3f offset(HandPosition(&self->avatar->weapons));
                CPickup* pickup = ConstructPickup(operator new(sizeof(CPickup)), KindOfItem(self->avatar->inventory->handItem), offset, -2);
                offset.Set(0.0f, 0.0f, -0.2f);
                Vec3f pos = HandPosition(&self->avatar->weapons) + offset * self->avatar->rot;
                PutAwayHandItem(self->avatar->inventory, 0);
                pickup->CActor::pos = pos;
                pickup->vel.x = 0.0f;
                pickup->vel.z = 0.0f;
                pickup->Actor_v17();
                pickup->Actor_v20();
                IgnoreActor(pickup, CollisionOf(self->avatar));
            } else if (flags & HAND_ITEM_THROWN) {
                PutAwayHandItem(self->avatar->inventory, 1);
            }
            break;
        }
        case HAND_END:
            CGameMgr__ShowHint((char*)&gGame->hints, 0, 0.0f, 0);
            PutAwayHandItem(self->avatar->inventory, 0);
            break;
        }
    }
    self->unk_FC = 1;
}

// Only takes its argument.
int SetCamera_80148FE8(AvatarInteractState* self, int thread) { return GetIntArgument(self->avatar, thread); }

// The way from one heading to another, -pi to pi. The original wraps both first and does not use the results.
static inline float HeadingChange(float from, float to)
{
    WrapPi(to);
    WrapPi(from);
    return WrapPi(to - from);
}

// The heading turned by `change`, but at most by `most`.
static inline float Turn(float heading, float change, float most)
{
    float a = Abs(change);
    if (most > a) most = a;
    float turn = most;
    if (!(change >= 0.0f)) turn = -turn;
    heading += turn;
    return heading;
}

// The heading turned towards another one, by at most pi per second.
static inline float TurnTowards(float heading, float to, float dt)
{
    float change = HeadingChange(heading, to);
    heading = Turn(heading, change, lbl_80406F68 * dt);
    return heading;
}

// Pulls the avatar into the grab of the gremlin for 2.3 seconds. The argument is the phase, which is written back for the
// next call.
void GremlinAttack_8014900C(AvatarInteractState* self, int thread)
{
    float heading = self->avatar->yaw;
    float goal = GrabHeading(self->mode);
    int phase = GetIntArgument(self->avatar, thread);
    switch (phase) {
    case 0:
        self->avatar->includeMask.v = kLayerNone.v;
        GrabTime(self->mode) = 2.3f;
        self->avatar->vel.Zero();
        phase = 1;
        break;
    case 1: {
        float change = HeadingChange(heading, goal);
        heading = Turn(heading, change, lbl_80406F68 * gTime.dt);
        self->avatar->yaw = heading;
        Vec3f d;
        d = GrabPos(self->mode) - self->avatar->Pos();
        self->avatar->pos += d * (gTime.dt * 2.0f);
        Approach(GrabTime(self->mode), 0.0f, gTime.dt);
        if (GrabTime(self->mode) == 0.0f) {
            phase++;
            self->avatar->pos = GrabPos(self->mode);
        }
        break;
    }
    case 2:
        self->avatar->includeMask.v = kLayerAll.v;
        self->active = 0;
        self->avatar->stepVel.Zero();
        phase = 3;
        CAvatar__StartAnimation(self->avatar, 0x100, 1, 1, thread, 1);
        break;
    }
    SetIntArgument(self->avatar, phase, thread);
}

// Moves the avatar backwards to its goal; the speed approaches 2 units per second. At the goal the move ends.
void StumbleToTarget_80149434(AvatarInteractState* self, int thread)
{
    float dt = gTime.dt;
    self->avatar->includeMask.v = kLayerNone.v;
    Vec3f d = self->mode->state.goal - self->avatar->Pos();
    Vec3f direction = d;
    direction.Normalize();
    Vec3f move = direction * self->mode->state.goalDistance * dt;
    if (move.y < 0.0f) DebugPrintf("speed.y %f \n", move.y);
    float change = dt * 3.0f;
    Approach(self->mode->state.goalDistance, 2.0f, change);
    self->avatar->vel = move;
    if (LenSq(self->avatar->vel) > LenSq(d)) {
        self->avatar->pos = self->mode->state.goal;
        self->avatar->includeMask.v = kLayerAll.v;
        self->active = 0;
        self->avatar->vel.Zero();
        self->avatar->stepVel.Zero();
        CAvatar__StartAnimation(self->avatar, 0x100, 1, 1, thread, 1);
    } else {
        self->avatar->pos += self->avatar->vel;
        float back = Yaw(direction) + lbl_80406F68;
        self->avatar->yaw = TurnTowards(self->avatar->yaw, back, dt);
    }
}
}

// The avatar does not collide with what it carries, or with the device it works.
ActorInterface* AvatarInteractState::AvatarState_v19()
{
    CSimple* actor = (CSimple*)(CActor*)avatar->carried;
    if (actor) return actor;
    actor = (CSimple*)(CActor*)avatar->unk_64DC;
    if (actor) return actor;
    return 0;
}

// The model follows the heading. When it is thrown back, the avatar falls with the gravity of its tuning.
void AvatarInteractState::Step(F32 dt)
{
    avatar->rot.SetRotY(avatar->yaw);
    if (step == INTERACT_BOUNCE_OFF) {
        avatar->vel.y = -avatar->tuning.Gravity * dt + avatar->stepVel.y;
        avatar->pos = avatar->stepPos + avatar->vel * dt;
    }
}

extern "C" {
// The avatar walks: starts the texture of the partner.
void AvatarInteractState__StartWalking(AvatarInteractState* self)
{
    ts_Actor* model = Partner(self->mode)->ts;
    if (!model->textureAnim) model->textureAnim = CreateTextureAnim(DefaultTextureSet(self));
    CAvatar* avatar = self->avatar;
    if (CurrentAnimation(avatar) != 0x3401) return;
    CAvatar__StartAnimation(avatar, 0x3402, 1, 0, 0, 1);
    TextureAnim* texture = model->textureAnim;
    if (texture) {
        texture->uSpeed = -2.0f;
        RefreshUvFlag(texture);
    }
    SendEventTo(&gEvents, EVENT_TO_ACTORS | EVENT_GO, 0, self->avatar, Partner(self->mode));
}

// The avatar stands: stops the texture of the partner.
void AvatarInteractState__StopWalking(AvatarInteractState* self)
{
    ts_Actor* model = Partner(self->mode)->ts;
    if (!model->textureAnim) model->textureAnim = CreateTextureAnim(DefaultTextureSet(self));
    CAvatar* avatar = self->avatar;
    if (CurrentAnimation(avatar) != 0x3402) return;
    CAvatar__StartAnimation(avatar, 0x3401, 1, 0, 0, 1);
    TextureAnim* texture = model->textureAnim;
    if (texture) {
        texture->uSpeed = 0.0f;
        RefreshUvFlag(texture);
    }
    SendEventTo(&gEvents, EVENT_TO_ACTORS | EVENT_STOP, 0, self->avatar, Partner(self->mode));
}
}
