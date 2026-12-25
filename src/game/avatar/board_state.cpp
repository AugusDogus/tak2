// The state of an avatar on the snowboard: construction, settings, the race HUD, placing it on the course, appearing, and the
// functions that its animation scripts call when it hits a wall.
#include "math/plain_calls.h"
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/effect.h"
#include "game/engine.h"
#include "game/snowboard.h"
#include "game/text.h"
#include "game/variables.h"
#include "game/world.h"
#include "math/geom.h"

extern "C" {
extern U32 lbl_803A150C[3];             // colours of the two players and of a tie, RGBA
extern F32 lbl_80406F8C;                // 180 / pi

int PlaySound(const char* name, float volume, void** sound, float pitch) asm("Sfx__Play2D");
Vec3f BoneStart(CActor* actor, int bone) asm("CActor__GetBoneStartModelPos");      // model space
Vec3f BoneEnd(CActor* actor, int bone) asm("CActor__GetBoneEndModelPos");          // model space
}

enum { ITEM_FEATHERS = 3 };             // index in AvatarInventory::slots

extern template struct FunctorA<AvatarBoardState>;
extern template struct FunctorB<AvatarBoardState>;
extern template struct EventFunctor<AvatarBoardState>;

inline void* operator new(unsigned, void* p) { return p; }

// Seven points without a value. The constructor of the state runs over unk_BF8 as over groundPoints.
struct SevenPoints {
    Vec3f points[7];
    SevenPoints() {}
};

AvatarModeBoard::AvatarModeBoard(CAvatar* avatar) : AvatarMode(avatar), board(avatar, this) {}

AvatarBoardState::AvatarBoardState(CAvatar* avatar, AvatarModeBoard* mode)
    : AvatarState(avatar),
      on_F0(this, &AvatarBoardState::On_801772D8),
      on_100(this, &AvatarBoardState::On_801774A8),
      on_110(this, &AvatarBoardState::On_801775EC),
      on_120(this, &AvatarBoardState::On_801775F0),
      on_130(this, &AvatarBoardState::On_801775F4),
      mode(mode),
      tracker(this)
{
    new (unk_BF8) SevenPoints;
    finished = 0;
    done = 0;
    sounds[BOARD_LOOP_POWDER] = 0;
    sounds[BOARD_LOOP_ROCK] = 0;
    sounds[BOARD_LOOP_3] = 0;
    sounds[BOARD_LOOP_GLIDE] = 0;
    sounds[BOARD_LOOP_RAIL] = 0;
    sounds[BOARD_LOOP_WIND] = 0;
    sounds[BOARD_LOOP_WIND2] = 0;
    sounds[BOARD_LOOP_TURBO] = 0;
    unk_96C = 0;
    unk_940 = 1;
    AvatarRegisterScriptFunction(this->avatar, ScriptThunk_BoardJumpLaunch, "BoardJumpLaunch", this, 0);
    AvatarRegisterScriptMethod(this->avatar, onBoardWallSplatFreeze.Set(this, &AvatarBoardState::BoardWallSplatFreeze),
        "BoardWallSplatFreeze", 0);
    AvatarRegisterScriptMethod(this->avatar, onBoardWallSplatRepel.Set(this, &AvatarBoardState::BoardWallSplatRepel),
        "BoardWallSplatRepel", 0);
    AvatarRegisterScriptMethod(this->avatar, onGetBoardProneOrientation.Set(this, &AvatarBoardState::GetBoardProneOrientation),
        "GetBoardProneOrientation", 0);
    AvatarRegisterScriptMethod(this->avatar, onGetBoardWallOrientation.Set(this, &AvatarBoardState::GetBoardWallOrientation),
        "GetBoardWallOrientation", 0);
}

