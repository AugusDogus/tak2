// The snowboard ride of the avatar, frame by frame: crashes into walls, the race HUD, boost, tricks and the riding animations.
#include "game/functions.h"
#include "game/level_script.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/camera.h"
#include "game/collision.h"
#include "game/engine.h"
#include "game/events.h"
#include "game/level.h"
#include "game/dinky_hud.h"
#include "game/menu.h"
#include "game/model.h"
#include "game/path.h"
#include "game/save.h"
#include "game/script.h"
#include "game/snowboard.h"
#include "game/surface_pairs.h"
#include "game/world.h"
#include "game/inline/avatar_helpers.h"
#include "game/inline/helpers.h"

enum { kEventRideOver = 0x68 };         // the race or the trick run has ended

extern "C" {
PathManager* GetPathManager() asm("GetPathMgr");
Path* FindPath(PathManager* paths, const char* name, int groups) asm("PathManager__FindPath");
int GetGroupMask(PathManager* paths, const char* group) asm("PathManager__GetGroupMask");
void SendEvent_BoardUpdate(CEventDispatcher*, int id, F32* data, void* sender, void* to) asm("CEventDispatcher__SendTo");
void DrawDebugLine(const Vec3f& a, const Vec3f& b, int color) asm("DebugDraw__Line_801BDA74");
int SpawnEffect_BoardUpdate(const char* name, Vec3f* pos, Vec3f* dir, F32* speed, int, float, float, int, float, float, int, int, int, int)
    asm("ParticleEffect__Spawn");
int SayLine(CAvatar*, const char* line, float chance) asm("CAvatar__Say");

extern S32 gRandomSeed;                // random seed

S32 gBoardDebug = 0;                    // debug switch, 1: the board stands still and the path of the rail is shown
S32 gBoardDebugUnused = 0;              // no code uses it
F32 gRailDebugDistance = 0.0f;          // of the debug display: distance along the rail, and speed
F32 gRailDebugSpeed = 1.0f;
S32 gRailDebugToggle = 0;               // Up switches it, but nothing reads it

// Turn rates of the tricks, degrees per second.
F32 gTrickSpinRate = 225.0f;
F32 gTrickRollRate = 225.0f;
F32 gTrickFlipRate = 225.0f;

U32 kTrickRollLeft = 0x1;
U32 kTrickSpinLeft = 0x2;
U32 kTrickFlipLeft = 0x4;
U32 kTrickRollRight = 0x8;
U32 kTrickSpinRight = 0x10;
U32 kTrickFlipRight = 0x20;
U32 kTrickAnimation = 0x40;
U32 kTrickCrash = 0x80;
U32 kTrickHalfTurn = 0x100;
U32 kTrickLanded = 0x200;
#ifdef WHOLE_UNIT
U32 gTrickResultMask = kTrickRollLeft | kTrickSpinLeft | kTrickFlipLeft | kTrickRollRight | kTrickSpinRight | kTrickFlipRight;   // not read
#endif

// The tricks. A grab is started by a direction and held with B.
BoardTrick gTrickMethod = {
    "Method", TRICK_GRAB, TRICK_NO_AXIS, { { BOARD_INPUT_LEFT, KEY_DOWN_OR_RELEASED }, { AVATAR_INPUT_B, KEY_HOLD }, { NO_BUTTON, KEY_NONE } },
    0xD05, -1, 0xE05, 500
};
BoardTrick gTrickIndy = {
    "Indy", TRICK_GRAB, TRICK_NO_AXIS, { { BOARD_INPUT_RIGHT, KEY_DOWN_OR_RELEASED }, { AVATAR_INPUT_B, KEY_HOLD }, { NO_BUTTON, KEY_NONE } },
    0x1105, -1, 0x1205, 500
};
BoardTrick gTrickNoseGrab = {
    "NoseGrab", TRICK_GRAB, TRICK_NO_AXIS, { { BOARD_INPUT_UP, KEY_DOWN_OR_RELEASED }, { AVATAR_INPUT_B, KEY_HOLD }, { NO_BUTTON, KEY_NONE } },
    0x1305, -1, 0x1405, 500
};
BoardTrick gTrickTailGrab = {
    "TailGrab", TRICK_GRAB, TRICK_NO_AXIS, { { BOARD_INPUT_DOWN, KEY_DOWN_OR_RELEASED }, { AVATAR_INPUT_B, KEY_HOLD }, { NO_BUTTON, KEY_NONE } },
    0x1705, -1, 0x1805, 500
};
BoardTrick gTrickFlyingHigh = {
    "Flying High", TRICK_GRAB, TRICK_NO_AXIS, { { BOARD_INPUT_UP, KEY_DOWN_OR_RELEASED }, { AVATAR_INPUT_B, KEY_HOLD }, { NO_BUTTON, KEY_NONE } },
    0x2305, -1, 0x2405, 600
};
BoardTrick gTrickJudo = {
    "Judo", TRICK_GRAB, TRICK_NO_AXIS, { { BOARD_INPUT_DOWN, KEY_DOWN_OR_RELEASED }, { AVATAR_INPUT_B, KEY_HOLD }, { NO_BUTTON, KEY_NONE } },
    0x2605, -1, 0x2705, 600
};
BoardTrick gTrickSuperman = {
    "Superman", TRICK_GRAB, TRICK_NO_AXIS, { { BOARD_INPUT_LEFT, KEY_DOWN_OR_RELEASED }, { AVATAR_INPUT_B, KEY_HOLD }, { NO_BUTTON, KEY_NONE } },
    0x2805, -1, 0x2905, 600
};
BoardTrick gTrickFreakyTweeky = {
    "Freaky-Tweeky", TRICK_GRAB, TRICK_NO_AXIS, { { BOARD_INPUT_RIGHT, KEY_DOWN_OR_RELEASED }, { AVATAR_INPUT_B, KEY_HOLD }, { NO_BUTTON, KEY_NONE } },
    0x2A05, -1, 0x2B05, 600
};
BoardTrick gTrickBoardSlide = {
    "BoardSlide", TRICK_RAIL, TRICK_NO_AXIS, { { AVATAR_INPUT_Y, KEY_HOLD }, { NO_BUTTON, KEY_NONE } },
    BOARD_ANIM_GRIND_SIDE_1, -1, BOARD_ANIM_LEAVE_RAIL, 900
};
BoardTrick gTrickSpin = { "Spin", TRICK_SPIN, TRICK_STICK_X };
BoardTrick gTrickFlip = { "Flip", TRICK_FLIP, TRICK_STICK_Y };

BoardTrick* gNormalTricks[] = {
    &gTrickMethod, &gTrickNoseGrab, &gTrickIndy, &gTrickTailGrab, &gTrickBoardSlide, &gTrickSpin, &gTrickFlip, 0
};
BoardTrick* gTurboTricks[] = {
    &gTrickSuperman, &gTrickFlyingHigh, &gTrickFreakyTweeky, &gTrickJudo, &gTrickBoardSlide, &gTrickSpin, &gTrickFlip, 0
};

// Lines that the debug display of Step draws. Nothing sets them, and nothing draws the last two.
#ifdef WHOLE_UNIT
Vec3f gDebugLine1Start, gDebugLine1End, gDebugLine2Start, gDebugLine2End, gDebugLine3Start, gDebugLine3End, gDebugLine4Start, gDebugLine4End;
Vec3f gDebugLine5Start, gDebugLine5End, gDebugLine6Start, gDebugLine6End;
#else
extern Vec3f gDebugLine1Start, gDebugLine1End, gDebugLine2Start, gDebugLine2End, gDebugLine3Start, gDebugLine3End, gDebugLine4Start, gDebugLine4End;
#endif
}

