// Sliding on a zipline: the mode that grabs the rope, moves the avatar along it and lets go, and its only state.
#define OWNS_80151720
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/camera.h"
#include "game/devices.h"
#include "game/engine.h"
#include "game/events.h"
#include "game/script.h"
#include "math/geom.h"

// AvatarModeZipline::flags
enum {
    ZIPLINE_FULL_SPEED = 0x80000000,
    ZIPLINE_FORWARD = 0x40000000            // the avatar faces along the rope, from its start to its end
};

enum {
    ANIM_WALL_SPLAT = 0x1C00,
    ANIM_ZIPLINE_SLIDE = 0x2500,
    ANIM_ZIPLINE_LEVEL = 0x2501,            // on a level rope, where the player moves the avatar
    ANIM_ZIPLINE_LET_GO = 0x2502
};

enum { INPUT_LET_GO = 4 };                  // index in AvatarInputMap::handlers

// What AvatarModeZipline::Save writes.
struct ZiplineSaveRecord {
    S32 ziplineKey;             // CActor::saveKey, 0 for none
    S32 lastZiplineKey;
    F32 regrabTime;
    S32 unused;
};
SIZE_CHECK(ZiplineSaveRecord, 0x10);

// Two members of AvatarModeZipline are not what their names say: `next` is the rope that was let go last, and `distance` the
// seconds until that rope can be grabbed again.

extern template struct FunctorA<AvatarZiplineState>;
extern template struct FunctorB<AvatarZiplineState>;

extern "C" {
extern Vec3f lbl_803C63D0;              // the hands from the position of the avatar, (0, 0.75, 0)
extern Vec3f lbl_803BF7A0;              // static local of AvatarModeZipline__MoveAlong
extern S32 lbl_80405BAC;                // its guard

void AvatarModeZipline__Step(AvatarModeZipline* self, float dt);
void AvatarModeZipline__AfterSteps(AvatarModeZipline* self);
void AvatarModeZipline__LetGo(AvatarModeZipline* self);
int AvatarModeZipline__Grab(AvatarModeZipline* self, CZipline* zipline);
void AvatarModeZipline__MoveAlong(AvatarModeZipline* self, float distance);
int AvatarModeZipline__GetRecordSize();

int PlayLoop(const char* name, CActor* source, S32* handle) asm("Sfx__Play3DDefault");
int SetLoopVolume(S32 handle, float volume) asm("Sound__SetHandleVolume");
int Say(AvatarVoice* voice, const char* line, int priority, float volume) asm("AvatarVoice__Say");
FollowCamera* FindFollowCamera(CameraStack* stack, int type) asm("CameraList__Find");
Vec3f* HangLoad(CZipline* zipline, const Vec3f* point, float mass) asm("CZipline__AttachLoad");
Vec3f* MoveLoad(CZipline* zipline, float distance) asm("CZipline__MoveLoad");
}

static inline Vec3f Direction(const Vec3f& from, const Vec3f& to) { return to - from; }
// The part of v along d.
static inline Vec3f Project(const Vec3f& v, const Vec3f& d) { return (d * Dot(d, v)).Ref() * (1.0f / LenSq(d)); }
// The avatar does not collide with the rope and hears when the rope is removed.
static inline void HoldZipline(CAvatar* avatar, CZipline* zipline)
{
    avatar->ignoreActor = zipline;
    if (zipline) zipline->deathEvents |= EVENT_TO_AVATARS;
}
static inline int AnimationLabel(CAvatar* avatar) { return avatar->ts->threads[TS_THREAD_ANIM]->label; }

AvatarModeZipline::AvatarModeZipline(CAvatar* avatar) : AvatarMode(avatar), state(avatar, this)
{
    zipline = 0;
    next = 0;
    distance = 0.0f;
    effect = 0;
    unk_40 = 0;
    sound = 0;
    unk_18 = 0.0f;
}

AvatarModeZipline::~AvatarModeZipline()
{
    if (sound) SfxLoop__Stop(&sound);
}

void AvatarModeZipline::Init() { state.Init(); }
void AvatarModeZipline::TuningChanged() {}
int AvatarModeZipline::AcceptsStart(Vec3f* pos, float heading) { return 0; }
void AvatarModeZipline::Place(Vec3f* pos, float heading) {}
int AvatarModeZipline::WantsControl() { return zipline != 0; }

