// The snowboard ride of the avatar, frame by frame: crashes into walls, the race HUD, boost, tricks and the riding animations.
#define OWNS_8016C4E8
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/camera.h"
#include "game/collision.h"
#include "game/engine.h"
#include "game/events.h"
#include "game/level.h"
#include "game/menu.h"
#include "game/model.h"
#include "game/path.h"
#include "game/save.h"
#include "game/script.h"
#include "game/world.h"

// What the trick tracker found in one step (AvatarTrickTracker__UpdateTricks, AvatarTrickTracker__Land).
struct TrickResult {
    U32 flags;                          // kTrick... below
    S32 animation;                      // to start, 0 for none
    S32 points;
    F32 bounce;                         // strength of a hit against a wall
    S32 feathers;                       // earned with the trick
};

// AvatarTrickTracker::state
enum {
    kRailNone = 0,
    kRailApproach = 1,
    kRailGrind = 2,
    kRailLeft = 3                       // came off the end
};

// Low byte of a script label of the avatar: what the ride animation shows. The high byte is the variant.
enum {
    kRideStand = 1,
    kRideGlide = 2,
    kRideCrouch = 3,
    kRideWipeout = 6,
    kRideHop = 8
};

enum { kEventRideOver = 0x68 };         // the race or the trick run has ended

