// Flying: the mode of an avatar in an updraft with the flight model that its four states share, and the base of these states.
#define OWNS_80151720
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/events.h"
#include "game/simple.h"
#include "math/geom.h"

// The states of AvatarModeUpdraft as they are numbered in a saved game.
enum UpdraftStateId {
    UPDRAFT_STATE_FAN = 0,
    UPDRAFT_STATE_CHICKEN = 1,
    UPDRAFT_STATE_SQUIRREL = 2,
    UPDRAFT_STATE_ARENA = 3
};

// What AvatarModeUpdraft::Save writes before the data of the state.
struct UpdraftSaveRecord {
    S32 state;                  // UpdraftStateId
    F32 yawRate;
    F32 pitch;
    F32 pitchRate;
    S32 unused[4];
};
SIZE_CHECK(UpdraftSaveRecord, 0x20);

enum { ANIM_HIT_IN_ARENA = 0x6D00 };

// Event number: a flying avatar touched the receiver. The data is the avatar.
enum { kEventTouchedInFlight = 0x014 };

extern template struct LazyValue<AvatarModeUpdraft, AvatarUpdraft>;

extern "C" {
extern F32 lbl_80406F70;                // pi / 2
float asinf(float);

void AvatarModeUpdraft__BeginStep(AvatarModeUpdraft* self);
void AvatarModeUpdraft__Step(AvatarModeUpdraft* self, float dt);
float AvatarModeUpdraft__Approach(AvatarModeUpdraft* self, float current, float goal, float timeConstant, float dt);
int AvatarModeUpdraft__GetRecordSize(AvatarModeUpdraft* self);
int AvatarModeUpdraft__GetStateId(AvatarModeUpdraft* self);
void AvatarModeUpdraft__SetStateId(AvatarModeUpdraft* self, int state);

void SendEvent(CEventDispatcher* events, int id, void* data, void* sender, EventHandler* to) asm("CEventDispatcher__Send");
}

AvatarModeUpdraft::AvatarModeUpdraft(CAvatar* avatar)
    : AvatarMode(avatar), fan(avatar, this), squirrel(avatar, this), chicken(avatar, this), arena(avatar, this)
{
}

// Gives the avatar its updraft value, which starts as "none".
void AvatarModeUpdraft::Init()
{
    Vec3f zero(0.0f, 0.0f, 0.0f);
    updraft.Init(this, &AvatarModeUpdraft::ComputeUpdraft);
    avatar->updraft = &updraft;
    AvatarUpdraft none;
    none.strength = -1.0f;
    none.bottom = 0.0f;
    none.top = 0.0f;
    none.pos = zero;
    avatar->updraft->Set(&none);
    fixedVelocity = 0;
    velocity.Set(0.0f, 0.0f, 0.0f);
    fan.Init();
    chicken.Init();
    squirrel.Init();
    arena.Init();
}

void AvatarModeUpdraft::TuningChanged()
{
    fan.TuningChanged();
    squirrel.TuningChanged();
    arena.TuningChanged();
}

int AvatarModeUpdraft::AcceptsStart(Vec3f* pos, float heading) { return WantsControl(); }

// Puts the avatar at rest at a place.
void AvatarModeUpdraft::Place(Vec3f* pos, float heading)
{
    avatar->yaw = WrapPi(heading);
    avatar->rot.SetRotY(avatar->yaw);
    avatar->pos = *pos;
    avatar->vel.Set(0.0f, 0.0f, 0.0f);
    avatar->angVel.Set(0.0f, 0.0f, 0.0f);
}

// Is there an updraft?
int AvatarModeUpdraft::WantsControl()
{
    AvatarUpdraft found;
    avatar->updraft->Get(&found);
    return found.strength >= 0.0f;
}

// Takes heading and pitch from the direction the avatar faces; straight up or down the heading comes from its up axis. The
// guise chooses the state.
AvatarState* AvatarModeUpdraft::Begin()
{
    Vec3f dir;
    dir = avatar->rot.Fwd();
    if (Y(dir) > 0.9999f) {
        pitch = -lbl_80406F70;
        dir = avatar->rot.Up();
        Negate(dir);
    } else if (Y(dir) < -0.9999f) {
        pitch = lbl_80406F70;
        dir = avatar->rot.Up();
    } else {
        pitch = asinf(-Y(dir));
    }
    avatar->yaw = Yaw(dir);
    bank = 0.0f;
    bankRate = 0.0f;
    bankTo.want = 0.0f;
    bankTo.timeConstant = 0.0f;
    pitchRate = 0.0f;
    pitchTo.want = 0.0f;
    pitchTo.timeConstant = 0.0f;
    yawTo.want = 0.0f;
    yawRate = 0.0f;
    if (avatar->inventory->Has(AVATAR_ITEM_CHICKEN_SUIT)) next = &chicken;
    else if (avatar->inventory->Has(AVATAR_ITEM_SQUIRREL)) next = &squirrel;
    else next = &arena;
    state = next;
    state->Begin();
    return state;
}