// The avatar hangs on the rope that was grabbed. It keeps its speed along the rope and accelerates by 5 toward the end; on a
// level rope it stops and the player moves it, at most by 2.
AvatarState* AvatarModeZipline::Begin()
{
    PlayLoop("zip_line", avatar, &sound);
    unk_18 = 0.75f;
    AvatarModeZipline__MoveAlong(this, 0.0f);
    ZeroVec(avatar->angVel);
    acceleration = Direction(zipline->chain.start, zipline->chain.end);
    acceleration.Normalize();
    acceleration *= 5.0f;
    flags &= ~ZIPLINE_FULL_SPEED;
    avatar->vel = Project(avatar->vel, acceleration);
    if (zipline->level) {
        ZeroVec(acceleration);
        speed = 0.0f;
        direction = Direction(zipline->chain.start, zipline->chain.end);
        direction.Normalize();
        direction *= 2.0f;
        ZeroVec(avatar->vel);
    }
    effect = (char*)ParticleEmitter__Create("Zipline", &grip, 0, 0, 0, 0, 0, 0, -1);
    unk_44 = 2.0f;
    if (avatar->camera->stack.CurrentId() == kFollowCam) {
        FollowCamera* camera = FindFollowCamera(&gCameraMgr->stack, kFollowCam);
        unk_1C = camera->defaultHeight;
        FollowCamera__SetHeight(camera, 0, 1.75f);
        FollowCamera__SlowDown(camera, 1);
    }
    state.Begin();
    HoldZipline(avatar, zipline);
    return &state;
}

void AvatarModeZipline::End()
{
    AvatarModeZipline__LetGo(this);
    SfxLoop__Stop(&sound);
    if (effect) {
        ParticleEmitter__Kill(effect);
        effect = 0;
    }
    if (unk_40) {
        ParticleEmitter__Kill(unk_40);
        unk_40 = 0;
    }
    if (avatar->camera->stack.CurrentId() == kFollowCam) {
        FollowCamera* camera = FindFollowCamera(&gCameraMgr->stack, kFollowCam);
        FollowCamera__SetHeight(camera, 0, unk_1C);
        FollowCamera__SlowDown(camera, 1);
    }
    CAvatar__SetNoCollideActor((char*)avatar, 0);
    avatar->ignoreActor = 0;
}

AvatarState* AvatarModeZipline::Continue()
{
    HoldZipline(avatar, zipline);
    return &state;
}

// Counts down the time until the last rope can be grabbed again.
void AvatarModeZipline::Update(F32 dt)
{
    if (distance == 0.0f) return;
    distance -= dt;
    if (distance < 0.0f) {
        distance = 0.0f;
        next = 0;
    }
}

