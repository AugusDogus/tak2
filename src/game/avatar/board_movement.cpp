// How the snowboard moves: its orientation, the ground probes, grinding on rails, landing, and the updates in the air and on the ground.
#define OWNS_80170A74
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/collision.h"
#include "game/offset.h"
#include "game/path.h"
#include "game/query.h"
#include "game/script.h"

extern "C" {
extern F32 lbl_80406F8C;                    // 180 / pi
extern GP(char) lbl_8040513C;               // the record with the AvatarSurface of each pair of avatar and level surface
extern Vec3f normalSum asm("lbl_803BF7AC");
extern S32 normalSumIsSet asm("lbl_80405BB0");

PathManager* GetPathManager() asm("GetPathMgr");
Path* FindNearestPath(void* manager, Vec3f pos, int groups) asm("PathManager__FindNearestPath");

void AvatarBoardState__GetTrickMatrix(AvatarBoardState* s, Mtx44* out);
Vec3f AvatarBoardState__GetSide(AvatarBoardState* s);
Vec3f AvatarBoardState__GetWorldVelocity(AvatarBoardState* s, int noDrift);
int AvatarBoardState__ProbeGround(AvatarBoardState* s, Vec3f* from, Vec3f* dir, RayHit* out, F32* height, int preferBelow);
int AvatarBoardState__IsHitFrictionless(AvatarBoardState* s, RayHit* hit);
int AvatarBoardState__IsSurfaceFrictionless(AvatarBoardState* s, AvatarSurface* surface);
int AvatarBoardState__IsHitRideable(AvatarBoardState* s, RayHit* hit);
int AvatarBoardState__IsSurfaceRideable(AvatarBoardState* s, AvatarSurface* surface);
void AvatarBoardState__ApproachRail(AvatarBoardState* s, float dt);
void AvatarBoardState__FindRail(AvatarBoardState* s, float dt);
void AvatarBoardState__GrindRail(AvatarBoardState* s, float dt);
void AvatarBoardState__SetOrientation(AvatarBoardState* s, Vec3f dir, Vec3f up);
void AvatarBoardState__ComputeSlope(AvatarBoardState* s, Vec3f* normal, float yaw);
}

// AvatarTrickTracker::state
enum RailState {
    RAIL_NONE = 0,
    RAIL_APPROACH = 1,      // the board is pulled to the rail
    RAIL_GRIND = 2,
    RAIL_LEFT = 3
};

// Script labels of the animations. A grind starts with one of four, by the angle between the board and the rail.
enum BoardAnimation {
    BOARD_ANIM_GRIND_FORWARD = 0x1B09,
    BOARD_ANIM_GRIND_SIDE_1 = 0x1C09,
    BOARD_ANIM_GRIND_SIDE_2 = 0x1D09,
    BOARD_ANIM_GRIND_BACKWARD = 0x1E09,
    BOARD_ANIM_LEAVE_RAIL = 0x2009
};

// AvatarBoardState::sounds
enum BoardSound {
    BOARD_SOUND_GLIDE = 0,
    BOARD_SOUND_ROCK = 1,
    BOARD_SOUND_CARVE = 2,
    BOARD_SOUND_RAIL = 4
};

enum { kGroundProbes = 7, kMiddleProbe = 3 };
#define kNoGround 5000.0f                   // distance of a probe that hit nothing
#define kBoardOnGround 0x10000000           // ts_Actor::scriptFlags

// Normals of the ground probes, from the nose to the tail.
#define GROUND_NORMALS(s) (&OFF(Vec3f, s, 0xBF8))

static inline int State(const AvatarTrickTracker& t) { return t.state; }
static inline float Deg(float rad) { return rad * lbl_80406F8C; }
static inline void SetRad(Vec3f& to, const Vec3f& deg) { to.Set(deg.x * lbl_80406F88, deg.y * lbl_80406F88, deg.z * lbl_80406F88); }
static inline Path* GetRail(const AvatarTrickTracker& t) { return (Path*)t.rail; }
static inline void SetRail(AvatarTrickTracker& t, Path* rail) { t.rail = rail; }
static inline int SameSign(float a, float b)
{
    if (a == 0.0f || b == 0.0f || (a < 0.0f && b < 0.0f)) return 1;
    return a > 0.0f && b > 0.0f;
}
static inline AvatarSurface* FindSurface(AvatarBoardState* s, int type)
{
    return (AvatarSurface*)AvatarSurfaceRecord__Find(lbl_8040513C, s->unk_958, type);
}
static inline void SetVolume(S32 sound, float volume) { Sound__SetHandleVolume((void*)sound, volume); }