static inline float AddDot(float c, float k, const Vec3f& a, const Vec3f& b) { return c + k * Dot(a, b); }

// Direction in the space of a rotation.
static inline Vec3f ToLocal(const Vec3f& v, const Mtx33& M)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}

static inline int IsDead(const CAvatar* avatar)
{
    int dead = 0;
    if (avatar->dying && avatar->holdCount <= 0) dead = 1;
    return dead;
}

static inline int Score(const AvatarTrickTracker* tricks) { return tricks->total; }
static inline int HasNoRail(const AvatarTrickTracker* tricks) { return tricks->rail == 0; }
static inline SplinePath* Rail(const AvatarTrickTracker* tricks) { return (SplinePath*)tricks->rail; }
static inline const Vec3f& Angles(const AvatarTrickTracker* tricks) { return tricks->angles; }
static inline void ClearStepValue(AvatarTrickTracker* tricks) { tricks->feathersCollected = 0; }

// Called by the animation script of the wall splat: always answers 1.
extern "C" void GetBoardWallOrientation(AvatarBoardState* self, int thread) { AvatarPushInt(self->avatar, 1, thread); }

// The end of the ride goes to the script of the level as well.
void AvatarBoardState::HandleEvent(int id, void* data, CActor* sender)
{
    if ((U16)id == kEventRideOver) {
        AvatarBoardState__Finish(this);
        AnimScript__CallActorLabel(&gWorld->script->script, 1, id, (int)data, (int)sender);
    }
}