extern "C" {
// Moves the avatar along the rope. On a level rope the velocity is `direction` times `speed`, from the stick. Otherwise the
// avatar accelerates up to 8, and the sound follows its speed.
void AvatarModeZipline__Step(AvatarModeZipline* self, float dt)
{
    if (!self->zipline) return;
    int back = 0;
    if (self->zipline->level) {
        self->avatar->vel = self->direction * self->speed;
        back = self->speed < 0.0f;
        if (!(self->flags & ZIPLINE_FORWARD)) {
            Negate(self->avatar->vel);
            back = back == 1 ? 0 : 1;
        }
    } else if (!(self->flags & ZIPLINE_FULL_SPEED)) {
        self->avatar->vel = self->avatar->stepVel + self->acceleration * dt;
        if (LenSq(self->avatar->vel) >= 64.0f) {
            NormFast(self->avatar->vel);
            self->avatar->vel *= 8.0f;
            self->flags |= ZIPLINE_FULL_SPEED;
        }
        SetLoopVolume(self->sound, LenSq(self->avatar->vel) * (1.0f / 64.0f));
    }
    self->avatar->pos = self->avatar->stepPos + self->avatar->vel * dt;
    float moved = (self->avatar->stepPos - self->avatar->pos).Length();
    if (back) moved = -moved;
    AvatarModeZipline__MoveAlong(self, moved);
}

// After the steps of a frame: the avatar shouts after 0.75 seconds, and smoke starts after 2 seconds if it is at full speed.
void AvatarModeZipline__AfterSteps(AvatarModeZipline* self)
{
    if (self->unk_18 > 0.0f) {
        self->unk_18 -= gTime.dt;
        if (!(self->unk_18 > 0.0f)) Say(&self->avatar->voice, "zipline_voice", 1, 1.0f);
    }
    if (self->unk_44 > 0.0f && (self->flags & ZIPLINE_FULL_SPEED)) {
        self->unk_44 -= gTime.dt;
        if (!(self->unk_44 > 0.0f))
            self->unk_40 = (char*)ParticleEmitter__Create("Zipline_Smoke", &self->grip, 0, 0, 0, 0, 0, 0, -1);
    }
}

// Lets go of the rope. The avatar takes some of the swing with it and cannot grab the same rope for half a second.
void AvatarModeZipline__LetGo(AvatarModeZipline* self)
{
    if (!self->zipline) return;
    CAvatar* avatar = self->avatar;
    avatar->vel += *ZiplineChain__GetSwingVelocity(&self->zipline->chain);
    CZipline__Release((char*)self->zipline);
    self->next = self->zipline;
    self->distance = 0.5f;
    if (CProtagonist__GetParent(self->avatar)) CProtagonist__AttachTo(self->avatar, 0);
    self->zipline = 0;
}

// Grabs a rope that the avatar touches, unless it has just let go of it. Returns whether it did.
int AvatarModeZipline__TryGrab(AvatarModeZipline* self, CZipline* zipline)
{
    if (zipline == self->next && self->distance != 0.0f) return 0;
    return AvatarModeZipline__Grab(self, zipline);
}

// Grabs a rope if the hands are within 1 of it. The avatar faces along the rope; on a level rope it may also face the other
// way, if that is nearer to its heading.
int AvatarModeZipline__Grab(AvatarModeZipline* self, CZipline* zipline)
{
    PORT_TEMP(Vec3f, hands)(lbl_803C63D0 * self->avatar->rot + self->avatar->pos);
    if (!CZipline__CanGrab(zipline, &hands, 1.0f)) return 0;
    CAvatar* avatar = self->avatar;
    self->zipline = zipline;
    avatar->pos = *HangLoad(zipline, &avatar->pos, 20.0f);
    CProtagonist__AttachTo(self->avatar, self->zipline);
    float yaw = self->zipline->chain.yaw;
    self->flags |= ZIPLINE_FORWARD;
    if (self->zipline->level) {
        float back = Abs(WrapPi(self->avatar->yaw - (yaw + lbl_80406F68)));
        float forward = Abs(WrapPi(self->avatar->yaw - yaw));
        if (back < forward) {
            yaw = WrapPi(yaw + lbl_80406F68);
            self->flags &= ~ZIPLINE_FORWARD;
        }
    }
    self->avatar->yaw = yaw;
    self->avatar->rot.SetRotY(self->avatar->yaw);
    return 1;
}

// Moves the load along the rope and places the avatar below it, tilted with the swing of the rope.
void AvatarModeZipline__MoveAlong(AvatarModeZipline* self, float distance)
{
    if (!self->zipline) return;
    self->grip = *MoveLoad(self->zipline, distance);
    float roll = self->zipline->chain.swingAngle;
    if (!(self->flags & ZIPLINE_FORWARD)) roll = -roll;
    self->avatar->rot.SetRotZ(roll);
    self->avatar->rot.RotateY(self->avatar->yaw);
    if (!lbl_80405BAC) {
        lbl_803BF7A0.Set(0.0f, -0.75f, 0.0f);
        lbl_80405BAC = 1;
    }
    self->avatar->pos = self->grip + lbl_803BF7A0 * self->avatar->rot;
}

// Size of the save record in bytes.
int AvatarModeZipline__GetRecordSize() { return sizeof(ZiplineSaveRecord); }
}

int AvatarModeZipline::GetSaveSize() { return AvatarModeZipline__GetRecordSize(); }

int AvatarModeZipline::Save(void* data, int save)
{
    ZiplineSaveRecord* record = (ZiplineSaveRecord*)data;
    if (save) {
        record->ziplineKey = 0;
        record->lastZiplineKey = 0;
        record->regrabTime = distance;
        if (zipline) record->ziplineKey = zipline->saveKey;
        if (next) record->lastZiplineKey = next->saveKey;
    } else {
        distance = record->regrabTime;
        if (record->ziplineKey) zipline = (CZipline*)CActorMgr__FindBySaveKey(record->ziplineKey);
        if (record->lastZiplineKey) next = (CZipline*)CActorMgr__FindBySaveKey(record->lastZiplineKey);
        AvatarModeZipline__Grab(this, zipline);
        Begin();
    }
    return AvatarModeZipline::GetSaveSize();
}