extern "C" {
// The rotation of the avatar, turned by the angles of the trick (about y, then z, then x of the board).
void AvatarBoardState__GetTrickMatrix(AvatarBoardState* s, Mtx44* out)
{
    PORT_TEMP0(Vec3f, a);
    SetRad(a, s->tracker.angles);
    out->Set(s->avatar->rot);
    { PORT_TEMP0(Mtx44, r); r.SetRotX(a.x); *out = r * *out; }
    { PORT_TEMP0(Mtx44, r); r.SetRotZ(Z(a)); *out = r * *out; }
    { PORT_TEMP0(Mtx44, r); r.SetRotY(Y(a)); *out = r * *out; }
}

// The direction in which the board points.
Vec3f AvatarBoardState__GetFront(AvatarBoardState* s)
{
    Vec3f dir;
    dir = s->avatar->rot.Right();
    return dir;
}

// The direction of the sideways speed: on the ground it lies in the plane under the board.
Vec3f AvatarBoardState__GetSide(AvatarBoardState* s)
{
    Vec3f front;
    Vec3f side;
    if (s->grounded) {
        front = s->avatar->rot.Right();
        side = Cross(front, GROUND_NORMALS(s)[kMiddleProbe]);
    } else {
        side = s->avatar->rot.Fwd();
    }
    return side;
}

// Velocity in world space. In the air the drift is added to the sideways speed, unless noDrift is set.
Vec3f AvatarBoardState__GetWorldVelocity(AvatarBoardState* s, int noDrift)
{
    float up = Y(s->velocity);
    float sideways = Z(s->velocity);
    Vec3f v = s->velocity;
    Vec3f& r = v;
    if (s->grounded) {
        r.y = 0.0f;
        r.z = 0.0f;
        v = v * s->avatar->rot;
        r.y += up;
        Vec3f side;
        side = AvatarBoardState__GetSide(s);
        v += side * sideways;
    } else {
        if (!noDrift) r.z += s->unk_9E0 * s->driftSpeed;
        r.y = 0.0f;
        v = v * s->avatar->rot;
        r.y += up;
    }
    return v;
}

// All but the entity and the contact.
static inline void CopyHit(RayHit& to, const RayHit& from)
{
    to.actor = from.actor;
    to.pos = from.pos;
    to.normal = from.normal;
    to.material = from.material;
    to.surface = from.surface;
    to.t = from.t;
    to.pair = from.pair;
    to.hasColor = from.hasColor;
    to.shade = from.shade;
    to.color = from.color;
}
static inline void SetLimits(RayShape& ray, float t0, float t1) { ray.t0 = t0; ray.t1 = t1; }
static inline void SetDir(RayShape& ray, const Vec3f& dir) { ray.dir = dir; }
static inline int Cast(CQueryLine& query, RayHit& hit) { return hit.Fill(query.GetRay(), gCollision->Find(&query)); }

// Finds the ground near a point: casts a segment along dir (0.5 to 3.5 times its length), then one against it (-0.5 to 25).
// Only surfaces that face up count. If both hit, the nearer one is taken, or the second one with preferBelow.
// height is the distance of the point above the ground, less 0.075.
int AvatarBoardState__ProbeGround(AvatarBoardState* s, Vec3f* from, Vec3f* dir, RayHit* out, F32* height, int preferBelow)
{
    int hitAbove = 0, hitBelow = 0;
    Vec3f up;
    RayHit above, below;
    PORT_TEMP0(CQueryLine, query);
    gCollision->pool.Rewind();
    query.includeMask = kLayerC0000000;
    query.GetRay().SetMode(kRayNearest);
    up.Set(0.0f, 1.0f, 0.0f);
    query.GetRay().Set(*from, *dir);
    float heightAbove = kNoGround, heightBelow = kNoGround;
    float t0 = 0.5f, t1 = 3.5f;
    query.GetRay().SetRange(kRaySegment);
    SetLimits(query.GetRay(), t0, t1);
    hitAbove = Cast(query, above);
    if (hitAbove) {
        if (Dot(above.normal, up) < 0.0f) hitAbove = 0;
        else heightAbove = from->y - above.pos.y - 0.075f;
    }
    SetDir(query.GetRay(), -query.GetRay().Dir());
    float u0 = -0.5f, u1 = 25.0f;
    query.GetRay().SetRange(kRaySegment);
    SetLimits(query.GetRay(), u0, u1);
    hitBelow = Cast(query, below);
    if (hitBelow) {
        if (Dot(below.normal, up) < 0.0f) hitBelow = 0;
        else heightBelow = from->y - below.pos.y - 0.075f;
    }
    if (hitAbove && hitBelow) {
        if (Abs(heightBelow) < Abs(heightAbove) || preferBelow) {
            hitBelow = 1;
            hitAbove = 0;
        } else {
            hitAbove = 1;
            hitBelow = 0;
        }
    }
    if (hitAbove) {
        CopyHit(*out, above);
        *height = heightAbove;
        return 1;
    }
    if (hitBelow) {
        CopyHit(*out, below);
        *height = heightBelow;
        return 1;
    }
    CopyHit(*out, below);
    *height = heightBelow;
    return 0;
}

// Whether the ground is without static friction.
int AvatarBoardState__IsHitFrictionless(AvatarBoardState* s, RayHit* hit) { return AvatarBoardState__IsSurfaceFrictionless(s, FindSurface(s, hit->surface)); }

int AvatarBoardState__IsSurfaceFrictionless(AvatarBoardState* s, AvatarSurface* surface) { return surface->staticCOF == 0.0f; }

// Whether the board can ride on the ground.
int AvatarBoardState__IsHitRideable(AvatarBoardState* s, RayHit* hit) { return AvatarBoardState__IsSurfaceRideable(s, FindSurface(s, hit->surface)); }

int AvatarBoardState__IsSurfaceRideable(AvatarBoardState* s, AvatarSurface* surface) { return surface->maxSpeed != 0.0f; }

// Pulls the board to the rail during railTime, then starts the grind. The approach ends if the board is upside down or moves
// out of the end of the rail.
void AvatarBoardState__ApproachRail(AvatarBoardState* s, float dt)
{
    Path* rail = GetRail(s->tracker);
    Vec3f at, d, vel;
    float t = rail->GetNearestDistance(s->avatar->CActor::pos);
    at = Rail__EvaluateAtDistance(rail, t);
    d = at - s->avatar->CActor::pos;
    vel = AvatarBoardState__GetWorldVelocity(s, 0);
    Vec3f boardUp, tangent, up, side;
    Mtx44 m;
    AvatarBoardState__GetTrickMatrix(s, &m);
    boardUp = m.Up();
    tangent = Rail__GetTangentAtDistance(rail, t);
    up.Set(0.0f, 1.0f, 0.0f);
    side = Cross(tangent, up);
    up = Cross(side, tangent);
    if (Dot(boardUp, up) < cosf(Rad(90.0f))) {
        s->tracker.state = RAIL_NONE;
        SetRail(s->tracker, 0);
    }
    if (Rail__IsLeavingAtEnd(rail, t, &vel)) {
        s->tracker.state = RAIL_NONE;
        SetRail(s->tracker, 0);
        return;
    }
    Vec3f dir, top, pos;
    top.Set(0.0f, 1.0f, 0.0f);
    dir = Rail__GetTangentAtDistance(rail, t);
    pos = Rail__EvaluateAtDistance(rail, t);
    if (Rail__GetRideDirection(&vel, &dir, &pos) < 0.0f) dir = -dir;
    NormFast(dir);
    if (s->railTime < 0.0f || LenSq(d) < 0.05f * 0.05f) {
        Vec3f front, flat, go;
        go = AvatarBoardState__GetWorldVelocity(s, 0);
        Self(go).y = 0.0f;
        if (LenSq(go) == 0.0f) go = AvatarBoardState__GetWorldVelocity(s, 0);
        NormFast(go);
        s->tracker.state = RAIL_GRIND;
        SetRail(s->tracker, rail);
        if (!Sound__IsHandlePlaying(s->sounds[BOARD_SOUND_RAIL])) Sfx__Play3D("wood_grind", s->avatar, 1.0f, 0.0f, &s->sounds[BOARD_SOUND_RAIL]);
        s->railPosition = t;
        front = s->avatar->rot.Right();
        if (Dot(go, dir) < 0.0f) front = -front;
        Self(front).y = 0.0f;
        NormFast(front);
        flat = dir;
        Self(flat).y = 0.0f;
        NormFast(flat);
        float a = ACos(Dot(flat, front));
        a = Deg(WrapPiN(Rad(-(Deg(a) + s->tracker.angles.y))));
        int anim;
        float turn;
        if (a > -45.0f && a < 45.0f) {
            anim = BOARD_ANIM_GRIND_FORWARD;
            turn = 0.0f;
        } else if (a <= -45.0f && a > -135.0f) {
            anim = BOARD_ANIM_GRIND_SIDE_1;
            turn = 85.0f;
        } else if (a >= 45.0f && a < 135.0f) {
            anim = BOARD_ANIM_GRIND_SIDE_2;
            turn = -85.0f;
        } else {
            anim = BOARD_ANIM_GRIND_BACKWARD;
            turn = 180.0f;
        }
        AvatarBoardState__SetOrientation(s, dir, top);
        AvatarTrickTracker__TurnTo(&s->tracker, 0, 0.0f);
        AvatarTrickTracker__TurnTo(&s->tracker, 2, 0.0f);
        AvatarTrickTracker__TurnTo(&s->tracker, 1, turn);
        CAvatar__StartAnimation(s->avatar, anim, 0, 0, 0, 1);
    } else {
        if (dt > s->railTime) {
            s->avatar->CActor::pos += d;
        } else {
            d *= 1.0f / s->railTime;
            s->avatar->CActor::pos += d * dt;
        }
        s->avatar->CActor::pos += dir * vel.Length() * dt;
        s->railTime -= dt;
    }
}

// Moves the board through the air and looks for a rail within 2 units that is at most 0.5 above it. The approach starts
// unless the board is upside down or moves out of the end of the rail.
void AvatarBoardState__FindRail(AvatarBoardState* s, float dt)
{
    Vec3f at, d;
    Path* rail = FindNearestPath(GetPathManager(), s->avatar->CActor::pos, PathManager__GetGroupMask((char*)GetPathManager(), "rail"));
    if (rail) {
        float t = rail->GetNearestDistance(s->avatar->CActor::pos);
        at = Rail__EvaluateAtDistance(rail, t);
        d = at - s->avatar->CActor::pos;
        if (d.y < 0.5f && LenSq(d) < 4.0f) {
            Vec3f vel = AvatarBoardState__GetWorldVelocity(s, 0);
            if (Rail__IsLeavingAtEnd(rail, t, &vel) != 1) {
                Vec3f boardUp, tangent, up, side;
                Mtx44 m;
                AvatarBoardState__GetTrickMatrix(s, &m);
                boardUp = m.Up();
                tangent = Rail__GetTangentAtDistance(rail, t);
                up.Set(0.0f, 1.0f, 0.0f);
                side = Cross(tangent, up);
                up = Cross(side, tangent);
                if (Dot(boardUp, up) > cosf(Rad(90.0f))) {
                    s->tracker.state = RAIL_APPROACH;
                    s->railTime = 0.1f;
                    s->tracker.rail = rail;
                }
            }
        }
    }
    s->avatar->CActor::pos += s->avatar->vel * dt;
}

// Slides along the rail with a speed of at least 8, until its end or until the board loses the ground.
void AvatarBoardState__GrindRail(AvatarBoardState* s, float dt)
{
    int useSlope = 0;       // the original never sets these two
    int stop = 0;
    int offGround = 0;
    if (!s->grounded && s->wasGrounded) offGround = 1;
    Path* rail = GetRail(s->tracker);
    s->velocity.z = 0.0f;
    if (s->velocity.x >= 0.0f && s->velocity.x < 8.0f) s->velocity.x = 8.0f;
    else if (X(s->velocity) <= 0.0f && X(s->velocity) > -8.0f) s->velocity.x = -8.0f;
    Vec3f dir, vel, up, front, pos;
    front = s->avatar->rot.Right();
    vel = AvatarBoardState__GetWorldVelocity(s, 0);
    dir = Rail__GetTangentAtDistance(rail, s->railPosition);
    pos = Rail__EvaluateAtDistance(rail, s->railPosition);
    float sign = Rail__GetRideDirection(&vel, &dir, &pos);
    s->railPosition += Abs(s->velocity.x) * dt * sign;
    up.Set(0.0f, 1.0f, 0.0f);
    dir = Rail__GetTangentAtDistance(rail, s->railPosition);
    if (Dot(front, dir) < 0.0f) dir = -dir;
    NormFast(dir);
    AvatarBoardState__SetOrientation(s, dir, up);
    if (useSlope) {
        float a = s->gravity * Dot(dir, up);
        if (SameSign(a, s->velocity.x)) s->velocity.x += dt * a;
    }
    if (s->railPosition < 0.0f || s->railPosition > CPath__GetLength(rail) || offGround || stop) {
        s->avatar->CActor::pos += s->avatar->vel * dt;
        if (!offGround) {
            AvatarTrickTracker__TurnTo(&s->tracker, 0, 0.0f);
            AvatarTrickTracker__TurnTo(&s->tracker, 1, 0.0f);
            AvatarTrickTracker__TurnTo(&s->tracker, 2, 0.0f);
        }
        s->tracker.state = RAIL_LEFT;
        SetRail(s->tracker, 0);
        SfxLoop__Stop(&s->sounds[BOARD_SOUND_RAIL]);
        CAvatar__StartAnimation(s->avatar, BOARD_ANIM_LEAVE_RAIL, 0, 0, 0, 1);
    } else {
        s->avatar->CActor::pos = Rail__EvaluateAtDistance(rail, s->railPosition);
    }
}

// Turns the avatar so that the board points along dir.
void AvatarBoardState__SetOrientation(AvatarBoardState* s, Vec3f dir, Vec3f up)
{
    Vec3f flat, axis, side;
    NormFast(dir);
    NormFast(up);
    flat = dir;
    Self(flat).y = 0.0f;
    NormFast(flat);
    axis.Set(1.0f, 0.0f, 0.0f);
    s->avatar->yaw = ACos(Dot(flat, axis));
    if (Self(flat).z >= 0.0f) s->avatar->yaw = -s->avatar->yaw;
    s->avatar->rot.SetRow(0, dir);
    side = Unit(Cross(dir, up));
    s->avatar->rot.SetRow(1, Unit(Cross(side, dir)));
    s->avatar->rot.SetRow(2, side);
}

// Probes the ground at seven points under the board, 0.2 apart along the direction of travel. groundNormal becomes the mean
// of the probes from the middle on that hit.
void AvatarBoardState__ProbeGroundPoints(AvatarBoardState* s)
{
    int n = 0;
    Vec3f dir, pos, up, vel;
    PORT_TEMP0(RayHit, hit);
    float unused[6];                    // the original has room for it in the frame
    // A static local of the original.
    if (!normalSumIsSet) normalSumIsSet = 1;
    dir = s->avatar->rot.Right();
    up = s->avatar->rot.Up();
    pos = s->avatar->rot.Fwd();
    ZeroVec(normalSum);
    int inAir = !s->grounded;
    up = s->avatar->rot.Up();
    vel = AvatarBoardState__GetWorldVelocity(s, 0);
    dir = s->velocity;
    SetZ(dir, 0.0f);
    dir = dir * s->avatar->rot;
    if (inAir) SetY(dir, 0.0f);
    if (LenSq(dir) == 0.0f) dir = s->avatar->rot.Right();
    dir = -dir;
    NormFast(dir);
    s->direction = dir;
    s->up = up;
    s->crash = 0;
    dir = dir * 0.2f;
    pos = s->avatar->CActor::pos - dir * 3.0f;
    int i;
    for (i = 0; i < kGroundProbes; i++) {
        PORT_TEMP0(F32, height);
        int found;
        {
            PORT_TEMP(Vec3f, from)(pos);
            PORT_TEMP(Vec3f, probe)(up);
            found = AvatarBoardState__ProbeGround(s, &from, &probe, &hit, &height, 0);
        }
        if (found) {
            GROUND_NORMALS(s)[i] = hit.normal;
            s->groundDistances[i] = height;
            s->groundPoints[i] = hit.pos;
            const char* name = (const char*)AvatarSurfaceRecord__GetSurfaceName(lbl_8040513C, hit.surface);
            if (name && !strcasecmp(name, "crash")) s->crash = 1;
        } else {
            s->groundDistances[i] = kNoGround;
        }
        pos += dir;
    }
    ZeroVec(normalSum);
    n = 0;
    for (i = 0; i < kGroundProbes; i++) {
        if (i > 2 && s->groundDistances[i] < kNoGround) {
            n++;
            normalSum += GROUND_NORMALS(s)[i];
        }
        pos += dir;
    }
    if (n > 0) {
        s->groundNormal = normalSum;
        s->groundNormal *= 1.0f / (float)n;
        NormFast(s->groundNormal);
    }
}

// Moves the avatar for one step: on a rail, to a rail, or freely.
void AvatarBoardState__Move(AvatarBoardState* s, float dt)
{
    s->avatar->vel = AvatarBoardState__GetWorldVelocity(s, 0);
    AvatarTrickTracker* tracker = &s->tracker;
    if (s->tracker.state == RAIL_APPROACH) {
        if (tracker->rail != 0) AvatarBoardState__ApproachRail(s, dt);
        else AvatarBoardState__FindRail(s, dt);
    }
    if (s->tracker.state == RAIL_GRIND) {
        AvatarBoardState__GrindRail(s, dt);
    } else if (s->tracker.state == RAIL_NONE) {
        CAvatar* avatar = s->avatar;
        avatar->CActor::pos += avatar->vel * dt;
    }
    s->avatar->yaw += s->lean * dt;
}

// Decides whether the board leaves the ground or lands on it. On the ground it takes the friction and the top speed from the
// surface; more speed is given back by 5 per second only.
void AvatarBoardState__UpdateGrounded(AvatarBoardState* s, float dt)
{
    PORT_TEMP0(RayHit, hit);
    Vec3f up(0.0f, 1.0f, 0.0f);
    PORT_TEMP0(F32, height);
    int found;
    {
        PORT_TEMP(Vec3f, from)(s->avatar->CActor::pos);
        PORT_TEMP(Vec3f, probe)(up);
        found = AvatarBoardState__ProbeGround(s, &from, &probe, &hit, &height, 0);
    }
    if (found && AvatarBoardState__IsHitFrictionless(s, &hit) && !GetRail(s->tracker)) s->unk_964 = 1;
    else s->unk_964 = 0;
    if (s->crash) s->unk_964 = 1;
    if (s->grounded) {
        int leaves = 1;
        for (int i = 0; i < kMiddleProbe; i++)
            if (s->groundDistances[i] < kNoGround && s->groundDistances[i] < s->groundDistances[3]) leaves = 0;
        if ((s->groundDistances[2] - s->groundDistances[3]) * 0.5f + (s->groundDistances[1] - s->groundDistances[3]) * 0.35f
                + (s->groundDistances[0] - s->groundDistances[3]) * 0.15f < s->unk_9FC
            && s->groundDistances[3] < 0.5f && s->wasGrounded) leaves = 0;
        if (Abs(s->velocity.x) < 2.0f) leaves = 0;
        if (Abs(s->velocity.x) < 10.0f && s->crash) leaves = 0;
        if (height > 1.0f) leaves = 1;
        if (State(s->tracker) == RAIL_LEFT) leaves = 1;
        if (found && !AvatarBoardState__IsHitRideable(s, &hit) && !GetRail(s->tracker)) leaves = 1;
        if (leaves && !GetRail(s->tracker)) s->grounded = 0;
    } else if (State(s->tracker) != RAIL_APPROACH || !GetRail(s->tracker)) {
        if (found && height < 0.0f) {
            Vec3f vel = AvatarBoardState__GetWorldVelocity(s, 0);
            if (Dot(vel, hit.normal) <= 0.0f) {
                int rideable = 1;
                if (!AvatarBoardState__IsHitRideable(s, &hit)) rideable = 0;
                Vec3f y(0.0f, 1.0f, 0.0f);
                if (rideable && (!s->unk_964 || Dot(hit.normal, y) > cosf(lbl_80406F88 * 85.0f))) s->grounded = 1;
            }
        }
        if (State(s->tracker) == RAIL_GRIND) s->grounded = 1;
    }
    if (s->grounded && State(s->tracker) != RAIL_GRIND && found) {
        float oldSpeed = s->maxSpeed;
        AvatarSurface* surface = FindSurface(s, hit.surface);
        s->friction = surface->dynamicCOF;
        s->baseSpeed = surface->maxSpeed;
        // From the full speed at a friction of 0.25 down to a twentieth of it at 8.
        float k = s->baseSpeed * 0.05f - s->baseSpeed;
        float x = s->friction - 0.25f;
        k *= 1.0f / 7.75f;
        s->maxSpeed = x * k + s->baseSpeed;
        if (s->maxSpeed < 1.0f) s->maxSpeed = 1.0f;
        // Turning by more than 60 degrees costs speed, down to a sixth at 180.
        float turn = s->maxLean * s->turn;
        float limit = lbl_80406F88 * 60.0f;
        if (turn > limit)
            s->maxSpeed = (turn - limit) / (lbl_80406F88 * 180.0f - limit) * (s->maxSpeed * (1.0f / 6.0f) - s->maxSpeed) + s->maxSpeed;
        if (s->maxSpeed > oldSpeed) {
            float step = dt * 5.0f;
            if (s->maxSpeed - oldSpeed > step) s->maxSpeed = oldSpeed + step;
        }
    }
}

// Update in the air: tips the board to the slope of the ground below by at most 20 degrees per second, slows it down and lets it fall.
void AvatarBoardState__UpdateAir(AvatarBoardState* s, ts_Actor* ts, float dt)
{
    if (s->wasGrounded) {
        AvatarBoardState__LeaveGround(s);
        s->unk_9B4 = 0.0f;
    }
    PORT_TEMP0(Mtx44, m);
    Vec3f normal, up, front, boardUp, boardFront, v;
    PORT_TEMP0(RayHit, hit);
    PORT_TEMP0(F32, height);
    normal.Set(0.0f, 1.0f, 0.0f);
    CAvatar* avatar = s->avatar;
    up = avatar->rot.Up();
    front = avatar->rot.Right();
    {
        PORT_TEMP(Vec3f, from)(avatar->CActor::pos);
        PORT_TEMP(Vec3f, probe)(normal);
        if (AvatarBoardState__ProbeGround(s, &from, &probe, &hit, &height, 0)) normal = hit.normal;
    }
    AvatarBoardState__GetTrickMatrix(s, &m);
    float angle = 0.0f;
    boardUp = m.Up();
    boardFront = m.Right();
    if (Abs(normal.y) > 0.05f) {
        v = front;
        v.y = front.y - Dot(front, normal) / normal.y;
        NormFast(v);
        angle = -Deg(ACos(Dot(front, v))) - s->unk_9B4;
        if (Dot(front, normal) < 0.0f) angle = -angle;
        // The same for the turned board; the original does not use the result.
        v = boardFront;
        v.y = boardFront.y - Dot(boardFront, normal) / normal.y;
        NormFast(v);
        float boardAngle = -Deg(ACos(Dot(boardFront, v)));
        if (Dot(boardFront, normal) < 0.0f) boardAngle = -boardAngle;
    }
    float step = angle * dt;
    if (step > dt * 20.0f) step = dt * 20.0f;
    if (step < dt * -20.0f) step = dt * -20.0f;
    s->unk_9B4 += step;
    AvatarTrickTracker__Turn(&s->tracker, step, 2);
    // The forward speed keeps its sign.
    if (s->velocity.x > 0.0f) {
        s->velocity.x -= s->unk_9A8 * dt;
        if (s->velocity.x < 0.01f) s->velocity.x = 0.01f;
    } else if (s->velocity.x < 0.0f) {
        s->velocity.x += s->unk_9A8 * dt;
        if (s->velocity.x > -0.01f) s->velocity.x = -0.01f;
    }
    if (Z(s->velocity) > 0.0f) {
        SetZ(s->velocity, Z(s->velocity) - s->unk_9A8 * dt);
        if (Z(s->velocity) < 0.0f) SetZ(s->velocity, 0.0f);
    } else if (Z(s->velocity) < 0.0f) {
        SetZ(s->velocity, Z(s->velocity) + s->unk_9A8 * dt);
        if (Z(s->velocity) > 0.0f) SetZ(s->velocity, 0.0f);
    }
    float k = s->unk_9AC * s->gravity * dt * (1.0f / 150.0f);
    SetY(s->velocity, Y(s->velocity) + k * s->slope);
    ts->scriptFlags &= ~kBoardOnGround;
}

// Tilts the avatar to the ground. pitch is the slope across the board, roll the one along it. With smooth the pitch changes
// by at most 30 degrees per second. heading is not used.
void AvatarBoardState__TiltToGround(AvatarBoardState* s, Vec3f* normal, float heading, float dt, int smooth)
{
    Vec3f a;
    float pitch, roll;
    if (s->grounded) {
        PORT_TEMP0(Vec3f, zero);
        PORT_TEMP0(Vec3f, dir);
        ZeroVec(zero);
        float yaw = Deg(s->avatar->yaw);
        MathUtil__OffsetPointXZByAngle(yaw, 1.0f, &zero, &dir);
        SetY(dir, 0.0f);
        a.Set(dir.x, dir.y, dir.z);
        pitch = 90.0f - Deg(ACos(Dot(*normal, a)));
        MathUtil__OffsetPointXZByAngle(yaw + 90.0f, 1.0f, &zero, &dir);
        SetY(dir, 0.0f);
        a.Set(dir.x, dir.y, dir.z);
        roll = Deg(ACos(Dot(*normal, a))) - 90.0f;
    } else {
        pitch = s->pitch;
        roll = s->roll;
    }
    float diff = s->pitch - pitch;
    if (smooth && Abs(diff) > dt * 30.0f) {
        if (diff < 0.0f) pitch = dt * 30.0f;
        else pitch = dt * -30.0f;
        if (Abs(pitch) > Abs(diff)) pitch = diff;
        s->pitch += pitch;
    } else {
        s->pitch = pitch;
    }
    s->roll = roll;
    a.Set(Rad(s->pitch), s->avatar->yaw, Rad(s->roll));
    s->avatar->rot.SetEuler(a);
}

// Update on the ground: the sounds, the speed, the height of the avatar and the turbo. Input 16 starts the turbo: it takes half
// of the adrenaline and lasts 3 seconds.
void AvatarBoardState__UpdateGround(AvatarBoardState* s, ts_Actor* ts, float dt)
{
    s->unk_9B4 = 0.0f;
    if (!s->wasGrounded) AvatarBoardState__Land(s);
    if (Abs(s->velocity.x) > 2.0f) SetVolume(s->sounds[BOARD_SOUND_GLIDE], Abs(s->velocity.x) * 0.15f / s->maxSpeed + 0.1f);
    else SetVolume(s->sounds[BOARD_SOUND_GLIDE], 0.0f);
    if (Abs(s->velocity.x) > 2.0f && s->unk_964 && s->tracker.state != RAIL_GRIND)
        SetVolume(s->sounds[BOARD_SOUND_ROCK], Abs(s->velocity.x) * 0.25f / s->maxSpeed + 0.5f);
    else SetVolume(s->sounds[BOARD_SOUND_ROCK], 0.0f);
    if (Abs(s->turn) > 0.1f && Abs(s->velocity.x) > 4.0f) {
        float full = lbl_80406F88 * 180.0f;
        float volume = Abs(s->turn) * s->maxLean / full * 0.75f;
        if (volume > 0.4f) volume = 0.4f;
        SetVolume(s->sounds[BOARD_SOUND_CARVE], volume);
    } else SetVolume(s->sounds[BOARD_SOUND_CARVE], 0.0f);
    if (s->tracker.state != RAIL_GRIND) {
        AvatarBoardState__ComputeSlope(s, &s->groundNormal, s->avatar->yaw);
        AvatarBoardState__UpdateGroundSpeed(s, dt);
        PORT_TEMP0(RayHit, hit);
        Vec3f up(0.0f, 1.0f, 0.0f);
        PORT_TEMP(Vec3f, from)(s->avatar->CActor::pos);
        PORT_TEMP(Vec3f, probe)(up);
        PORT_TEMP0(F32, height);
        if (AvatarBoardState__ProbeGround(s, &from, &probe, &hit, &height, 0)) AddY(s->avatar->CActor::pos, -height);
    }
    if (AvatarInput__IsPressed((char*)s->avatar->input, 16) && s->adrenaline > 0.0f
        && (s->avatar->ts->threads[TS_THREAD_ANIM]->label & 0xFF) != 6 && s->adrenaline >= 0.5f) {
        s->adrenaline -= 0.5f;
        s->unk_A2C += 0.5f;
        s->boostTime = 3.0f;
    }
    if (s->boostTime > 0.0f && !s->unk_964) {
        float k = s->unk_A2C * 1.8f + 0.1f;
        if (k > 1.0f) k = 1.0f;
        s->velocity.x = s->baseSpeed * s->turboSpeedMultiplier * k + s->baseSpeed;
    } else {
        s->unk_A2C = 0.0f;
        s->boostTime = 0.0f;
    }
    ts->scriptFlags |= kBoardOnGround;
    s->velocity.y = 0.0f;
}

// Slope of the ground along the board (slopePitch) and across it (slopeRoll), in degrees. The board points to yaw + 90 degrees.
// slopeFlags gets a bit for each that is negative. The cosines are not used.
void AvatarBoardState__ComputeSlope(AvatarBoardState* s, Vec3f* normal, float yaw)
{
    Vec3f front, side;
    PORT_TEMP0(Vec3f, zero);
    PORT_TEMP0(Vec3f, dir);
    float degrees = Deg(yaw);
    ZeroVec(zero);
    MathUtil__OffsetPointXZByAngle(degrees + 90.0f, 1.0f, &zero, &dir);
    SetY(dir, 0.0f);
    front.Set(dir.x, dir.y, dir.z);
    NormFast(front);
    MathUtil__OffsetPointXZByAngle(degrees, 1.0f, &zero, &dir);
    SetY(dir, 0.0f);
    side.Set(dir.x, dir.y, dir.z);
    NormFast(side);
    float dotFront = Dot(front, *normal);
    float dotSide = Dot(side, *normal);
    float a = Deg(ACos(dotFront));
    if (a > 90.0f) a = 180.0f - a;
    a = 90.0f - a;
    float b = Deg(ACos(dotSide));
    if (b > 90.0f) b = 180.0f - b;
    b = 90.0f - b;
    if (dotFront < 0.0f) {
        a = -a;
        s->slopeFlags |= 1;
        cosf(Rad(a));
    } else {
        s->slopeFlags &= ~1;
        cosf(Rad(a));
    }
    if (dotSide < 0.0f) {
        b = -b;
        s->slopeFlags |= 2;
        cosf(Rad(b));
    } else {
        s->slopeFlags &= ~2;
        cosf(Rad(b));
    }
    s->slopePitch = a;
    s->slopeRoll = b;
}
}