extern "C" {
void AvatarBoardState__Finish(AvatarBoardState* self);
void AvatarBoardState__ApplyTrickResult(AvatarBoardState* self, TrickResult* result, float dt);
void AvatarBoardState__RotateModel(AvatarBoardState* self, const Vec3f& angles);
void AvatarBoardState__UpdateAnimation(AvatarBoardState* self, float dt);

int FindPathGroup(char* paths, const char* name) asm("PathManager__GetGroupMask");
char* PathMgr() asm("GetPathMgr");
void SendEvent(CEventDispatcher*, int id, F32* data, void* sender, void* to) asm("CEventDispatcher__SendTo");
void ContactSurfaces(Contact*, Vec3f* point, Vec3f* normal, U8* a, U8* b) asm("Contact__GetSurfaces");
void DrawDebugLine(const Vec3f& a, const Vec3f& b, int color) asm("DebugDraw__Line_801BDA74");
int SpawnEffect(const char* name, Vec3f* pos, Vec3f* dir, F32* speed, int, float, float, int, float, float, int, int, int, int)
    asm("ParticleEffect__Spawn");
int SayLine(CAvatar*, const char* line, float chance) asm("CAvatar__Say");
int FindBone(Skeleton*, Bone** out, const char* name) asm("Skeleton__FindBoneByName");
int PlaySoundAt(const char* name, Vec3f* pos, Vec3f* dir, int, float volume, float pitch) asm("Sound__Play3DWithVolumePitch");

extern F32 lbl_80406F8C;                // 180 / pi
extern S32 lbl_80405F88;                // random seed
extern GP(char) lbl_8040513C;           // the AvatarSurface records by pairs of surface types
extern char lbl_803E0370[];             // display shake
extern char lbl_803A369C[];             // the tricks that count during a boost
extern S32 lbl_8040514C;                // debug switch, 1: the board stands still and the path of the rail is shown

// Only the debug display of Step uses these.
extern Vec3f lbl_803C6400, lbl_803C640C, lbl_803C6418, lbl_803C6424, lbl_803C6430, lbl_803C643C, lbl_803C6448, lbl_803C6454;
extern F32 lbl_80405154, lbl_80405158;  // distance along the rail and speed
extern S32 lbl_8040515C;

// TrickResult::flags. The first six turn the board about an axis, or back.
extern const U32 kTrickTurnX asm("lbl_8040516C");
extern const U32 kTrickTurnY asm("lbl_80405170");
extern const U32 kTrickTurnZ asm("lbl_80405174");
extern const U32 kTrickTurnXBack asm("lbl_80405178");
extern const U32 kTrickTurnYBack asm("lbl_8040517C");
extern const U32 kTrickTurnZBack asm("lbl_80405180");
extern const U32 kTrickWallHit asm("lbl_80405188");
extern const U32 kTrickRotationSound asm("lbl_8040518C");
extern const U32 kTrickLanded asm("lbl_80405190");
// Turn rates of the tricks, 225 degrees per second each.
extern F32 trickRateY asm("lbl_80405160");
extern F32 trickRateX asm("lbl_80405164");
extern F32 trickRateZ asm("lbl_80405168");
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

static inline void SubY(Vec3f& v, float d) { v.y -= d; }

static inline int Score(const AvatarTrickTracker* tricks) { return tricks->total; }
static inline int HasNoRail(const AvatarTrickTracker* tricks) { return tricks->rail == 0; }
static inline SplinePath* Rail(const AvatarTrickTracker* tricks) { return (SplinePath*)tricks->rail; }
static inline const Vec3f& Angles(const AvatarTrickTracker* tricks) { return tricks->angles; }
static inline void ClearStepValue(AvatarTrickTracker* tricks) { tricks->unk_4C = 0; }

static inline bool SameSign(float a, float b)
{
    if (a == 0.0f || b == 0.0f) return true;
    if (a < 0.0f && b < 0.0f) return true;
    return a > 0.0f && b > 0.0f;
}

// Script method: always answers 1.
extern "C" void GetBoardWallOrientation(AvatarBoardState* self, int thread) { AvatarPushInt((char*)self->avatar, 1, thread); }

// The end of the ride goes to the script of the level as well.
void AvatarBoardState::HandleEvent(int id, void* data, CActor* sender)
{
    if ((U16)id == kEventRideOver) {
        AvatarBoardState__Finish(this);
        AnimScript__CallActorLabel((char*)&gWorld->script->script, 1, id, (int)data, (int)sender);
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
    ContactSurfaces(contact, &point, &normal, &surfaceA, &surfaceB);
    int id;
    // Compares the state, not the avatar, so it is always surfaceB.
    if ((void*)this == (void*)contact->b) id = surfaceA;
    else id = surfaceB;
    AvatarSurface* surface = (AvatarSurface*)AvatarSurfaceRecord__Find(lbl_8040513C, unk_958, id);
    if (!AvatarBoardState__IsSurfaceFrictionless(this, surface) && AvatarBoardState__IsSurfaceRideable(this, (char*)surface)) return;
    if (AvatarBoardState__IsSurfaceFrictionless(this, surface)) {
        boostTime = 0.0f;
        unk_A2C = 0.0f;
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
        if ((U8)ts_GetCurrentScript((char*)avatar->ts, 0) == kRideWipeout) return;
        Vec3f v = AvatarBoardState__GetWorldVelocity(this, 0);
        float one = 1.0f;
        float strength = v.Length() / maxSpeed;
        if (strength > one) strength = one;
        if (strength < 0.1f) strength = 0.1f;
        AvatarBoardState__Crash(this, strength * 4.0f);
        Vec3f offset = ToLocal(point - avatar->pos, avatar->rot);
        float yaw = Atan2N(-normal.x, -normal.z);
        AvatarTrickTracker__DropTrick(tricks, 0.0f, (char*)avatar->input);
        AvatarTrickTracker__Fail((char*)tricks);
        AvatarTrickTracker__TurnTo(tricks, 0, 0.0f);
        AvatarTrickTracker__TurnTo(tricks, 1, 0.0f);
        AvatarTrickTracker__TurnTo(tricks, 2, 0.0f);
        if (flipped) AvatarTrickTracker__TurnTo(tricks, 1, -85.0f);
        else AvatarTrickTracker__TurnTo(tricks, 1, 85.0f);
        avatar->pos = point - offset * avatar->rot;
        avatar->pos += normal * 0.01f;
        AvatarSetScriptVarFloat(avatar, "sinWallAngle", __builtin_fabs(normal.y), 0);
        CAvatar__StartAnimation(avatar, 0x2500, 1, 0, 0, 1);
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
    BoardMeter__Destroy((char*)self->avatar->playerIndex);
    Sound__SetHandleVolume((void*)self->sounds[0], 0.0f);
    Sound__SetHandleVolume((void*)self->sounds[1], 0.0f);
    SfxLoop__Stop(&self->sounds[7]);
}

// Once per frame: runs the ride only while the player controls the avatar, updates the adrenaline meter, turns the board
// around when it slides backwards, warns when the rider goes against the path "TheRightWay", and shows the air time or the
// score.
void AvatarBoardState::Think()
{
    if (CAvatar__IsControlEnabled((char*)avatar) && unk_974 == 0) {
        unk_944 = 0;
        unk_974 = 1;
        if (avatar->snowSprayEmitter) Emitter__Activate((void*)avatar->snowSprayEmitter);
        finished = 0;
        done = 0;
        AvatarTrickTracker__HideTexts(&tracker, 0);
    }
    if (!CAvatar__IsControlEnabled((char*)avatar)) {
        unk_974 = 0;
        unk_944 = 1;
        if (avatar->snowSprayEmitter) Emitter__Deactivate((void*)avatar->snowSprayEmitter);
        AvatarTrickTracker__HideTexts(&tracker, 1);
    }
    if (avatar->input) {
        unk_948 = 0;
    } else {
        unk_948 = 0;
        unk_94C = 0.0f;
        unk_950 = 0.0f;
    }
    if (unk_A0C > 0.0f) unk_A0C -= gTime.dt;
    float glow = 0.0f;
    if (boostTime > 0.0f) {
        glow = unk_A2C * 1.8f + 0.1f;
        if (glow > 1.0f) glow = 1.0f;
    }
    float health = avatar->health / avatar->maxHealth;
    if (health < 0.0f) health = 0.0f;
    BoardMeter__Update(avatar->playerIndex, boostTime * (1.0f / 6.0f) + adrenaline, glow, health);
    Vec3f& speed = velocity;
    if (speed.x < -5.0f && (avatar->ts->threads[0]->label & 0xff) != kRideWipeout) {
        speed.x = -speed.x;
        speed.z = -speed.z;
        Vec3f forward;
        forward = avatar->rot.Row(0);
        avatar->rot.SetRow(0, -forward);
        avatar->yaw = WrapPi(Rad(180.0f) + avatar->yaw);
        pitch = -pitch;
        flipped ^= 1;
    }
    if ((avatar->ts->threads[0]->label & 0xff00) == 0x1900) tracker.enabled = 1;
    Path* path = (Path*)PathManager__FindPath(PathMgr(), "TheRightWay", FindPathGroup(PathMgr(), "TheRightWay"));
    if (path) {
        float distance = path->GetNearestDistance(avatar->pos);
        Vec3f point = path->EvaluateAtDistance(distance);
        Vec3f way = path->GetTangentAtDistance(distance);
        Vec3f v = avatar->vel;
        // More than 100 below the path: fallen off the course.
        if (avatar->pos.y - Y(point) < -100.0f && avatar->deathDelay == 0.0f && !IsDead(avatar)) {
            F32 delay;
            delay = 0.5f;
            SendEvent(&gEvents, EVENT_TO_AVATARS | EVENT_TO_ACTORS | EVENT_FALL_DEATH, &delay, 0, avatar);
        }
        SetY(way, 0.0f);
        SetY(v, 0.0f);
        way.Normalize();
        v.Normalize();
        float along = Dot(way, v);
        int wrong = 0;
        if (along < -cosf(Rad(30.0f))) wrong = avatar->stunTime <= 0.0f;
        if (wrong) unk_A10 += gTime.dt;
        else unk_A10 = 0.0f;
        if (wrong) {
            if (!SphereText__IsDrawable(&warningText) && unk_A10 > 1.0f) {
                CMenuItem__Show(&warningText);
                CMenuItem__Draw(&warningText);
            }
        } else {
            unk_A10 = 0.0f;
            if (SphereText__IsDrawable(&warningText)) {
                CMenuItem__Hide(&warningText);
                CMenuItem__Draw(&warningText);
            }
        }
    }
    float time = unk_934;
    int minutes = (int)(time * (1.0f / 60.0f));
    time -= (float)(minutes * 60);
    int seconds = (int)time;
    int hundredths = (int)((time - (float)seconds) * 100.0f);
    if (unk_970 == 0 && lbl_804050E8 == 0 && CAvatar__IsControlEnabled((char*)avatar)) {
        char text[64];
        switch (gWorld->setup->level) {
        case LEVEL_D_SNOW:
            CTextItem__SetText(&timerText, "");
            break;
        case LEVEL_D_SNOWTRICK:
            if ((S32)gWorld->setup->numPlayers > 1) sprintf(text, "Air Time: %d:%02d:%02d", minutes, seconds, hundredths);
            else sprintf(text, "Air Time: %d:%02d:%02d / %d:%02d:%02d", minutes, seconds, hundredths, 1, 0, 0);
            lbl_8040641C[avatar->playerIndex] = unk_934;
            CTextItem__SetText(&timerText, text);
            break;
        case LEVEL_D_SANDAIR:
            if ((S32)gWorld->setup->numPlayers > 1) sprintf(text, "Score: %d", Score(&tracker));
            else sprintf(text, "Score: %d / %d", Score(&tracker), 50000);
            lbl_8040641C[avatar->playerIndex] = (float)Score(&tracker);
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
    out.Set(degrees.x * lbl_80406F88, degrees.y * lbl_80406F88, degrees.z * lbl_80406F88);
}

// One step of the ride. Does nothing while the avatar is stunned or after the end of the ride; a dying avatar only falls.
void AvatarBoardState::Step(F32 dt)
{
    TrickResult result;
    Vec3f boardUp, normal, right, pos;
    Mtx44 m;
    if (gCameraMgr->stack.CurrentId() == kPathCam && unk_940 == 0) {
        unk_940 = 1;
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
        AvatarTrickTracker__Fail((char*)tricks);
        CTextItem__SetText(text, "");
        CMenuItem__Draw(text);
        if (avatar->snowSprayEmitter) Emitter__Deactivate((void*)avatar->snowSprayEmitter);
        if (avatar->turboTrailEmitter) Emitter__Deactivate((void*)avatar->turboTrailEmitter);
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
    if (lbl_8040514C == 0 && unk_944 == 0) {
        // Leaning into a turn raises the limit of the lean, up to 180 degrees.
        if (SameSign(turn, bodyLean) && Abs(turn) > 0.25f) {
            float limit = lbl_80406F88 * 180.0f;
            float rate = limit - lbl_80406F88 * 60.0f;
            float half = dt * 0.5f;
            maxLean += rate * half * Abs(turn);
            if (maxLean > limit) maxLean = limit;
        }
        if (grounded && tracker.state != kRailGrind) {
            if (wasGrounded) AvatarBoardState__TiltToGround(this, &groundNormal, avatar->yaw, dt, 1);
            else AvatarBoardState__TiltToGround(this, &groundNormal, avatar->yaw, dt, 1);
        }
        AvatarBoardState__Move((char*)this, dt);
    }
    ((BoardCamera*)CameraList__Find(&avatar->camera->stack, kBoardCam))->SetAirborne(tracker.state);
    AvatarBoardState__ProbeGroundPoints(this);
    if (lbl_8040514C == 1) {
        Vec3f x(1.0f, 0.0f, 0.0f), y(0.0f, 1.0f, 0.0f), z(0.0f, 0.0f, 1.0f);
        DrawDebugLine(lbl_803C6400, lbl_803C640C, 1);
        DrawDebugLine(Minus(lbl_803C6400, Times(x, 0.25f)), Plus(lbl_803C6400, Times(x, 0.25f)), 2);
        DrawDebugLine(Minus(lbl_803C6400, Times(y, 0.25f)), Plus(lbl_803C6400, Times(y, 0.25f)), 2);
        DrawDebugLine(Minus(lbl_803C6400, Times(z, 0.25f)), Plus(lbl_803C6400, Times(z, 0.25f)), 2);
        DrawDebugLine(lbl_803C6418, lbl_803C6424, 0);
        DrawDebugLine(Minus(lbl_803C6418, Times(x, 0.25f)), Plus(lbl_803C6418, Times(x, 0.25f)), 2);
        DrawDebugLine(Minus(lbl_803C6418, Times(y, 0.25f)), Plus(lbl_803C6418, Times(y, 0.25f)), 2);
        DrawDebugLine(Minus(lbl_803C6418, Times(z, 0.25f)), Plus(lbl_803C6418, Times(z, 0.25f)), 2);
        DrawDebugLine(lbl_803C6430, lbl_803C643C, 2);
        DrawDebugLine(Minus(lbl_803C6430, Times(x, 0.25f)), Plus(lbl_803C6430, Times(x, 0.25f)), 2);
        DrawDebugLine(Minus(lbl_803C6430, Times(y, 0.25f)), Plus(lbl_803C6430, Times(y, 0.25f)), 2);
        DrawDebugLine(Minus(lbl_803C6430, Times(z, 0.25f)), Plus(lbl_803C6430, Times(z, 0.25f)), 2);
        DrawDebugLine(lbl_803C6448, lbl_803C6454, 2);
        DrawDebugLine(Minus(lbl_803C6448, Times(x, 0.25f)), Plus(lbl_803C6448, Times(x, 0.25f)), 2);
        DrawDebugLine(Minus(lbl_803C6448, Times(y, 0.25f)), Plus(lbl_803C6448, Times(y, 0.25f)), 2);
        DrawDebugLine(Minus(lbl_803C6448, Times(z, 0.25f)), Plus(lbl_803C6448, Times(z, 0.25f)), 2);
        SplinePath* rail = Rail(&tracker);
        if (!rail) return;
        SplinePath* path = rail;        // the rail, then the other one of the pair
        path->DebugDraw();
        ((SplinePath*)Rail__GetOtherPath((char*)path))->DebugDraw();
        lbl_80405154 += lbl_80405158 * dt;
        if (lbl_80405154 > CPath__GetLength(path)) lbl_80405154 = 0.0f;
        if (lbl_80405154 > CPath__GetLength(Rail__GetOtherPath((char*)path))) lbl_80405154 = 0.0f;
        {
            Vec3f point, dir;
            point = rail->EvaluateAtDistance(lbl_80405154);
            dir = rail->GetTangentAtDistance(lbl_80405154);
            DrawDebugLine(point, Plus(point, dir), 0);
            DebugDraw__Point_801BDB48(&point, 0, 0.1f);
        }
        path = (SplinePath*)Rail__GetOtherPath((char*)rail);
        {
            Vec3f point, dir;
            point = path->EvaluateAtDistance(lbl_80405154);
            dir = path->GetTangentAtDistance(lbl_80405154);
            DrawDebugLine(point, Plus(point, dir), 0);
            DebugDraw__Point_801BDB48(&point, 0, 0.1f);
        }
        if (AvatarInput__IsHeld((char*)avatar->input, 15)) lbl_80405158 *= 0.95f;
        if (AvatarInput__IsHeld((char*)avatar->input, 13)) lbl_80405158 *= 1.05f;
        if (AvatarInput__IsHeld((char*)avatar->input, 12)) lbl_8040515C ^= 1;
        if (lbl_80405158 < 0.0f) lbl_80405158 = 0.0f;
        if (lbl_80405158 > 20.0f) lbl_80405158 = 20.0f;
        return;
    }
    if (unk_944 == 0) {
        AvatarBoardState__UpdateGrounded(this, dt);
        CActor__SetAnimScriptVarInt((char*)avatar, "onGround", grounded, 0);
        AvatarBoardState__GetTrickMatrix(this, &m);
        pos = avatar->pos;
        boardUp = m.Up();
        right = m.Right();
        normal = groundNormal;
        if (boostTime > 0.0f && unk_964 == 0) {
            if (!boosting) {
                DisplayShake__AddTimed(lbl_803E0370, 2, 9999.0f, 1.0f);
                Sfx__Play3D("turbo", avatar, 1.0f, 1.0f, &sounds[7]);
                if (avatar->turboTrailEmitter) Emitter__Activate((void*)avatar->turboTrailEmitter);
                Vec3f v;
                v = avatar->vel;
                F32 speed = v.Length();
                v.Normalize();
                if (speed < 0.001f)
                    SpawnEffect("Turbo", &avatar->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
                else
                    SpawnEffect("Turbo", &avatar->pos, &v, &speed, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
                boosting = 1;
            }
        }
        if (!(boostTime > 0.0f) || unk_964) {
            if (boosting) {
                boostTime = 0.0f;
                DisplayShake__Reset(lbl_803E0370);
                SfxLoop__Stop(&sounds[7]);
                if (avatar->turboTrailEmitter) Emitter__Deactivate((void*)avatar->turboTrailEmitter);
                boosting = 0;
            }
        }
        if (boostTime > 0.0f && (int)tracker.lanes != (int)lbl_803A369C) {
            AvatarTrickTracker__ClearTricks(&tracker);
            AvatarTrickTracker__AddTricks(&tracker, lbl_803A369C);
            tracker.lanes = lbl_803A369C;
        }
        if (!grounded) {
            if (unk_93C) {
                char timeText[16];
                airTime += dt;
                int seconds = (int)airTime;
                sprintf(timeText, "%d:%02d", seconds, (int)((airTime - (float)seconds) * 100.0f));
                TextItem* text = &scoreText;
                CMenuItem__SetColorRGBA8((char*)text, 0xff, 0xff, 0x20, 0xff);
                if (gWorld->setup->level == LEVEL_D_SNOWTRICK) CTextItem__SetText(text, timeText);
                CMenuItem__Draw(text);
                unk_938 = 0.0f;
            }
            AvatarBoardState__UpdateAir(this, ts, dt);
            AvatarTrickTracker__UpdateInAir(&tracker, dt, &result, (char*)avatar->input);
            AvatarBoardState__ApplyTrickResult(this, &result, dt);
        } else {
            unk_93C = 1;
            unk_A04 = 0;
            if (!wasGrounded) {
                // Landed backwards: the rider turns around and rides on the other way.
                float yaw = AbsDouble(WrapPi(Angles(&tracker).y * lbl_80406F88) * lbl_80406F8C);
                if (yaw > 90.0f && tracker.state != kRailGrind && tracker.state != kRailLeft) {
                    if (Angles(&tracker).y < 0.0f) AvatarTrickTracker__SetAngle(&tracker, Angles(&tracker).y + 180.0f, 1);
                    else AvatarTrickTracker__SetAngle(&tracker, Angles(&tracker).y - 180.0f, 1);
                    flipped ^= 1;
                }
                AvatarTrickTracker__Land(&tracker, dt, &result, (char*)avatar->input, &pos, &boardUp, &right, &normal, 0);
                AvatarBoardState__ApplyTrickResult(this, &result, dt);
            }
            // The time of the last jump stays on the screen for 5 seconds.
            unk_938 += dt;
            if (unk_938 > 5.0f) {
                TextItem* text = &scoreText;
                CTextItem__SetText(text, "");
                CMenuItem__Draw(text);
            }
            if (airTime > 0.0f) {
                airTime = (float)(int)(airTime * 100.0f);
                unk_934 += airTime * 0.01f;
                TextItem* text = &scoreText;
                CMenuItem__SetColorRGBA8((char*)text, 0x20, 0xff, 0x20, 0xff);
                CMenuItem__Draw(text);
                unk_938 = 0.0f;
            }
            airTime = 0.0f;
            AvatarBoardState__UpdateGround(this, ts, dt);
            AvatarTrickTracker__UpdateOnGround(&tracker, dt, &result, (char*)avatar->input, &pos, &boardUp, &right, &normal);
            AvatarBoardState__ApplyTrickResult(this, &result, dt);
        }
    }
    AvatarTrickTracker__UpdateAngles(&tracker, 1, dt);
    int track = 0;
    ToRadians(acceleration, tracker.angles);
    AvatarBoardState__RotateModel(this, acceleration);
    AvatarBoardState__UpdateAnimation(this, dt);
    if (grounded && !unk_964 && !crash) track = 1;
    if (tracker.state && Rail(&tracker)) track = 0;
    if (track) {
        Vec3f v;
        v = avatar->vel;
        if (unk_960 && groundDistances[3] < 5000.0f) TireTrack__Update(avatar->snowTrack, &groundPoints[3], &v, 1);
        else TireTrack__Update(avatar->snowTrack, &groundPoints[3], &v, 0);
    }
    if (boostTime > 0.0f) boostTime -= dt;
    if (boostTime < 0.0f) boostTime = 0.0f;
    unk_960 = track;
    wasGrounded = grounded;
}

// Acts on the result of the trick tracker: turns the board, starts the animation, fills the adrenaline meter with the points
// (up to 1), throws the rider back from a wall, and adds the feathers unless a wall was hit.
extern "C" void AvatarBoardState__ApplyTrickResult(AvatarBoardState* self, TrickResult* result, float dt)
{
    U32 flags = result->flags;
    if (flags & kTrickTurnX) AvatarTrickTracker__Turn(&self->tracker, trickRateX * dt, 0);
    if (flags & kTrickTurnXBack) AvatarTrickTracker__Turn(&self->tracker, -trickRateX * dt, 0);
    if (flags & kTrickTurnY) AvatarTrickTracker__Turn(&self->tracker, trickRateY * dt, 1);
    if (flags & kTrickTurnYBack) AvatarTrickTracker__Turn(&self->tracker, -trickRateY * dt, 1);
    if (self->unk_A04) {
        if (flags & kTrickTurnZ) AvatarTrickTracker__Turn(&self->tracker, trickRateZ * dt, 2);
        if (flags & kTrickTurnZBack) AvatarTrickTracker__Turn(&self->tracker, -trickRateZ * dt, 2);
    }
    if (result->animation) CAvatar__StartAnimation(self->avatar, (U16)result->animation, 0, 0, 0, 1);
    if (result->points) {
        self->adrenaline += (float)result->points / (float)self->adrenalineMaxScore;
        if (self->adrenaline > 1.0f) self->adrenaline = 1.0f;
    }
    if (result->flags & kTrickWallHit) {
        float bounce = result->bounce;
        Vec3f v = AvatarBoardState__GetWorldVelocity(self, 0);
        float strength = v.Length() / self->maxSpeed;
        if (strength > 1.0f) strength = 1.0f;
        if (strength < 0.1f) strength = 0.1f;
        strength *= 4.0f;
        AvatarBoardState__Crash(self, bounce * strength);
    }
    if (result->feathers && !(result->flags & kTrickWallHit)) {
        AvatarInventory__AddItem(self->avatar->inventory, 3, 0, (float)result->feathers);
        self->tracker.unk_4C = 0;
    }
    if (result->flags & kTrickRotationSound) Sfx__Play3D("rotation_air", self->avatar, 1.0f, 0.0f, 0);
    if (result->flags & kTrickLanded) SayLine(self->avatar, "successful_grunt", 1.0f);
}

// Every 60 to 120 seconds a hawk screeches somewhere above the rider, within 30 units on each axis.
void AvatarBoardState::EndStep(F32 dt)
{
    soundTimer -= dt;
    if (soundTimer > 0.0f) return;
    soundTimer = RandRange(&lbl_80405F88, 60.0f, 120.0f);
    float x = X(avatar->pos) + RandRange(&lbl_80405F88, -30.0f, 30.0f);
    float y = Y(avatar->pos) + RandRange(&lbl_80405F88, 0.0f, 30.0f);
    float z = Z(avatar->pos) + RandRange(&lbl_80405F88, -30.0f, 30.0f);
    soundPos.Set(x, y, z);
    soundDirection.Set(RandRange(&lbl_80405F88, -1.0f, 1.0f),
                       RandRange(&lbl_80405F88, -1.0f, 1.0f),
                       RandRange(&lbl_80405F88, -1.0f, 1.0f));
    soundDirection.Normalize();
    PlaySoundAt("Hawk_screech", &soundPos, &soundDirection, 0, 1.0f, 0.0f);
}

void AvatarBoardState::AfterSteps() {}

// Turns the main bone of the model by angles (radians) about a point 0.5 above the ground. When the board is flipped the
// model is mirrored.
extern "C" void AvatarBoardState__RotateModel(AvatarBoardState* self, const Vec3f& angles)
{
    Bone* bone;
    Mtx44 r;
    if (!FindBone(self->avatar->ts->skeleton, &bone, "main"))
        FindBone(self->avatar->ts->skeleton, &bone, "jujujuniorsnowb");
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

// Side to which the rider steers: -1, 0 or 1, the other way round while the board is flipped.
static inline int SteerSide(const AvatarBoardState* self)
{
    int side = 0;
    if (self->steer < lbl_80406F88 * -5.0f) side = -1;
    else if (self->steer > lbl_80406F88 * 5.0f) side = 1;
    if (self->flipped) side = -side;
    return side;
}

// Chooses the riding animation from the one that plays: variants for steering and for the slope, a hop to push off when the
// board is slow, and the crouch while the jump input (4) is held. unk_9DC is the y position of the stick: pulled back it brakes.
extern "C" void AvatarBoardState__UpdateAnimation(AvatarBoardState* self, float dt)
{
    ts_Actor* ts = self->avatar->ts;
    int label = ts->threads[0]->label;
    if (self->avatar->healthState == 3) return;
    if (label == 0) {
        CAvatar__StartAnimation(self->avatar, 0x101, 0, 0, 0, 1);
        label = 0x101;
    }
    if (self->unk_96C) {
        self->unk_96C = 0;
        return;
    }
    if ((label & 0xff) != kRideWipeout) self->tracker.enabled = 1;
    if (self->grounded && !self->tracker.rail) {
        if (self->unk_9DC < -0.8f && self->velocity.x > 0.0f && !self->unk_964) {
            self->velocity.x -= dt * 15.0f;
            if (self->velocity.x < 0.0f) self->velocity.x = 0.0f;
        }
        if ((label & 0xff) == kRideGlide || (label & 0xff) == kRideCrouch) {
            // Ground under the middle of the board against that under its nose.
            float d = self->groundDistances[3] - self->groundDistances[0];
            if (d < -0.05f) CAvatar__StartAnimation(self->avatar, 0x1507, 0, 0, 0, 1);
            else if (d > 0.05f) CAvatar__StartAnimation(self->avatar, 0x1607, 0, 0, 0, 1);
            label = ts->threads[0]->label;
        }
        if ((label & 0xff) == kRideStand) {
            if (self->velocity.x != 0.0f) CAvatar__StartAnimation(self->avatar, 0x202, 0, 0, 0, 1);
        } else if ((label & 0xff) == kRideGlide) {
            int side = SteerSide(self);
            if (side < 0) {
                float t = Abs(self->turn);
                if (t > 0.8f) CAvatar__StartAnimation(self->avatar, 0x702, 0, 0, 0, 1);
                else if (t > 0.4f) CAvatar__StartAnimation(self->avatar, 0x502, 0, 0, 0, 1);
                else CAvatar__StartAnimation(self->avatar, 0x302, 0, 0, 0, 1);
            } else if (side > 0) {
                float t = Abs(self->turn);
                if (t > 0.8f) CAvatar__StartAnimation(self->avatar, 0x802, 0, 0, 0, 1);
                else if (t > 0.4f) CAvatar__StartAnimation(self->avatar, 0x602, 0, 0, 0, 1);
                else CAvatar__StartAnimation(self->avatar, 0x402, 0, 0, 0, 1);
            } else {
                CAvatar__StartAnimation(self->avatar, 0x202, 0, 0, 0, 1);
            }
        } else if ((label & 0xff) == kRideCrouch) {
            int side = SteerSide(self);
            if (side < 0) CAvatar__StartAnimation(self->avatar, 0x903, 0, 0, 0, 1);
            else if (side > 0) CAvatar__StartAnimation(self->avatar, 0xa03, 0, 0, 0, 1);
            else CAvatar__StartAnimation(self->avatar, 0xb03, 0, 0, 0, 1);
        }
        int steep = self->slopePitch < -10.0f;
        float hop = 0.0f;               // speed that the hop adds
        if ((label & 0xff) != kRideHop && (label & 0xff) != kRideWipeout) {
            if (self->velocity.x < 2.5f && self->velocity.x > -0.5f && self->unk_9DC > 0.8f) hop = 6.0f;
            else if (self->unk_9DC >= 0.0f && Abs(self->slopePitch) < 15.0f && Abs(self->velocity.x) < 6.0f) hop = 8.0f;
        }
        int start = 1;
        if (hop <= 0.0f || self->unk_A0C > 0.0f) start = 0;
        if (self->unk_964 && steep) start = 0;
        if (start) {
            CAvatar__StartAnimation(self->avatar, 0x1a08, 0, 0, 0, 1);
            self->velocity.x += hop;
            Sfx__Play3D("hop_on_board", self->avatar, 1.0f, 0.0f, 0);
            self->unk_A0C = 1.0f;
        }
    }
    if (AvatarInput__IsHeld((char*)self->avatar->input, 4) && (label & 0xff) == kRideGlide)
        CAvatar__StartAnimation(self->avatar, 0xb03, 0, 0, 0, 1);
}