AvatarZiplineState::AvatarZiplineState(CAvatar* avatar, AvatarModeZipline* mode)
    : AvatarState(avatar),
      mode(mode),
      on_F4(this, &AvatarZiplineState::On_80154BA0),
      on_104(this, &AvatarZiplineState::On_80154BCC)
{
}

void AvatarZiplineState::Init()
{
    AvatarInputMap& map = inputs;
    map.handlers[INPUT_LET_GO][0] = &on_F4;
    map.stick = &on_104;
}

void AvatarZiplineState::Begin()
{
    if (mode->zipline->level) CAvatar__StartAnimation(avatar, ANIM_ZIPLINE_LEVEL, 0, 0, 0, 1);
    else CAvatar__StartAnimation(avatar, ANIM_ZIPLINE_SLIDE, 0, 0, 0, 1);
    AnimPlayer__SetRate((char*)&avatar->ts->players[0], 1.0f);
    CAvatar__SetInputMap(avatar, &inputs);
    unk_114 = 0;
    unk_118 = gTime.prevTime;
}

// Lets go at an end of the rope, or when the player asked for it.
void AvatarZiplineState::BeginStep(F32 dt)
{
    CZipline* zipline = mode->zipline;
    int animation = AnimationLabel(avatar);
    if (zipline && ZiplineChain__LoadAtEnd((char*)&zipline->chain)) unk_114 = 1;
    if (unk_114) {
        animation = ANIM_ZIPLINE_LET_GO;
        AvatarModeZipline__LetGo(mode);
        unk_114 = 0;
    }
    if (animation != AnimationLabel(avatar)) CAvatar__StartAnimation(avatar, (U16)animation, 0, 0, 0, 1);
}

void AvatarZiplineState::Step(F32 dt) { AvatarModeZipline__Step(mode, dt); }
void AvatarZiplineState::AfterSteps() { AvatarModeZipline__AfterSteps(mode); }

// What the avatar does not collide with: the rope.
ActorInterface* AvatarZiplineState::AvatarState_v19()
{
    CZipline* zipline = mode->zipline;
    if (!zipline) return 0;
    return (ActorInterface*)(CollisionInterface*)zipline->collision;
}

// Slides into a wall of the level: the avatar lets go and sticks flat to the wall, facing it.
void AvatarZiplineState::Touch(CActor* other, Contact* contact)
{
    if (IsType(other, kClass_Terrain)) {
        Vec3f point, normal;
        if (Contact__GetPlane(contact, &point, &normal) && !(Abs(normal.y) > 0.9f)) {
            Vec3f dir = avatar->vel;
            dir.Normalize();
            if (!(Dot(normal, dir) > -0.8f)) {
                AvatarModeZipline__LetGo(mode);
                Vec3f local = avatar->rot * (point - avatar->pos);
                avatar->yaw = Atan2(-normal.x, -normal.z);
                avatar->rot.SetRotY(avatar->yaw);
                avatar->pos = point - local * avatar->rot;
                avatar->pos += normal * 0.01f;
                ZeroVec(avatar->vel);
                AvatarSetScriptVarFloat(avatar, "sinWallAngle", Abs(normal.y), 0);
                CAvatar__StartAnimation(avatar, ANIM_WALL_SPLAT, 1, 0, 0, 1);
                avatar->roamMode.unk_2968 = 1;
            }
        }
    }
}

extern "C" {
// The button to let go, which does nothing in the first half second.
void AvatarZiplineState__OnLetGo(AvatarZiplineState* self)
{
    if (gTime.prevTime >= self->unk_118 + 0.5f) self->unk_114 = 1;
}

// The stick: x swings the rope, y moves the avatar along a level rope.
void AvatarZiplineState__OnStick(AvatarZiplineState* self, float x, float y)
{
    if (self->mode->flags & ZIPLINE_FORWARD) x = -x;
    CZipline* zipline = self->mode->zipline;
    if (zipline) ZiplineChain__Push(&zipline->chain, x);
    self->mode->speed = y;
}
}