// The board touches something. A fast hit that is less than 40 degrees from head-on throws the rider against the wall;
// otherwise, on a surface with a dynamic friction above 1, the speed is turned into a slide along the wall.
void AvatarBoardState::Touch(CActor* other, Contact* contact)
{
    Vec3f point;
    Vec3f normal;
    if (!Contact__GetPlane(contact, &point, &normal)) return;
    Vec3f forward, side, wallUp, up, tangent, dir;
    U8 surfaceA;
    U8 surfaceB;
    Vec3f* out;                         // the vector being computed: slide direction, then local velocity
    Contact__GetSurfaces(contact, &point, &normal, &surfaceA, &surfaceB);
    int id;
    // Compares the state, not the avatar, so it is always surfaceB.
    if ((void*)this == (void*)contact->b) id = surfaceA;
    else id = surfaceB;
    AvatarSurface* surface = AvatarSurfaceRecord__Find(gAvatarSurfaces, surfaceType, id);
    if (!AvatarBoardState__IsSurfaceFrictionless(this, surface) && AvatarBoardState__IsSurfaceRideable(this, surface)) return;
    if (AvatarBoardState__IsSurfaceFrictionless(this, surface)) {
        boostTime = 0.0f;
        boostStrength = 0.0f;
    }
    forward = avatar->rot.Row(0);
    up.Set(0.0f, 1.0f, 0.0f);
    tangent = Cross(forward, up);
    side = Cross(up, tangent);
    NormFast(side);
    tangent = Cross(normal, up);
    wallUp = Cross(up, tangent);
    NormFast(wallUp);
    float speed;
    dir = AvatarBoardState__GetWorldVelocity(this, 0);
    if (Dot(dir, dir) < 0.001f) {
        dir = forward;
        speed = velocity.x;
    } else {
        speed = dir.Length();
        NormFast(dir);
    }
    AvatarTrickTracker* tricks = &tracker;
    float facing = Dot(dir, normal);
    if (facing < -cosf(Rad(40.0f)) && speed > 10.0f && HasNoRail(tricks)) {
        if (IsType(other, kClass_Pickup)) return;
        if ((U8)ts_GetCurrentScript(avatar->ts, TS_THREAD_ANIM) == BOARD_KIND_CRASH) return;
        Vec3f v = AvatarBoardState__GetWorldVelocity(this, 0);
        float one = 1.0f;
        float strength = v.Length() / maxSpeed;
        if (strength > one) strength = one;
        if (strength < 0.1f) strength = 0.1f;
        AvatarBoardState__Crash(this, strength * 4.0f);
        Vec3f offset = ToLocal(point - avatar->pos, avatar->rot);
        float yaw = Atan2N(-normal.x, -normal.z);
        AvatarTrickTracker__DropTrick(tricks, 0.0f, avatar->input);
        AvatarTrickTracker__Fail(tricks);
        AvatarTrickTracker__TurnTo(tricks, 0, 0.0f);
        AvatarTrickTracker__TurnTo(tricks, 1, 0.0f);
        AvatarTrickTracker__TurnTo(tricks, 2, 0.0f);
        if (flipped) AvatarTrickTracker__TurnTo(tricks, 1, -85.0f);
        else AvatarTrickTracker__TurnTo(tricks, 1, 85.0f);
        avatar->pos = point - offset * avatar->rot;
        avatar->pos += normal * 0.01f;
        AvatarSetScriptVarFloat(avatar, "sinWallAngle", __builtin_fabs(normal.y), 0);
        CAvatar__StartAnimation(avatar, BOARD_ANIM_WALL_SPLAT, 1, 0, 0, 1);
        Sfx__Play3D("d_wallsplat", avatar, 1.0f, 0.0f, 0);
        AvatarBoardState__SetOrientation(this, -normal, up);
    } else if (tricks->rail == 0 && surface->dynamicCOF > 1.0f) {
        Mtx33 unused;                   // takes room in the frame
        Vec3f v, slide, across, sideAxis, forwardAxis;
        Vec3f y(0.0f, 1.0f, 0.0f);
        v = AvatarBoardState__GetWorldVelocity(this, 1);
        float length = v.Length();
        if (length < 0.001f) v = avatar->rot.Row(0);
        else NormFast(v);
        across = Cross(normal, v);
        out = &slide;
        *out = Cross(across, normal);
        float along = length * Dot(slide, v);
        sideAxis = AvatarBoardState__GetFront(this);
        forwardAxis = AvatarBoardState__GetSide(this);
        out = &velocity;
        out->x = along * Dot(slide, sideAxis);
        out->z = along * Dot(slide, forwardAxis);
        if (grounded) {
            out->x = AddDot(out->x, out->y, y, sideAxis);
            out->z = AddDot(out->z, out->y, y, forwardAxis);
            out->y = 0.0f;
        }
    }
}

// Ends the ride: the adrenaline meter goes away and the sounds of the board fall silent.
extern "C" void AvatarBoardState__Finish(AvatarBoardState* self)
{
    self->finished = 1;
    BoardMeter__Destroy(self->avatar->playerIndex);
    Sound__SetHandleVolume(self->sounds[BOARD_LOOP_POWDER], 0.0f);
    Sound__SetHandleVolume(self->sounds[BOARD_LOOP_ROCK], 0.0f);
    SfxLoop__Stop(&self->sounds[BOARD_LOOP_TURBO]);
}

