// The snowboard ride of the avatar: speed on a slope, landing, jumping and crashing, the controls, the saved state, and the mode
// that holds the ride.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/camera.h"
#include "game/level.h"
#include "game/snowboard.h"
#include "game/world.h"
#include "math/geom.h"

// The avatar stands sideways on the board: velocity.x is the speed along the board, velocity.z the speed across it.

// AvatarBoardState::slopeFlags: directions in which the slope pulls with unk_9B8 times the gravity.
enum {
    SLOPE_ALONG_BOARD = 1,
    SLOPE_ACROSS_BOARD = 2
};

// Saved state of the ride. The data of the trick tracker follows it.
struct BoardSave {
    S32 frozen;
    S32 unk_948;
    F32 unk_94C;
    F32 unk_950;
    S32 grounded;                       // 0x10
    S32 wasGrounded;
    F32 totalAirTime;
    S32 slopeFlags;
    F32 steer;                          // 0x20
    F32 yawRate;
    F32 unk_9A4;
    F32 airTilt;
    F32 pitch;                          // 0x30
    F32 roll;
    F32 railTime;
    F32 railPosition;
    F32 airTime;                        // 0x40
    S32 canFlip;
    S32 flipped;
    F32 boostTime;
    F32 adrenaline;                     // 0x50
    F32 boostStrength;
    S32 feathers;
    F32 maxLean;
    F32 bodyLean;                       // 0x60
    Vec3f modelAngles;                 // 0x64
    Vec3f velocity;                     // 0x70
};
SIZE_CHECK(BoardSave, 0x7C);

extern "C" {
int IsHeld(AvatarInput* input, int button) asm("AvatarInput__IsHeld");
int IsPressed(AvatarInput* input, int button) asm("AvatarInput__IsPressed");
void GetStick(AvatarInput* input, F32* x, F32* y) asm("AvatarInput__GetStick");
void GetCStick(AvatarInput* input, F32* x, F32* y) asm("AvatarInput__GetCStick");
void SetScriptVarInt_BoardRide(CAvatar* avatar, const char* name, int value, int thread) asm("CActor__SetAnimScriptVarInt");
void ReturnInt(CAvatar* avatar, int value, int thread) asm("AvatarPushInt");
void StartLoop(const char* name, S32* sound) asm("Sfx__Play2DDefault");
int PlaySound_BoardRide(const char* name, CAvatar* source, S32* sound) asm("Sfx__Play3DDefault");
BoardCamera* FindCamera_BoardRide(CameraStack* stack, int type) asm("CameraStack__Find");
CWorld* GetWorld() asm("CWorld__GetInstance");
}

// Normal of the ground under the middle of the board, the fourth of the seven probes.

static inline int AnimationKind(CAvatar* avatar) { return (U8)avatar->ts->threads[TS_THREAD_ANIM]->label; }

static inline void MulZ(Vec3f& v, float k) { v.z *= k; }

// Moves v towards 0 by rate * dt.
static inline void Slow(F32& v, float rate, float dt)
{
    if (v == 0.0f) return;
    if (v < 0.0f) {
        v += rate * dt;
        if (v > 0.0f) v = 0.0f;
    } else {
        v -= rate * dt;
        if (v < 0.0f) v = 0.0f;
    }
}
static inline void SlowZ(Vec3f& v, float rate, float dt)
{
    if (v.z == 0.0f) return;
    if (v.z < 0.0f) {
        v.z += rate * dt;
        if (v.z > 0.0f) v.z = 0.0f;
    } else {
        v.z -= rate * dt;
        if (v.z < 0.0f) v.z = 0.0f;
    }
}

