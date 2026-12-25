// BoardCamera, the chase camera of the board rides.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/camera.h"
#include "game/engine.h"
#include "game/query.h"

extern "C" {
extern S32 gBoardDebug;                    // debug switch of the board ride: the camera stands still
extern F32 gBoardCamTurnAcceleration;                    // 360: change of the turn speed in degrees per second squared
extern F32 gBoardCamMaxLift;                    // 2: highest lift
extern F32 gBoardCamLiftVelocity;                    // 15: change of the vertical velocity that gives the highest lift
extern F32 gBoardCamLiftFall;                    // 5: speed at which the lift ends
extern F32 gBoardCamBoxSize;                    // 0.2: size of the box around the eye that is kept out of walls
}

// Moves v towards the goal by at most rate * dt.
static inline void Approach(F32& v, float goal, float rate, float dt)
{
    float d = goal - v;
    if (d > rate * dt) v += rate * dt;
    else if (d < -rate * dt) v -= rate * dt;
    else v += d;
}

static inline float ClampUnit(float v)
{
    if (v > 1.0f) v = 1.0f;
    if (v < -1.0f) v = -1.0f;
    return v;
}

// The nesting has no effect, but the number of these calls decides the stack layout of ComputeMatrix.
static inline int Not(int v) { return v == 0; }
static inline int IsSet(int v) { return Not(Not(Not(Not(v)))); }

// Makes the box a cube around a point. Does not set the radius.
static inline void SetCube(ObbShape& box, const Vec3f& centre, float size)
{
    float half = size * 0.5f;
    box.box.lo = centre - half;
    box.box.hi = centre + half;
}
static inline OwnedObbShape& Box(CQueryObb& query) { return query.box; }
static inline Mtx33& Rot(CQueryObb& query) { return query.box.ownRot; }
static inline Vec3f& Pos(CQueryObb& query) { return query.box.ownPos; }
// The same for a query, in the frame with the axes rot and the origin pos.
static inline void SetCube(CQueryObb& query, const Mtx33& rot, const Vec3f& pos, const Vec3f& centre, float size)
{
    Rot(query).Assign(rot);
    Pos(query) = pos;
    SetCube(Box(query), centre, size);
}
__asm__(".set _vt.9CQueryObb,CQueryObb__vtable");

static inline int CastRay_BoardCamera(CQueryLine& query, RayHit& hit) { return hit.Fill(query.GetRay(), CastQuery(&query)); }

BoardCamera::BoardCamera()
{
    target = 0;
    BoardCamera__Reset(this);
}

extern "C" void BoardCamera__Reset(BoardCamera* self)
{
    self->unk_014.Set(0.0f, 90.0f, 0.0f);
    self->unk_020.Set(0.0f, 0.0f, 0.0f);
    self->eye.Set(0.0f, 0.0f, 0.0f);
    self->heading = 0.0f;
    self->unk_03C = 0.0f;
    self->unk_040 = 1.5f;
    self->unk_044 = 0.0f;
    self->unk_048 = 3.0f;
    self->state = kBoardCamSnap;
    self->unk_04C = 0.0f;
    self->unk_050 = 2.0f;
    self->turnSpeed = 0.0f;
    self->rising = 0;
    self->lift = 0.0f;
    self->startVelY = 0.0f;
}