// Once per frame: runs the ride only while the player controls the avatar, updates the adrenaline meter, turns the board
// around when it slides backwards, warns when the rider goes against the path "TheRightWay", and shows the air time or the
// score.
void AvatarBoardState::Think()
{
    if (CAvatar__IsControlEnabled(avatar) && controlled == 0) {
        frozen = 0;
        controlled = 1;
        if (avatar->snowSprayEmitter) Emitter__Activate(avatar->snowSprayEmitter);
        finished = 0;
        done = 0;
        AvatarTrickTracker__HideTexts(&tracker, 0);
    }
    if (!CAvatar__IsControlEnabled(avatar)) {
        controlled = 0;
        frozen = 1;
        if (avatar->snowSprayEmitter) Emitter__Deactivate(avatar->snowSprayEmitter);
        AvatarTrickTracker__HideTexts(&tracker, 1);
    }
    if (avatar->input) {
        unk_948 = 0;
    } else {
        unk_948 = 0;
        unk_94C = 0.0f;
        unk_950 = 0.0f;
    }
    if (hopDelay > 0.0f) hopDelay -= gTime.dt;
    float glow = 0.0f;
    if (boostTime > 0.0f) {
        glow = boostStrength * 1.8f + 0.1f;
        if (glow > 1.0f) glow = 1.0f;
    }
    float health = avatar->health / avatar->maxHealth;
    if (health < 0.0f) health = 0.0f;
    BoardMeter__Update(boostTime * (1.0f / 6.0f) + adrenaline, avatar->playerIndex, glow, health);
    Vec3f& speed = velocity;
    if (speed.x < -5.0f && (avatar->ts->threads[TS_THREAD_ANIM]->label & 0xff) != BOARD_KIND_CRASH) {
        speed.x = -speed.x;
        speed.z = -speed.z;
        Vec3f forward;
        forward = avatar->rot.Row(0);
        avatar->rot.SetRow(0, -forward);
        avatar->yaw = WrapPi(Rad(180.0f) + avatar->yaw);
        pitch = -pitch;
        flipped ^= 1;
    }
    if ((avatar->ts->threads[TS_THREAD_ANIM]->label & 0xff00) == 0x1900) tracker.enabled = 1;
    Path* path = FindPath(GetPathManager(), "TheRightWay", GetGroupMask(GetPathManager(), "TheRightWay"));
    if (path) {
        float distance = path->GetNearestDistance(avatar->pos);
        Vec3f point = path->EvaluateAtDistance(distance);
        Vec3f way = path->GetTangentAtDistance(distance);
        Vec3f v = avatar->vel;
        // More than 100 below the path: fallen off the course.
        if (avatar->pos.y - Y(point) < -100.0f && avatar->deathDelay == 0.0f && !IsDead(avatar)) {
            F32 delay;
            delay = 0.5f;
            SendEvent_BoardUpdate(&gEvents, EVENT_TO_AVATARS | EVENT_TO_ACTORS | EVENT_FALL_DEATH, &delay, 0, avatar);
        }
        SetY(way, 0.0f);
        SetY(v, 0.0f);
        way.Normalize();
        v.Normalize();
        float along = Dot(way, v);
        int wrong = 0;
        if (along < -cosf(Rad(30.0f))) wrong = avatar->stunTime <= 0.0f;
        if (wrong) wrongWayTime += gTime.dt;
        else wrongWayTime = 0.0f;
        if (wrong) {
            if (!CTextItem__IsDrawable(&warningText) && wrongWayTime > 1.0f) {
                CMenuItem__Show(&warningText);
                CMenuItem__Draw(&warningText);
            }
        } else {
            wrongWayTime = 0.0f;
            if (CTextItem__IsDrawable(&warningText)) {
                CMenuItem__Hide(&warningText);
                CMenuItem__Draw(&warningText);
            }
        }
    }
    float time = totalAirTime;
    int minutes = (int)(time * (1.0f / 60.0f));
    time -= (float)(minutes * 60);
    int seconds = (int)time;
    int hundredths = (int)((time - (float)seconds) * 100.0f);
    if (isJujuJunior == 0 && gDinkyModalShown == 0 && CAvatar__IsControlEnabled(avatar)) {
        char text[64];
        switch (gWorld->setup->level) {
        case LEVEL_D_SNOW:
            CTextItem__SetText(&timerText, "");
            break;
        case LEVEL_D_SNOWTRICK:
            if ((S32)gWorld->setup->numPlayers > 1) sprintf(text, "Air Time: %d:%02d:%02d", minutes, seconds, hundredths);
            else sprintf(text, "Air Time: %d:%02d:%02d / %d:%02d:%02d", minutes, seconds, hundredths, 1, 0, 0);
            gDinkyScores[avatar->playerIndex] = totalAirTime;
            CTextItem__SetText(&timerText, text);
            break;
        case LEVEL_D_SANDAIR:
            if ((S32)gWorld->setup->numPlayers > 1) sprintf(text, "Score: %d", Score(&tracker));
            else sprintf(text, "Score: %d / %d", Score(&tracker), 50000);
            gDinkyScores[avatar->playerIndex] = (float)Score(&tracker);
            CTextItem__SetText(&timerText, text);
            break;
        }
        CMenuItem__Draw(&timerText);
    } else {
        CTextItem__SetText(&timerText, "");
        CMenuItem__Draw(&timerText);
    }
}

void AvatarBoardState::BeginStep(F32 dt) {}

// Sums of the debug display. They read through the getters of Vec3f, without which the long Step comes out differently.
static inline Vec3f Plus(const Vec3f& a, const Vec3f& b) { return Vec3f(a.X() + b.X(), a.Y() + b.Y(), a.Z() + b.Z()); }
static inline Vec3f Minus(const Vec3f& a, const Vec3f& b) { return Vec3f(a.X() - b.X(), a.Y() - b.Y(), a.Z() - b.Z()); }
static inline Vec3f Times(const Vec3f& a, float k) { return Vec3f(a.X() * k, a.Y() * k, a.Z() * k); }

// Goes through double, which decides the choice of registers in Step.
static inline float AbsDouble(float v) { return __builtin_fabs(v); }

static inline void ToRadians(Vec3f& out, const Vec3f& degrees)
{
    out.Set(degrees.x * kDegToRad, degrees.y * kDegToRad, degrees.z * kDegToRad);
}