AvatarBoardState::~AvatarBoardState()
{
    SfxLoop__Stop(&sounds[BOARD_LOOP_WIND]);
    SfxLoop__Stop(&sounds[BOARD_LOOP_WIND2]);
    SfxLoop__Stop(&sounds[BOARD_LOOP_POWDER]);
    SfxLoop__Stop(&sounds[BOARD_LOOP_ROCK]);
    SfxLoop__Stop(&sounds[BOARD_LOOP_3]);
    SfxLoop__Stop(&sounds[BOARD_LOOP_RAIL]);
    SfxLoop__Stop(&sounds[BOARD_LOOP_GLIDE]);
    SfxLoop__Stop(&sounds[BOARD_LOOP_TURBO]);
    AvatarTrickTracker__dtor(&tracker, 2);
}

// Puts the avatar at the origin, at rest and without a rotation: the zeroed position also serves as the angles.
void AvatarBoardState::AvatarBoardState_v28()
{
    avatar->CActor::pos.Zero();
    CAvatar* a = avatar;
    a->rot.SetEuler(a->CActor::pos);
    avatar->vel.Zero();
    avatar->angVel.Zero();
    avatar->yaw = 0.0f;
    soundTimer = 0.0f;
}

// Reads the settings from the file "snow" and fills the input map.
void AvatarBoardState::Init()
{
    char path[0x80];
    CWorld__GetLevelFilePath(gWorld, path, "snow");
    CmdCon__RemoveContext(gConsole, "snow");
    CmdCon__SetContextScriptPath(gConsole, "snow", path);
    turboSpeedMultiplier = 0.2f;
    CConsole__BindFloat(1.0f, gConsole, "snow", "turboSpeedMultiplier", &turboSpeedMultiplier, 0, 0, -1, 0);
    adrenalineMaxScore = 20000;
    VarInt__CreateSigned(gConsole, "snow", "adrenalineMaxScore", &adrenalineMaxScore, 0, 0, -1, 0);
    adrenalineDrainPerSecond = 0.2f;
    CConsole__BindFloat(1.0f, gConsole, "snow", "adrenalineDrainPerSecond", &adrenalineDrainPerSecond, 0, 0, -1, 0);
    driftSpeed = 2.5f;
    CConsole__BindFloat(1.0f, gConsole, "snow", "driftSpeed", &driftSpeed, 0, 0, -1, 0);
    featherMultiplier2 = 8000;
    VarInt__CreateSigned(gConsole, "snow", "featherMultiplier2", &featherMultiplier2, 0, 0, -1, 0);
    featherMultiplier3 = 16000;
    VarInt__CreateSigned(gConsole, "snow", "featherMultiplier3", &featherMultiplier3, 0, 0, -1, 0);
    featherMultiplier4 = 32000;
    VarInt__CreateSigned(gConsole, "snow", "featherMultiplier4", &featherMultiplier4, 0, 0, -1, 0);
    CConsole__ExecVarFile(gConsole, "snow");
    CmdCon__RemoveContext(gConsole, "snow");
    AvatarBoardState_v29();
    AvatarBoardState__Reset(this);
    AvatarInputMap& map = inputs;
    map.stick = &on_F0;
    map.handlers[AVATAR_INPUT_A][AVATAR_INPUT_PRESSED] = &on_100;
    map.handlers[AVATAR_INPUT_A][AVATAR_INPUT_RELEASED] = &on_100;
    map.handlers[AVATAR_INPUT_B][AVATAR_INPUT_PRESSED] = &on_110;
    map.handlers[AVATAR_INPUT_B][AVATAR_INPUT_RELEASED] = &on_110;
    map.handlers[BOARD_INPUT_10][AVATAR_INPUT_PRESSED] = &on_120;
    map.handlers[BOARD_INPUT_10][AVATAR_INPUT_RELEASED] = &on_130;
}