// Turns after the target and stands three metres behind it, or in front of it when it goes backwards at more than 10 metres
// per second, 1.5 above the look point. The eye goes up during a jump. Two rays, from the look point and from the centre of
// the target, and a small box keep it out of walls.
void BoardCamera::ComputeMatrix(Mtx44* out)
{
    if (!target) return;
    if (IsSet(gBoardDebug)) return;
    Vec3f look, from, eye, vel, up;
    Mtx33 unusedRot;                        // never used, only takes room on the stack
    Vec3f dir, zero;
    up.Set(0.0f, 1.0f, 0.0f);
    look = target->pos;
    AddY(look, 1.5f);
    zero.Set(0.0f, 0.0f, 0.0f);
    dir.Set(0.0f, 0.0f, 0.0f);
    float dt = gTime.dt;
    float yaw = target->yaw;
    float turn = WrapPi(yaw - heading);
    if (state != kBoardCamSnap) {
        float rate = gBoardCamTurnAcceleration * kDegToRad;
        float time = 0.75f;
        if (IsSet(airborne)) {
            time *= 2.0f;
            rate *= 0.5f;
        }
        Approach(turnSpeed, turn / time, rate, dt);
        yaw = turnSpeed * dt + heading;
    }
    MathUtil__OffsetPointXZByAngle(yaw * kRadToDeg + 90.0f, 1.0f, &zero, &dir);
    if (state == kBoardCamSnap) state = kBoardCamFollow;
    vel = target->vel;
    SetY(vel, 0.0f);
    if (Dot(vel, dir) < -10.0f) dir = -dir;
    eye = look - dir * 3.0f;
    eye.y += 1.5f;

    // The look point moves sideways into the turn.
    Vec3f side, axis, view;
    view = look - eye;
    NormFast(view);
    axis.Set(0.0f, 1.0f, 0.0f);
    side = Cross(axis, view);
    float share = ClampUnit(Abs(turnSpeed * kRadToDeg * 0.01f));
    look += side * (WrapPi(target->yaw - yaw) * kRadToDeg * (1.0f / 90.0f)) * (share * 2.0f);

    if (IsSet(rising)) {
        lift = gBoardCamMaxLift * (Abs(target->vel.y - startVelY) / gBoardCamLiftVelocity);
        if (lift > gBoardCamMaxLift) lift = gBoardCamMaxLift;
    } else if (lift > 0.0f) {
        lift -= gBoardCamLiftFall * dt;
        if (lift < 0.0f) lift = 0.0f;
    }
    eye.y += lift;

    CQueryLine ray;
    ray.includeMask = kLayerWorld;
    ray.GetRay().SetSegment(look, eye);
    ray.GetRay().SetSides(kRayHitFront);
    ray.GetRay().SetMode(kRayNearest);
    RayHit hit;
    if (IsSet(CastRay_BoardCamera(ray, hit))) {
        eye = hit.pos;
        eye += hit.normal * 0.2f;
    }
    Vec3f centre = *target->box.pos;
    ray.includeMask = kLayerWorld;
    ray.GetRay().SetSegment(centre, eye);
    ray.GetRay().SetSides(kRayHitFront);
    ray.GetRay().SetMode(kRayNearest);
    if (IsSet(CastRay_BoardCamera(ray, hit))) {
        eye = hit.pos;
        eye += hit.normal * 0.2f;
    }

    Mat33 identity;
    identity.SetIdentity();
    Vec3f unusedVec;                        // the same
    CQueryObb query;
    Vec3f origin;
    ZeroVec(origin);
    SetCube(query, identity, eye, origin, gBoardCamBoxSize);
    Box(query).radius = Box(query).box.hi.Length();
    query.includeMask = kLayerWorld;
    PooledListChunk* contacts = CastQuery(&query);
    if (contacts) {
        for (Contact* contact = Contact::First(contacts); contact; contact = contact->next) {
            Vec3f point, normal;
            if (IsSet(Contact__GetPlane(contact, &point, &normal))) {
                Vec3f d = eye - point;
                float dist = d.Length();
                if (dist < gBoardCamBoxSize) eye += normal * (gBoardCamBoxSize - dist);
            }
        }
    }
    from = eye;
    Mtx44__LookAt(&from, &look, &up, out);
    this->eye = from;
    heading = yaw;
}

extern "C" {

// The target jumps: from now on the eye is lifted by the change of its vertical velocity.
void BoardCamera__StartRise(BoardCamera* self)
{
    CAvatar* target = self->target;
    self->rising = 1;
    float lift = 0.0f;
    float velY = target->vel.y;
    self->lift = lift;
    self->startVelY = velY;
}

// The target landed: the eye comes down again.
void BoardCamera__EndRise(BoardCamera* self) { self->rising = 0; }
}