extern "C" {
// Speed on the ground: the pull of the slope along and across the board (angles below 8 degrees do not count), friction, a crash if
// the board hits something at a speed above 10, and the speed limit, which falls while the avatar is down.
void AvatarBoardState__UpdateGroundSpeed(AvatarBoardState* self, float dt)
{
    if (!self->grounded) return;
    if (AnimationKind(self->avatar) == BOARD_KIND_CRASH || self->avatar->healthState == 3) {
        self->velocity.x *= 0.9f;
        MulZ(self->velocity, 0.9f);
        self->maxSpeed -= dt * 20.0f;
        if (self->maxSpeed < 0.5f) self->maxSpeed = 0.5f;
    }
    float gravity = self->gravity;
    if (self->velocity.x > 0.0f && (self->slopeFlags & SLOPE_ALONG_BOARD)) gravity *= self->unk_9B8;
    float pull = dt * sinf(self->slopePitch * kDegToRad) * -gravity * (1.0f / 150.0f);
    float gain = pull * self->slope;
    if (Abs(self->slopePitch) > 8.0f || Abs(self->velocity.x) > 5.0f) self->velocity.x += gain;
    if (self->slipping) {
        if (Abs(self->slopeRoll) > 8.0f) {
            gravity = self->gravity;
            if (Z(self->velocity) > 0.0f && (self->slopeFlags & SLOPE_ACROSS_BOARD)) gravity *= self->unk_9B8;
            float speed = Z(self->velocity);
            float pull = dt * sinf(self->slopeRoll * kDegToRad) * -gravity * (1.0f / 150.0f);
            SetZ(self->velocity, speed + pull * self->slope);
        }
    } else {
        MulZ(self->velocity, 0.9f);
    }
    float friction = self->friction;
    if (self->grounded) SlowZ(self->velocity, friction, dt);
    if (self->grounded) Slow(self->velocity.x, friction, dt);
    if (self->crash && Abs(self->velocity.x) > 10.0f) {
        if (AnimationKind(self->avatar) != BOARD_KIND_CRASH) {
            if (self->avatar->healthState != 3) CAvatar__StartAnimation(self->avatar, BOARD_ANIM_CRASH, 0, 0, 0, 1);
            float power = Abs(self->velocity.x) / self->maxSpeed;
            if (power > 1.0f) power = 1.0f;
            AvatarBoardState__Crash(self, power * 6.0f);
        }
    }
    if (Abs(self->velocity.x) > self->maxSpeed) {
        if (self->velocity.x > 0.0f) self->velocity.x = self->maxSpeed;
        else self->velocity.x = -self->maxSpeed;
    }
    if (!(self->boostTime > 0.0f) && self->grounded && self->tracker.trickSet != gNormalTricks) {
        AvatarTrickTracker__ClearTricks(&self->tracker);
        AvatarTrickTracker__AddTricks(&self->tracker, gNormalTricks);
        self->tracker.trickSet = gNormalTricks;
    }
}
}

// Starts the ride: clears the counters, sets the limits, restarts the trick tracker, starts the sounds of the wind and
// hides the Thwark.
void AvatarBoardState::Begin()
{
    frozen = 0;
    wasGrounded = 0;
    grounded = 0;
    MotionBlur__Reset(&gDisplayShake);
    boosting = 0;
    boostTime = 0.0f;
    unk_A1C = 0.0f;
    unk_A20 = 0.0f;
    unk_A24 = 0.0f;
    adrenaline = 0.0f;
    SfxLoop__Stop(&sounds[BOARD_LOOP_TURBO]);
    isJujuJunior = 0;
    Bone* bone;
    if (Skeleton__FindBoneByName(avatar->ts->skeleton, &bone, "jujujuniorsnowb")) isJujuJunior = 1;
    bodyLean = 0.0f;
    maxLean = kDegToRad * 60.0f;
    friction = 0.25f;
    maxSpeed = 20.0f;
    AvatarTrickTracker* tricks = &tracker;
    AvatarTrickTracker__Reset(tricks, 0);
    tricks->enabled = 1;
    int score2 = featherMultiplier2, score3 = featherMultiplier3, score4 = featherMultiplier4;
    tricks->multiplier2Score = score2;
    tricks->multiplier3Score = score3;
    tricks->multiplier4Score = score4;
    hopDelay = 0.0f;
    if (avatar->turboTrailEmitter) Emitter__Deactivate(avatar->turboTrailEmitter);
    surfaceType = CSurfaceTable__FindType(gAvatarSurfaceTypes, "DaveSnow", -1);
    if (!Sound__IsHandlePlaying(sounds[BOARD_LOOP_WIND])) StartLoop("icywind_l", &sounds[BOARD_LOOP_WIND]);
    if (!Sound__IsHandlePlaying(sounds[BOARD_LOOP_WIND2])) StartLoop("icywind2_l", &sounds[BOARD_LOOP_WIND2]);
    SetScriptVarInt_BoardRide(avatar, "onGround", 0, 0);
    CAvatar__SetInputMap(avatar, &inputs);
    AvatarBoardState_v31();
    CAvatar__StartAnimation(avatar, BOARD_ANIM_STAND, 1, 1, 0, 1);
    justBegan = 1;
    avatar->forceAnimation = 1;
    AvatarTrickTracker__Clear(tricks);
    tricks->speed = 1.0f;
    AvatarTrickTracker__AddTricks(tricks, gNormalTricks);
    tracker.trickSet = gNormalTricks;
    CActor__ShowBone(avatar, avatar->thwarkBone, 0);
}