// Resets the ride and lays out the texts of the HUD in the half of the screen that belongs to the player, 240 pixels high.
extern "C" void AvatarBoardState__Reset(AvatarBoardState* self)
{
    self->slope = 150.0f;
    self->slopeFlags = 0;
    self->pitch = 0.0f;
    self->roll = 0.0f;
    ZeroVec(self->velocity);
    SetY(self->velocity, -9.8f);
    self->steer = 0.0f;
    ZeroVec(self->acceleration);
    self->gravity = -11.8f;
    self->unk_9BC = 0.25f;
    float one = 1.0f;
    self->unk_9A8 = 3.0f;
    self->unk_9B0 = 1.05f;
    self->unk_9A4 = 0.05f;
    self->steer = 0.0f;
    self->slopePitch = 0.0f;
    self->slopeRoll = 0.0f;
    self->unk_9AC = one;
    self->unk_9B8 = one;
    self->lean = 0.0f;
    self->unk_9B4 = 0.0f;
    self->unk_9FC = 0.1f;
    self->lives = (int)self->avatar->inventory->slots[ITEM_FEATHERS].amount;

    self->warningText.SetShadow(1, 255, 2, 2);
    self->warningText.SetColorRGBA8(255, 32, 32, 255);
    self->warningText.SetScale(1.5f, 1.5f);
    self->warningText.SetPivot(0.5f, 0.5f);
    self->warningText.SetPos(320.0f, (float)(U32)self->avatar->playerIndex * 240.0f + 120.0f);
    self->warningText.SetText("Wrong Way");
    self->warningText.Hide();
    self->warningText.Draw();
    self->unk_A10 = 0.0f;

    float y = (float)(U32)self->avatar->playerIndex * 240.0f + 44.0f;
    self->timerText.SetShadow(1, 255, 2, 2);
    self->timerText.SetColorPacked(lbl_803A150C[self->avatar->playerIndex]);
    self->timerText.SetScale(1.0f, 1.0f);
    self->timerText.SetPivot(0.0f, 0.5f);
    self->timerText.SetPos(32.0f, y);
    self->timerText.SetText("");
    self->timerText.Draw();

    self->scoreText.SetShadow(1, 255, 2, 2);
    self->scoreText.SetColorRGBA8(255, 255, 32, 255);
    self->scoreText.SetScale(0.75f, 0.75f);
    self->scoreText.SetPivot(0.5f, 0.5f);
    self->scoreText.SetJustify(0.5f);
    if (gGame->IsTwoPlayerLevel(gWorld->setup->level))
        self->scoreText.SetPos(157.0f, (float)(U32)self->avatar->playerIndex * 240.0f + 125.0f);
    else
        self->scoreText.SetPos(317.0f, (float)(U32)self->avatar->playerIndex * 240.0f + 125.0f);
    self->scoreText.SetText("");
    self->scoreText.Draw();

    AvatarTrickTracker__ClearScore(&self->tracker);
    self->unk_934 = 0.0f;
    self->unk_938 = 10.0f;
    self->airTime = 0.0f;
    self->unk_93C = 0;
    AvatarTrickTracker__Clear(&self->tracker);
    if (self->avatar->snowTrack) {
        TireTrack__FreePiece((TireTrack*)self->avatar->snowTrack);
        // The last player clears the tracks of all.
        if ((U32)self->avatar->playerIndex + 1 == gWorld->setup->numPlayers) TireTrackMgr__FreeAllPieces(gTracks);
    }
    self->unk_960 = 0;
}

void AvatarBoardState::AvatarBoardState_v29() {}

void AvatarBoardState::AvatarBoardState_v30() {}

void AvatarBoardState::TuningChanged() {}