void AvatarModeUpdraft::End()
{
    state->End();
    CAvatar__SetNoCollideActor((char*)avatar, 0);
}

// Changes the state when the guise has changed. The choice of the chicken state has no effect, since the second test
// always replaces it (Begin has an else there).
AvatarState* AvatarModeUpdraft::Continue()
{
    if (avatar->inventory->Has(AVATAR_ITEM_CHICKEN_SUIT)) next = &chicken;
    if (avatar->inventory->Has(AVATAR_ITEM_SQUIRREL)) next = &squirrel;
    else next = &arena;
    if (next != state) {
        state->End();
        next->Begin();
        state = next;
    }
    return state;
}

extern "C" {
// Start of a step: keeps the rates and angles that the step starts from.
void AvatarModeUpdraft__BeginStep(AvatarModeUpdraft* self)
{
    self->oldYawRate = self->yawRate;
    self->oldPitch = self->pitch;
    self->oldPitchRate = self->pitchRate;
    self->oldBank = self->bank;
    self->oldBankRate = self->bankRate;
}

// One step of the flight model. Heading, pitch and bank approach their goals, given as an angle or as a rate; pitch and bank
// stay within a quarter turn when a rate drives them. A turn also banks the body. The velocity approaches the wanted speed
// along the heading and the wanted climb, then the avatar moves.
void AvatarModeUpdraft__Step(AvatarModeUpdraft* self, float dt)
{
    float step;
    if (self->yawTo.byAngle) {
        step = AvatarModeUpdraft__Approach(self, 0.0f, WrapPi(self->yawTo.want - self->avatar->stepYaw), self->yawTo.timeConstant, dt);
        if (!IsZero(dt, step)) self->yawRate = step / dt;
        else self->yawRate = 0.0f;
    } else {
        self->yawRate = AvatarModeUpdraft__Approach(self, self->oldYawRate, self->yawTo.want, self->yawTo.timeConstant, dt);
        step = self->yawRate * dt;
    }
    self->avatar->yaw = WrapPi(self->avatar->stepYaw + step);

    if (self->pitchTo.byAngle) {
        self->pitch = AvatarModeUpdraft__Approach(self, self->oldPitch, self->pitchTo.want, self->pitchTo.timeConstant, dt);
        step = self->pitch - self->oldPitch;
        if (!IsZero(dt, step)) self->pitchRate = step / dt;
        else self->pitchRate = 0.0f;
    } else {
        self->pitchRate = AvatarModeUpdraft__Approach(self, self->oldPitchRate, self->pitchTo.want, self->pitchTo.timeConstant, dt);
        self->pitch = self->oldPitch + self->pitchRate * dt;
        if (self->pitch < -lbl_80406F70) {
            self->pitch = -lbl_80406F70;
            self->pitchRate = 0.0f;
        } else if (self->pitch > lbl_80406F70) {
            self->pitch = lbl_80406F70;
            self->pitchRate = 0.0f;
        }
    }

    if (self->bankTo.byAngle) {
        self->bank = AvatarModeUpdraft__Approach(self, self->oldBank, self->bankTo.want, self->bankTo.timeConstant, dt);
        step = self->bank - self->oldBank;
        if (!IsZero(dt, step)) self->bankRate = step / dt;
        else self->bankRate = 0.0f;
    } else {
        self->bankRate = AvatarModeUpdraft__Approach(self, self->oldBankRate, self->bankTo.want, self->bankTo.timeConstant, dt);
        self->bank = self->oldBank + self->bankRate * dt;
        if (self->bank < -lbl_80406F70) {
            self->bank = -lbl_80406F70;
            self->bankRate = 0.0f;
        } else if (self->bank > lbl_80406F70) {
            self->bank = lbl_80406F70;
            self->bankRate = 0.0f;
        }
    }

    Mat33 heading, pitching, banking;
    banking.SetRotZ(self->bank - self->yawRate);
    heading.SetRotY(self->avatar->yaw);
    pitching.SetRotX(self->pitch);
    self->avatar->rot.Assign(banking * pitching * heading);
    self->avatar->angVel = heading.Right();
    self->avatar->angVel *= self->pitchRate;
    Vec3f turn(0.0f, self->yawRate, 0.0f);
    self->avatar->angVel += self->avatar->rot * turn;

    if (self->fixedVelocity) {
        Vec3f wanted = heading.Fwd();
        wanted *= self->speed;
        self->avatar->vel = self->velocity;
        self->avatar->vel.y = AvatarModeUpdraft__Approach(self, self->avatar->stepVel.y, self->climb, self->climbTimeConstant, dt);
    } else {
        Vec3f wanted = heading.Fwd();
        wanted *= self->speed;
        self->avatar->vel.x = AvatarModeUpdraft__Approach(self, self->avatar->stepVel.x, wanted.x, self->speedTimeConstant, dt);
        self->avatar->vel.y = AvatarModeUpdraft__Approach(self, self->avatar->stepVel.y, self->climb, self->climbTimeConstant, dt);
        self->avatar->vel.z = AvatarModeUpdraft__Approach(self, self->avatar->stepVel.z, wanted.z, self->speedTimeConstant, dt);
    }
    self->avatar->pos += self->avatar->vel * dt;
}

// Value after dt seconds on the way from current to goal: the mean of both, weighted with the time constant and dt.
float AvatarModeUpdraft__Approach(AvatarModeUpdraft* self, float current, float goal, float timeConstant, float dt)
{
    float total = timeConstant + dt;
    float sum = current * timeConstant + goal * dt;
    if (!IsZero(total, sum)) return sum / total;
    return 0.0f;
}

// AvatarModeUpdraft::ComputeUpdraft: the value stays as it was set.
void AvatarModeUpdraft__ComputeUpdraft(AvatarModeUpdraft* self) { self->updraft.valid = 1; }

// Size of the save record without the data of the state, in bytes.
int AvatarModeUpdraft__GetRecordSize(AvatarModeUpdraft* self) { return sizeof(UpdraftSaveRecord); }
}