// One step of the ride. Does nothing while the avatar is stunned or after the end of the ride; a dying avatar only falls.
void AvatarBoardState::Step(F32 dt)
{
    TrickResult result;
    Vec3f boardUp, normal, right, pos;
    Mtx44 m;
    if (gCameraMgr->stack.CurrentId() == kPathCam && pathCameraSeen == 0) {
        pathCameraSeen = 1;
        int level = gWorld->setup->level;
        if (level > LEVEL_D_PHNX)
            if (level <= LEVEL_D_SNOWTRICK) CPersistentData__SetInt(&gGame->persistentData, "SnowPathCameraStarted", 1);
    }
    if (avatar->stunTime > 0.0f) return;
    if (done) return;
    if (finished && grounded) {
        AvatarTrickTracker* tricks = &tracker;
        TextItem* text = &scoreText;
        AvatarTrickTracker__Clear(tricks);
        AvatarTrickTracker__Fail(tricks);
        CTextItem__SetText(text, "");
        CMenuItem__Draw(text);
        if (avatar->snowSprayEmitter) Emitter__Deactivate(avatar->snowSprayEmitter);
        if (avatar->turboTrailEmitter) Emitter__Deactivate(avatar->turboTrailEmitter);
        done = 1;
    }
    if (avatar->deathDelay != 0.0f || IsDead(avatar)) {
        AddY(avatar->pos, avatar->vel.y * dt);
        SubY(avatar->vel, dt * 9.8f);
        return;
    }
    ClearStepValue(&tracker);
    ts_Actor* ts = avatar->ts;
    if (unk_948) return;
    AvatarBoardState__ProbeGroundPoints(this);
    if (gBoardDebug == 0 && frozen == 0) {
        // Leaning into a turn raises the limit of the lean, up to 180 degrees.
        if (SameSign(stickX, bodyLean) && Abs(stickX) > 0.25f) {
            float limit = kDegToRad * 180.0f;
            float rate = limit - kDegToRad * 60.0f;
            float half = dt * 0.5f;
            maxLean += rate * half * Abs(stickX);
            if (maxLean > limit) maxLean = limit;
        }
        if (grounded && tracker.state != RAIL_RIDING) {
            if (wasGrounded) AvatarBoardState__TiltToGround(this, &groundNormal, avatar->yaw, dt, 1);
            else AvatarBoardState__TiltToGround(this, &groundNormal, avatar->yaw, dt, 1);
        }
        AvatarBoardState__Move(this, dt);
    }
    ((BoardCamera*)CameraStack__Find(&avatar->camera->stack, kBoardCam))->SetAirborne(tracker.state);
    AvatarBoardState__ProbeGroundPoints(this);
    if (gBoardDebug == 1) {
        Vec3f x(1.0f, 0.0f, 0.0f), y(0.0f, 1.0f, 0.0f), z(0.0f, 0.0f, 1.0f);
        DrawDebugLine(gDebugLine1Start, gDebugLine1End, 1);
        DrawDebugLine(Minus(gDebugLine1Start, Times(x, 0.25f)), Plus(gDebugLine1Start, Times(x, 0.25f)), 2);
        DrawDebugLine(Minus(gDebugLine1Start, Times(y, 0.25f)), Plus(gDebugLine1Start, Times(y, 0.25f)), 2);
        DrawDebugLine(Minus(gDebugLine1Start, Times(z, 0.25f)), Plus(gDebugLine1Start, Times(z, 0.25f)), 2);
        DrawDebugLine(gDebugLine2Start, gDebugLine2End, 0);
        DrawDebugLine(Minus(gDebugLine2Start, Times(x, 0.25f)), Plus(gDebugLine2Start, Times(x, 0.25f)), 2);
        DrawDebugLine(Minus(gDebugLine2Start, Times(y, 0.25f)), Plus(gDebugLine2Start, Times(y, 0.25f)), 2);
        DrawDebugLine(Minus(gDebugLine2Start, Times(z, 0.25f)), Plus(gDebugLine2Start, Times(z, 0.25f)), 2);
        DrawDebugLine(gDebugLine3Start, gDebugLine3End, 2);
        DrawDebugLine(Minus(gDebugLine3Start, Times(x, 0.25f)), Plus(gDebugLine3Start, Times(x, 0.25f)), 2);
        DrawDebugLine(Minus(gDebugLine3Start, Times(y, 0.25f)), Plus(gDebugLine3Start, Times(y, 0.25f)), 2);
        DrawDebugLine(Minus(gDebugLine3Start, Times(z, 0.25f)), Plus(gDebugLine3Start, Times(z, 0.25f)), 2);
        DrawDebugLine(gDebugLine4Start, gDebugLine4End, 2);
        DrawDebugLine(Minus(gDebugLine4Start, Times(x, 0.25f)), Plus(gDebugLine4Start, Times(x, 0.25f)), 2);
        DrawDebugLine(Minus(gDebugLine4Start, Times(y, 0.25f)), Plus(gDebugLine4Start, Times(y, 0.25f)), 2);
        DrawDebugLine(Minus(gDebugLine4Start, Times(z, 0.25f)), Plus(gDebugLine4Start, Times(z, 0.25f)), 2);
        SplinePath* rail = Rail(&tracker);
        if (!rail) return;
        SplinePath* path = rail;        // the rail, then the other one of the pair
        path->DebugDraw();
        ((SplinePath*)Rail__GetOtherPath(path))->DebugDraw();
        gRailDebugDistance += gRailDebugSpeed * dt;
        if (gRailDebugDistance > CPath__GetLength(path)) gRailDebugDistance = 0.0f;
        if (gRailDebugDistance > CPath__GetLength((SplinePath*)Rail__GetOtherPath(path))) gRailDebugDistance = 0.0f;
        {
            Vec3f point, dir;
            point = rail->EvaluateAtDistance(gRailDebugDistance);
            dir = rail->GetTangentAtDistance(gRailDebugDistance);
            DrawDebugLine(point, Plus(point, dir), 0);
            DebugDraw__Point_801BDB48(point, 0, 0.1f);
        }
        path = (SplinePath*)Rail__GetOtherPath(rail);
        {
            Vec3f point, dir;
            point = path->EvaluateAtDistance(gRailDebugDistance);
            dir = path->GetTangentAtDistance(gRailDebugDistance);
            DrawDebugLine(point, Plus(point, dir), 0);
            DebugDraw__Point_801BDB48(point, 0, 0.1f);
        }
        if (AvatarInput__IsHeld(avatar->input, BOARD_INPUT_LEFT)) gRailDebugSpeed *= 0.95f;
        if (AvatarInput__IsHeld(avatar->input, BOARD_INPUT_RIGHT)) gRailDebugSpeed *= 1.05f;
        if (AvatarInput__IsHeld(avatar->input, BOARD_INPUT_UP)) gRailDebugToggle ^= 1;
        if (gRailDebugSpeed < 0.0f) gRailDebugSpeed = 0.0f;
        if (gRailDebugSpeed > 20.0f) gRailDebugSpeed = 20.0f;
        return;
    }
    if (frozen == 0) {
        AvatarBoardState__UpdateGrounded(this, dt);
        CActor__SetAnimScriptVarInt(avatar, "onGround", grounded, 0);
        AvatarBoardState__GetTrickMatrix(this, &m);
        pos = avatar->pos;
        boardUp = m.Up();
        right = m.Right();
        normal = groundNormal;
        if (boostTime > 0.0f && slipping == 0) {
            if (!boosting) {
                MotionBlur__AddTimed(&gDisplayShake, 2, 9999.0f, 1.0f);
                Sfx__Play3D("turbo", avatar, 1.0f, 1.0f, &sounds[BOARD_LOOP_TURBO]);
                if (avatar->turboTrailEmitter) Emitter__Activate(avatar->turboTrailEmitter);
                Vec3f v;
                v = avatar->vel;
                F32 speed = v.Length();
                v.Normalize();
                if (speed < 0.001f)
                    SpawnEffect_BoardUpdate("Turbo", &avatar->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
                else
                    SpawnEffect_BoardUpdate("Turbo", &avatar->pos, &v, &speed, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
                boosting = 1;
            }
        }
        if (!(boostTime > 0.0f) || slipping) {
            if (boosting) {
                boostTime = 0.0f;
                MotionBlur__Reset(&gDisplayShake);
                SfxLoop__Stop(&sounds[BOARD_LOOP_TURBO]);
                if (avatar->turboTrailEmitter) Emitter__Deactivate(avatar->turboTrailEmitter);
                boosting = 0;
            }
        }
        if (boostTime > 0.0f && tracker.trickSet != gTurboTricks) {
            AvatarTrickTracker__ClearTricks(&tracker);
            AvatarTrickTracker__AddTricks(&tracker, (BoardTrick**)gTurboTricks);
            tracker.trickSet = gTurboTricks;
        }
        if (!grounded) {
            if (hasBeenGrounded) {
                char timeText[16];
                airTime += dt;
                int seconds = (int)airTime;
                sprintf(timeText, "%d:%02d", seconds, (int)((airTime - (float)seconds) * 100.0f));
                TextItem* text = &scoreText;
                CMenuItem__SetColorRGBA8(text, 0xff, 0xff, 0x20, 0xff);
                if (gWorld->setup->level == LEVEL_D_SNOWTRICK) CTextItem__SetText(text, timeText);
                CMenuItem__Draw(text);
                scoreTextTime = 0.0f;
            }
            AvatarBoardState__UpdateAir(this, ts, dt);
            AvatarTrickTracker__UpdateInAir(&tracker, dt, &result, avatar->input);
            AvatarBoardState__ApplyTrickResult(this, &result, dt);
        } else {
            hasBeenGrounded = 1;
            canFlip = 0;
            if (!wasGrounded) {
                // Landed backwards: the rider turns around and rides on the other way.
                float yaw = AbsDouble(WrapPi(Angles(&tracker).y * kDegToRad) * kRadToDeg);
                if (yaw > 90.0f && tracker.state != RAIL_RIDING && tracker.state != RAIL_LEAVING) {
                    if (Angles(&tracker).y < 0.0f) AvatarTrickTracker__SetAngle(&tracker, Angles(&tracker).y + 180.0f, 1);
                    else AvatarTrickTracker__SetAngle(&tracker, Angles(&tracker).y - 180.0f, 1);
                    flipped ^= 1;
                }
                AvatarTrickTracker__Land(&tracker, dt, &result, avatar->input, &pos, &boardUp, &right, &normal, 0);
                AvatarBoardState__ApplyTrickResult(this, &result, dt);
            }
            // The time of the last jump stays on the screen for 5 seconds.
            scoreTextTime += dt;
            if (scoreTextTime > 5.0f) {
                TextItem* text = &scoreText;
                CTextItem__SetText(text, "");
                CMenuItem__Draw(text);
            }
            if (airTime > 0.0f) {
                airTime = (float)(int)(airTime * 100.0f);
                totalAirTime += airTime * 0.01f;
                TextItem* text = &scoreText;
                CMenuItem__SetColorRGBA8(text, 0x20, 0xff, 0x20, 0xff);
                CMenuItem__Draw(text);
                scoreTextTime = 0.0f;
            }
            airTime = 0.0f;
            AvatarBoardState__UpdateGround(this, ts, dt);
            AvatarTrickTracker__UpdateOnGround(&tracker, dt, &result, avatar->input, &pos, &boardUp, &right, &normal);
            AvatarBoardState__ApplyTrickResult(this, &result, dt);
        }
    }
    AvatarTrickTracker__UpdateAngles(&tracker, 1, dt);
    int track = 0;
    ToRadians(modelAngles, tracker.angles);
    AvatarBoardState__RotateModel(this, modelAngles);
    AvatarBoardState__UpdateAnimation(this, dt);
    if (grounded && !slipping && !crash) track = 1;
    if (tracker.state && Rail(&tracker)) track = 0;
    if (track) {
        Vec3f v;
        v = avatar->vel;
        if (hadTrack && groundDistances[3] < 5000.0f) TireTrack__Update((TireTrack*)avatar->snowTrack, &groundPoints[3], &v, 1);
        else TireTrack__Update((TireTrack*)avatar->snowTrack, &groundPoints[3], &v, 0);
    }
    if (boostTime > 0.0f) boostTime -= dt;
    if (boostTime < 0.0f) boostTime = 0.0f;
    hadTrack = track;
    wasGrounded = grounded;
}

// Acts on the result of the trick tracker: turns the rider, starts the animation, fills the adrenaline meter with the score
// (up to 1), crashes harder the faster the board is, and adds the feathers unless it crashed.
extern "C" void AvatarBoardState__ApplyTrickResult(AvatarBoardState* self, TrickResult* result, float dt)
{
    U32 flags = result->flags;
    if (flags & kTrickRollLeft) AvatarTrickTracker__Turn(&self->tracker, gTrickRollRate * dt, 0);
    if (flags & kTrickRollRight) AvatarTrickTracker__Turn(&self->tracker, -gTrickRollRate * dt, 0);
    if (flags & kTrickSpinLeft) AvatarTrickTracker__Turn(&self->tracker, gTrickSpinRate * dt, 1);
    if (flags & kTrickSpinRight) AvatarTrickTracker__Turn(&self->tracker, -gTrickSpinRate * dt, 1);
    if (self->canFlip) {
        if (flags & kTrickFlipLeft) AvatarTrickTracker__Turn(&self->tracker, gTrickFlipRate * dt, 2);
        if (flags & kTrickFlipRight) AvatarTrickTracker__Turn(&self->tracker, -gTrickFlipRate * dt, 2);
    }
    if (result->animation) CAvatar__StartAnimation(self->avatar, (U16)result->animation, 0, 0, 0, 1);
    if (result->score) {
        self->adrenaline += (float)result->score / (float)self->adrenalineMaxScore;
        if (self->adrenaline > 1.0f) self->adrenaline = 1.0f;
    }
    if (result->flags & kTrickCrash) {
        float bounce = result->bounce;
        Vec3f v = AvatarBoardState__GetWorldVelocity(self, 0);
        float strength = v.Length() / self->maxSpeed;
        if (strength > 1.0f) strength = 1.0f;
        if (strength < 0.1f) strength = 0.1f;
        strength *= 4.0f;
        AvatarBoardState__Crash(self, bounce * strength);
    }
    if (result->feathers && !(result->flags & kTrickCrash)) {
        AvatarInventory__AddItem(self->avatar->inventory, 3, 0, (float)result->feathers);
        self->tracker.feathersCollected = 0;
    }
    if (result->flags & kTrickHalfTurn) Sfx__Play3D("rotation_air", self->avatar, 1.0f, 0.0f, 0);
    if (result->flags & kTrickLanded) SayLine(self->avatar, "successful_grunt", 1.0f);
}

// Every 60 to 120 seconds a hawk screeches somewhere above the rider, within 30 units on each axis.
void AvatarBoardState::EndStep(F32 dt)
{
    soundTimer -= dt;
    if (soundTimer > 0.0f) return;
    soundTimer = RandRange(&gRandomSeed, 60.0f, 120.0f);
    float x = X(avatar->pos) + RandRange(&gRandomSeed, -30.0f, 30.0f);
    float y = Y(avatar->pos) + RandRange(&gRandomSeed, 0.0f, 30.0f);
    float z = Z(avatar->pos) + RandRange(&gRandomSeed, -30.0f, 30.0f);
    soundPos.Set(x, y, z);
    soundDirection.Set(RandRange(&gRandomSeed, -1.0f, 1.0f),
                       RandRange(&gRandomSeed, -1.0f, 1.0f),
                       RandRange(&gRandomSeed, -1.0f, 1.0f));
    soundDirection.Normalize();
    Sound__Play3DWithVolumePitch("Hawk_screech", &soundPos, &soundDirection, 0, 1.0f, 0.0f);
}

void AvatarBoardState::AfterSteps() {}

// Turns the main bone of the model by angles (radians) about a point 0.5 above the ground. When the board is flipped the
// model is mirrored.
extern "C" void AvatarBoardState__RotateModel(AvatarBoardState* self, const Vec3f& angles)
{
    Bone* bone;
    Mtx44 r;
    if (!Skeleton__FindBoneByName(self->avatar->ts->skeleton, &bone, "main"))
        Skeleton__FindBoneByName(self->avatar->ts->skeleton, &bone, "jujujuniorsnowb");
    Bone__SetNoRest(bone, 0);
    Vec3f pivot = bone->def->bind.Pos();
    Mtx44& m = bone->local;
    m.SetTranslate(pivot.x, 0.5f, pivot.z);
    r.SetIdentity();
    r.SetRotX(angles.x);
    m = r * m;
    r.SetRotZ(angles.z);
    m = r * m;
    r.SetRotY(angles.y);
    m = r * m;
    if (self->flipped) {
        Vec3f forward;
        forward = m.Fwd();
        m.SetFwd(-forward);
        self->avatar->ts->flags |= 2;
    } else {
        self->avatar->ts->flags &= ~2;
    }
    r.SetTranslate(-pivot.x, -0.5f, -pivot.z);
    m = r * m;
    Bone__MarkTransformDirty(bone);
}

// Side to which the rider steers: -1 left, 0 or 1 right, the other way round while the board is flipped.
static inline int SteerSide(const AvatarBoardState* self)
{
    int side = 0;
    if (self->steer < kDegToRad * -5.0f) side = -1;
    else if (self->steer > kDegToRad * 5.0f) side = 1;
    if (self->flipped) side = -side;
    return side;
}

// Chooses the riding animation from the one that plays: variants for steering and for the slope, a hop to push off when the
// board is slow, and the crouch while the jump button is held. stickY is the y position of the stick: pulled back it brakes.
extern "C" void AvatarBoardState__UpdateAnimation(AvatarBoardState* self, float dt)
{
    ts_Actor* ts = self->avatar->ts;
    int label = ts->threads[TS_THREAD_ANIM]->label;
    if (self->avatar->healthState == 3) return;
    if (label == 0) {
        CAvatar__StartAnimation(self->avatar, BOARD_ANIM_STAND, 0, 0, 0, 1);
        label = BOARD_ANIM_STAND;
    }
    if (self->justBegan) {
        self->justBegan = 0;
        return;
    }
    if ((label & 0xff) != BOARD_KIND_CRASH) self->tracker.enabled = 1;
    if (self->grounded && !self->tracker.rail) {
        if (self->stickY < -0.8f && self->velocity.x > 0.0f && !self->slipping) {
            self->velocity.x -= dt * 15.0f;
            if (self->velocity.x < 0.0f) self->velocity.x = 0.0f;
        }
        if ((label & 0xff) == BOARD_KIND_GLIDE || (label & 0xff) == BOARD_KIND_CROUCH) {
            // Ground under the middle of the board against that under its nose.
            float d = self->groundDistances[3] - self->groundDistances[0];
            if (d < -0.05f) CAvatar__StartAnimation(self->avatar, BOARD_ANIM_SLOPE_DOWN, 0, 0, 0, 1);
            else if (d > 0.05f) CAvatar__StartAnimation(self->avatar, BOARD_ANIM_SLOPE_UP, 0, 0, 0, 1);
            label = ts->threads[TS_THREAD_ANIM]->label;
        }
        if ((label & 0xff) == BOARD_KIND_STAND) {
            if (self->velocity.x != 0.0f) CAvatar__StartAnimation(self->avatar, BOARD_ANIM_GLIDE, 0, 0, 0, 1);
        } else if ((label & 0xff) == BOARD_KIND_GLIDE) {
            int side = SteerSide(self);
            if (side < 0) {
                float t = Abs(self->stickX);
                if (t > 0.8f) CAvatar__StartAnimation(self->avatar, BOARD_ANIM_GLIDE_LEFT_3, 0, 0, 0, 1);
                else if (t > 0.4f) CAvatar__StartAnimation(self->avatar, BOARD_ANIM_GLIDE_LEFT_2, 0, 0, 0, 1);
                else CAvatar__StartAnimation(self->avatar, BOARD_ANIM_GLIDE_LEFT, 0, 0, 0, 1);
            } else if (side > 0) {
                float t = Abs(self->stickX);
                if (t > 0.8f) CAvatar__StartAnimation(self->avatar, BOARD_ANIM_GLIDE_RIGHT_3, 0, 0, 0, 1);
                else if (t > 0.4f) CAvatar__StartAnimation(self->avatar, BOARD_ANIM_GLIDE_RIGHT_2, 0, 0, 0, 1);
                else CAvatar__StartAnimation(self->avatar, BOARD_ANIM_GLIDE_RIGHT, 0, 0, 0, 1);
            } else {
                CAvatar__StartAnimation(self->avatar, BOARD_ANIM_GLIDE, 0, 0, 0, 1);
            }
        } else if ((label & 0xff) == BOARD_KIND_CROUCH) {
            int side = SteerSide(self);
            if (side < 0) CAvatar__StartAnimation(self->avatar, BOARD_ANIM_CROUCH_LEFT, 0, 0, 0, 1);
            else if (side > 0) CAvatar__StartAnimation(self->avatar, BOARD_ANIM_CROUCH_RIGHT, 0, 0, 0, 1);
            else CAvatar__StartAnimation(self->avatar, BOARD_ANIM_CROUCH, 0, 0, 0, 1);
        }
        int steep = self->slopePitch < -10.0f;
        float hop = 0.0f;               // speed that the hop adds
        if ((label & 0xff) != BOARD_KIND_HOP && (label & 0xff) != BOARD_KIND_CRASH) {
            if (self->velocity.x < 2.5f && self->velocity.x > -0.5f && self->stickY > 0.8f) hop = 6.0f;
            else if (self->stickY >= 0.0f && Abs(self->slopePitch) < 15.0f && Abs(self->velocity.x) < 6.0f) hop = 8.0f;
        }
        int start = 1;
        if (hop <= 0.0f || self->hopDelay > 0.0f) start = 0;
        if (self->slipping && steep) start = 0;
        if (start) {
            CAvatar__StartAnimation(self->avatar, BOARD_ANIM_HOP, 0, 0, 0, 1);
            self->velocity.x += hop;
            Sfx__Play3D("hop_on_board", self->avatar, 1.0f, 0.0f, 0);
            self->hopDelay = 1.0f;
        }
    }
    if (AvatarInput__IsHeld(self->avatar->input, AVATAR_INPUT_A) && (label & 0xff) == BOARD_KIND_GLIDE)
        CAvatar__StartAnimation(self->avatar, BOARD_ANIM_CROUCH, 0, 0, 0, 1);
}