// Puts the avatar on the course, at rest, and starts the ride anew. heading is in radians.
void AvatarBoardState::Place(Vec3f* pos, float heading)
{
    avatar->CActor::pos = *pos;
    avatar->yaw = heading;
    grounded = 0;
    wasGrounded = 0;
    unk_960 = 0;
    AvatarTrickTracker* tricks = &tracker;
    AvatarTrickTracker__Reset(tricks, 0);
    AvatarTrickTracker__SetAngle(tricks, 0.0f, 0);
    AvatarTrickTracker__SetAngle(tricks, 0.0f, 1);
    AvatarTrickTracker__SetAngle(tricks, 0.0f, 2);
    Vec3f angles(0.0f, 0.0f, 0.0f);
    AvatarBoardState__RotateModel(this, angles);
    tricks->enabled = 1;
    ZeroVec(velocity);
    Vec3f origin;
    ZeroVec(origin);
    Vec3f forward;
    Vec3f up(0.0f, 1.0f, 0.0f);
    unk_944 = 1;
    unk_974 = 0;
    MathUtil__OffsetPointXZByAngle(heading * lbl_80406F8C + 90.0f, 1.0f, &origin, &forward);
    SetY(forward, 0.0f);
    NormFast(forward);
    AvatarBoardState__SetOrientation(this, forward, up);
    roll = 0.0f;
    pitch = 0.0f;
    flipped = 0;
    unk_A3C = 0;
    warningText.Hide();
    warningText.Draw();
    unk_A10 = 0.0f;
    SfxLoop__Stop(&sounds[BOARD_LOOP_RAIL]);
    BoardMeter__Create(avatar->playerIndex);
    unk_93C = 0;
    airTime = 0.0f;
    unk_938 = 10.0f;
}

// The avatar appears. After the first time it stays hidden for a second behind an effect; AvatarState_v04 shows it then.
void AvatarBoardState::AvatarState_v03()
{
    if (avatar->unk_636C > 0) {
        avatar->Actor_v11(1);
        avatar->stunTime = 1.0f;
        CAvatar__EnableControl(avatar, 0);
        ParticleEffect__Spawn("TakAppear", &avatar->CActor::pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
        void* sound;
        PlaySound("tak_respawn", 1.0f, &sound, 0.0f);
        Sound__SetHandleVolumeAndPitch((S32)sound, 1.0f, 1.0f);
        if (sound) VoiceHandle__Destroy((VoiceHandle*)sound, 3);
        PlayRespawnVoiceOver((char*)(CAvatar*)avatar);
    }
    avatar->unk_636C++;
}

// Ends the time in which the avatar is hidden.
void AvatarBoardState::AvatarState_v04()
{
    if (avatar->stunTime > 0.0f) {
        Approach(avatar->stunTime, 0.0f, gTime.dt);
        if (avatar->stunTime == 0.0f) {
            avatar->Actor_v11(0);
            CAvatar__EnableControl(avatar, 1);
        }
    }
}

extern "C" {
// Stops the avatar at the wall. unk_944 keeps the ride from moving it.
void BoardWallSplatFreeze(AvatarBoardState* self)
{
    self->avatar->vel.Zero();
    self->velocity.Zero();
    self->unk_944 = 1;
}

// Lets the avatar go again: it slides back from the wall at 2 units per second, its trick angles return to 0.
void BoardWallSplatRepel(AvatarBoardState* self)
{
    AvatarTrickTracker* tricks = &self->tracker;
    self->avatar->vel.Zero();
    self->velocity.Zero();
    AvatarTrickTracker__TurnTo(tricks, 0, 0.0f);
    AvatarTrickTracker__TurnTo(tricks, 1, 0.0f);
    AvatarTrickTracker__TurnTo(tricks, 2, 0.0f);
    self->unk_944 = 0;
    self->velocity.x = -2.0f;
}

// Pushes 1 if the spine of the avatar points forward in model space, else 0.
void GetBoardProneOrientation(AvatarBoardState* self, int thread)
{
    Vec3f end = BoneEnd(self->avatar, self->avatar->spineBone);
    float z = end.z;
    Vec3f start = BoneStart(self->avatar, self->avatar->spineBone);
    if (z > start.z) AvatarPushInt((CAvatar*)self->avatar, 1, thread);
    else AvatarPushInt((CAvatar*)self->avatar, 0, thread);
}
}