int AvatarModeUpdraft::GetSaveSize()
{
    int size = AvatarModeUpdraft__GetRecordSize(this);
    return size + state->GetSaveSize();
}

int AvatarModeUpdraft::Save(void* data, int save)
{
    UpdraftSaveRecord* record = (UpdraftSaveRecord*)data;
    if (save) {
        record->state = AvatarModeUpdraft__GetStateId(this);
        record->yawRate = yawRate;
        record->pitch = pitch;
        record->pitchRate = pitchRate;
    } else {
        AvatarModeUpdraft__SetStateId(this, record->state);
        yawRate = record->yawRate;
        pitch = record->pitch;
        pitchRate = record->pitchRate;
    }
    AvatarUpdraftState* current = state;
    current->Save((char*)data + AvatarModeUpdraft__GetRecordSize(this), save);
    return AvatarModeUpdraft::GetSaveSize();
}

extern "C" {
// Number of the state that runs (UpdraftStateId).
int AvatarModeUpdraft__GetStateId(AvatarModeUpdraft* self)
{
    AvatarUpdraftState* state = self->state;
    if (state == &self->chicken) return UPDRAFT_STATE_CHICKEN;
    if (state == &self->squirrel) return UPDRAFT_STATE_SQUIRREL;
    if (state == &self->fan) return UPDRAFT_STATE_FAN;
    if (state == &self->arena) return UPDRAFT_STATE_ARENA;
    return UPDRAFT_STATE_FAN;
}

// Selects a state by its number without starting it.
void AvatarModeUpdraft__SetStateId(AvatarModeUpdraft* self, int state)
{
    switch (state) {
    case UPDRAFT_STATE_CHICKEN:
        self->next = &self->chicken;
        break;
    case UPDRAFT_STATE_SQUIRREL:
        self->next = &self->squirrel;
        break;
    case UPDRAFT_STATE_FAN:
        self->next = &self->fan;
        break;
    case UPDRAFT_STATE_ARENA:
        self->next = &self->arena;
        break;
    }
    self->state = self->next;
}
}

// Only hits in the arena hurt.
void AvatarModeUpdraft::Hit(const Vec3f& pos, const Vec3f& dir, int kind, int a, int b, float up, float power)
{
    if (AvatarModeUpdraft__GetStateId(this) == UPDRAFT_STATE_ARENA) {
        CAvatar__AdjustHealth(avatar, -power);
        CAvatar__StartAnimation(avatar, ANIM_HIT_IN_ARENA, 0, 0, 0, 1);
    }
}

void AvatarModeUpdraft::AvatarMode_v05() { next->AvatarState_v04(); }

// The avatar touched something: tells it if it is a CSimple.
void AvatarModeUpdraft::AvatarModeUpdraft_v14(void* other)
{
    if (IsType(other, kClass_Simple))
        SendEvent(&gEvents, EVENT_TO_ACTORS | kEventTouchedInFlight, avatar, this, (CSimple*)other);
}

AvatarUpdraftState::AvatarUpdraftState(CAvatar* avatar, AvatarModeUpdraft* mode) : AvatarState(avatar) { this->mode = mode; }

void AvatarUpdraftState::Begin() { CAvatar__SetInputMap(avatar, &inputs); }
void AvatarUpdraftState::Think() {}
void AvatarUpdraftState::BeginStep(F32 dt) { AvatarModeUpdraft__BeginStep(mode); }
void AvatarUpdraftState::Step(F32 dt) { AvatarModeUpdraft__Step(mode, dt); }
void AvatarUpdraftState::EndStep(F32 dt) {}
void AvatarUpdraftState::AfterSteps() {}
void AvatarUpdraftState::Touch(CActor* other, Contact* contact) { mode->AvatarModeUpdraft_v14(other); }