void AvatarBoardState::End()
{
    AvatarTrickTracker__Clear(&tracker);
    if (sounds[BOARD_LOOP_WIND]) SfxLoop__Stop(&sounds[BOARD_LOOP_WIND]);
    if (sounds[BOARD_LOOP_WIND2]) SfxLoop__Stop(&sounds[BOARD_LOOP_WIND2]);
    if (sounds[BOARD_LOOP_POWDER]) SfxLoop__Stop(&sounds[BOARD_LOOP_POWDER]);
    if (sounds[BOARD_LOOP_ROCK]) SfxLoop__Stop(&sounds[BOARD_LOOP_ROCK]);
    if (sounds[BOARD_LOOP_3]) SfxLoop__Stop(&sounds[BOARD_LOOP_3]);
    if (sounds[BOARD_LOOP_RAIL]) SfxLoop__Stop(&sounds[BOARD_LOOP_RAIL]);
    if (sounds[BOARD_LOOP_GLIDE]) SfxLoop__Stop(&sounds[BOARD_LOOP_GLIDE]);
    if (sounds[BOARD_LOOP_TURBO]) SfxLoop__Stop(&sounds[BOARD_LOOP_TURBO]);
}

void AvatarBoardState::AvatarBoardState_v31() {}

extern "C" {
#ifdef WHOLE_UNIT
// Not in retail: its linker dropped what nothing calls, but kept the constants. What the code did with them is a guess.
void AvatarBoardState__Dropped1(AvatarBoardState* s)
{
    if (s->adrenaline < 0.0f) s->adrenaline = 0.0f;
    if (s->adrenaline > 1.0f) s->adrenaline = 1.0f;
}
#endif

// The board leaves the ground: ends the ride on a rail, stops the sounds of the ground, plays that of the jump and lifts the camera.
void AvatarBoardState__LeaveGround(AvatarBoardState* self)
{
    AvatarTrickTracker* tricks = &self->tracker;
    if (tricks->state == RAIL_RIDING) {
        tricks->state = RAIL_LEAVING;
        tricks->rail = 0;
        SfxLoop__Stop(&self->sounds[BOARD_LOOP_RAIL]);
        CAvatar__StartAnimation(self->avatar, BOARD_ANIM_LEAVE_RAIL, 0, 0, 0, 1);
    }
    SfxLoop__Stop(&self->sounds[BOARD_LOOP_POWDER]);
    SfxLoop__Stop(&self->sounds[BOARD_LOOP_ROCK]);
    SfxLoop__Stop(&self->sounds[BOARD_LOOP_GLIDE]);
    PlaySound_BoardRide("jump", self->avatar, 0);
    BoardCamera__StartRise(FindCamera_BoardRide(&self->avatar->camera->stack, kBoardCam));
}

// The board comes down: a part of the falling speed becomes speed along and across the board, by how far these point down the slope.
// On flat ground and on a rail it is a fifth of the falling speed. Then starts the sounds of the ground and lowers the camera.
void AvatarBoardState__Land(AvatarBoardState* self)
{
    if (AnimationKind(self->avatar) != BOARD_KIND_CRASH) {
        Vec3f up, along, downhill, vel, across, level;
        along = AvatarBoardState__GetFront(self);
        across = AvatarBoardState__GetSide(self);
        vel = AvatarBoardState__GetWorldVelocity(self, 0);
        if (Dot(vel, vel) < 0.001f) vel = along;
        else NormFast(vel);
        if (Y(self->velocity) < 0.0f) {
            up.Set(0.0f, 1.0f, 0.0f);
            if (self->tracker.state == RAIL_RIDING) {
                if (!(self->velocity.x < 0.0f)) self->velocity.x += Abs(Y(self->velocity)) * 0.2f;
                else self->velocity.x -= Abs(Y(self->velocity)) * 0.2f;
            } else {
                float share;
                if (Dot(self->groundNormals[3], up) > 0.995f) {
                    if (!(self->velocity.x < 0.0f)) downhill = along;
                    else downhill = -along;
                    share = 0.2f;
                } else {
                    level = Cross(up, self->groundNormals[3]);
                    downhill = Cross(level, self->groundNormals[3]);
                    share = Dot(vel, downhill);
                }
                float x = Abs(Dot(along, downhill));
                float z = Abs(Dot(across, downhill));
                share *= Abs(Y(self->velocity));
                float sum = x + z;
                if (sum > 0.001f) {
                    float inv = 1.0f / sum;
                    x *= inv;
                    z *= inv;
                    x *= share;
                    z *= share;
                    if (self->tracker.state != RAIL_RIDING) {
                        if (x > 0.0f) {
                            if (Dot(along, downhill) < 0.0f) x = -x;
                        } else if (Dot(along, downhill) > 0.0f) x = -x;
                    }
                    self->velocity.x += x;
                    if (self->velocity.x > self->maxSpeed) self->velocity.x = self->maxSpeed;
                    else if (self->velocity.x < -self->maxSpeed) self->velocity.x = -self->maxSpeed;
                    if (self->tracker.state != RAIL_RIDING) {
                        if (z > 0.0f) {
                            if (Dot(across, downhill) < 0.0f) z = -z;
                        } else if (Dot(across, downhill) > 0.0f) z = -z;
                        if (z > 10.0f) z = 10.0f;
                        if (z < -10.0f) z = -10.0f;
                        AddZ(self->velocity, z);
                    }
                }
            }
        }
    }
    self->driftInput = 0.0f;
    PlaySound_BoardRide("landing", self->avatar, 0);
    if (!Sound__IsHandlePlaying(self->sounds[BOARD_LOOP_POWDER]))
        Sfx__Play3D("powder_L", self->avatar, 0.25f, 0.0f, &self->sounds[BOARD_LOOP_POWDER]);
    if (!Sound__IsHandlePlaying(self->sounds[BOARD_LOOP_ROCK]))
        Sfx__Play3D("Rock_grind", self->avatar, 0.25f, 0.0f, &self->sounds[BOARD_LOOP_ROCK]);
    if (!Sound__IsHandlePlaying(self->sounds[BOARD_LOOP_GLIDE]))
        Sfx__Play3D("glide_L", self->avatar, 0.0f, 0.0f, &self->sounds[BOARD_LOOP_GLIDE]);
    BoardCamera__EndRise(FindCamera_BoardRide(&self->avatar->camera->stack, kBoardCam));
}

// Crash: ends the turbo, plays the effects, drops the running trick and shows the air time in red. The power is not used.
void AvatarBoardState__Crash(AvatarBoardState* self, float power)
{
    self->boostTime = 0.0f;
    if (self->adrenaline < 0.0f) self->adrenaline = 0.0f;
    if (self->slipping) {
        Sfx__Play3D("wipeout_rocks", self->avatar, 1.0f, 0.0f, 0);
    } else {
        Sfx__Play3D("wipeout_snow", self->avatar, 1.0f, 0.0f, 0);
        ParticleEffect__Spawn("SB_Snow_Burst", &self->avatar->CActor::pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    }
    AvatarTrickTracker__Fail(&self->tracker);
    TextItem* text = &self->scoreText;
    self->airTime = 0.0f;
    text->MenuItem::SetColorRGBA8(0xff, 0x20, 0x20, 0xff);
    text->MenuItem::Draw();
    self->scoreTextTime = 0.0f;
}

// Script function of the jump animation: tells it whether the board is on the ground, if it was in the air for less than half a second.
void BoardJumpLaunch(AvatarBoardState* self)
{
    if (self->airTime < 0.5f) {
        if (self->grounded) ReturnInt(self->avatar, 1, 0);
        else ReturnInt(self->avatar, 0, 0);
    }
}

// Stick handler: steering and lean from the main stick, the drift in the air from the C stick and two buttons.
void AvatarBoardState__OnStick(AvatarBoardState* self, float x, float y)
{
    Avatar__GetInputLength(x, y);
    float angle = Avatar__GetInputAngleRadians(x, y);
    GetStick(self->avatar->input, &self->stickX, &self->stickY);
    self->driftInput = 0.0f;
    if (IsHeld(self->avatar->input, BOARD_INPUT_L)) self->driftInput -= 1.0f;
    if (IsHeld(self->avatar->input, BOARD_INPUT_R)) self->driftInput += 1.0f;
    F32 cx, cy;
    GetCStick(self->avatar->input, &cx, &cy);
    self->driftInput += cx;
    self->steer = -WrapPi(angle);
    if (self->grounded) self->yawRate = -x * self->maxLean;
    else self->yawRate = 0.0f;
    self->bodyLean = self->stickX;
    if (self->bodyLean == 0.0f || !self->grounded) self->maxLean = kDegToRad * 60.0f;
}

// Handler of the jump button, pressed and released: the board jumps when the button is let go. Up to half a second after the board
// left the ground the jump still gives it speed.
void AvatarBoardState__OnJumpButton(AvatarBoardState* self)
{
    CAvatar* avatar = self->avatar;
    S16 label = avatar->ts->threads[TS_THREAD_ANIM]->label;
    if (!IsHeld(avatar->input, AVATAR_INPUT_A)) {
        U8 kind = (U8)label;
        if (kind == BOARD_KIND_CROUCH || kind == BOARD_KIND_SLOPE || kind == BOARD_KIND_GLIDE || kind == BOARD_KIND_RAIL) {
            if (self->jumpArmed) {
                CAvatar__StartAnimation(self->avatar, BOARD_ANIM_JUMP, 0, 0, 0, 1);
                if (self->airTime < 0.5f) {
                    Vec3f* avatarVel = &self->avatar->vel;
                    Vec3f* vel = &self->velocity;
                    float speed = 8.0f;
                    avatarVel->y += speed;
                    vel->y += speed;
                    self->canFlip = 1;
                    BoardCamera__StartRise(FindCamera_BoardRide(&self->avatar->camera->stack, kBoardCam));
                }
                self->grounded = 0;
            }
        }
    }
    if (IsPressed(self->avatar->input, AVATAR_INPUT_A)) self->jumpArmed = 1;
    if (AvatarInput__IsReleased(self->avatar->input, AVATAR_INPUT_A)) self->jumpArmed = 0;
}

// Button handlers that do nothing.
void AvatarBoardState__IgnoreB(AvatarBoardState* self) {}
void AvatarBoardState__IgnoreInput10Pressed(AvatarBoardState* self) {}
void AvatarBoardState__IgnoreInput10Released(AvatarBoardState* self) {}
}

int AvatarBoardState::GetSaveSize() { return AvatarTrickTracker__GetSaveSize(&tracker) + sizeof(BoardSave); }

int AvatarBoardState::Save(void* data, int save)
{
    BoardSave* s = (BoardSave*)data;
    int size = GetSaveSize();
#define FIELDS(X) \
    X(frozen) X(unk_948) X(unk_94C) X(unk_950) X(grounded) X(wasGrounded) X(slopeFlags) X(steer) X(yawRate) X(unk_9A4) \
    X(airTilt) X(pitch) X(roll) X(railTime) X(railPosition) X(airTime) X(canFlip) X(flipped) X(boostTime) X(adrenaline) \
    X(boostStrength) X(feathers) X(maxLean) X(bodyLean) X(modelAngles) X(velocity) X(totalAirTime)
    if (save) {
#define X(member) s->member = member;
        FIELDS(X)
#undef X
    } else {
#define X(member) member = s->member;
        FIELDS(X)
#undef X
    }
#undef FIELDS
    AvatarTrickTracker__Save(&tracker, (TrickTrackerRecord*)(s + 1), save);
    return size;
}

// The avatar rides the board in the three board levels of the Dinky Games.
int AvatarModeBoard::WantsControl()
{
    switch (GetWorld()->setup->level) {
    case LEVEL_D_SNOW:
    case LEVEL_D_SANDAIR:
    case LEVEL_D_SNOWTRICK:
        return 1;
    }
    return 0;
}

AvatarState* AvatarModeBoard::Begin()
{
    unk_D0C = 0;
    AvatarState* s = &board;
    state = s;
    next = s;
    s->Begin();
    return state;
}

// Ends the ride and removes the displays of the player.
void AvatarModeBoard::End()
{
    board.End();
    BoardMeter__Destroy(avatar->playerIndex);
    CatapultBar__Destroy(avatar->playerIndex);
    UnusedHudSprites__Destroy();
    PauseMenu__CloseHintBox(gWorld->hud);
}

void AvatarModeBoard::Place(Vec3f* pos, float heading)
{
    AvatarState* s = &board;
    next = s;
    s->Place(pos, heading);
}

void AvatarModeBoard::Appear() { next->Appear(); }
void AvatarModeBoard::UpdateAppear() { next->UpdateAppear(); }

int AvatarModeBoard::AcceptsStart(Vec3f* pos, float heading)
{
    switch (GetWorld()->setup->level) {
    case LEVEL_D_SNOW:
    case LEVEL_D_SANDAIR:
    case LEVEL_D_SNOWTRICK:
        return 1;
    }
    return 0;
}

// AvatarModeBoard::Init. As a member it would emit the vtable of the class.
extern "C" void AvatarModeBoard__Init(AvatarModeBoard* self) { self->board.Init(); }

// The size of the ride, rounded up to 16 bytes.
int AvatarModeBoard::GetSaveSize()
{
    int size = board.GetSaveSize();
    return size + ((((unsigned)size ^ 0xf) + 1) & 0xf);
}

int AvatarModeBoard::Save(void* data, int save)
{
    board.Save(data, save);
    return AvatarModeBoard::GetSaveSize();
}
