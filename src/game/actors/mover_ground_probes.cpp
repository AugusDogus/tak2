// Movement of a CMover along its heading, its height and pitch on the ground, and the rays that look for pits and obstacles.
#define OWNS_801E8AE8
#include "game/functions.h"
#include "game/actor_mgr.h"
#include "game/floater.h"
#include "game/offset.h"
#include "game/query.h"
#include "game/water.h"
#include "math/geom.h"

// Where a segment meets a water surface or a water pool.
struct WaterHit {
    Vec3f pos;
    Vec3f normal;
    GP(WaterMesh) mesh;
    F32 t;
};
SIZE_CHECK(WaterHit, 0x20);

// Corner of a box: which of the six floats of the Aabb are its x, y and z.
struct BoxCorner {
    S32 x, y, z;
};

// Corners of a box, joined by an edge.
struct BoxEdge {
    S32 a, b;
};

extern "C" {
extern BoxCorner boxCorners[8] asm("lbl_803A80A4");
extern BoxEdge boxEdges[12] asm("lbl_803A8104");
}

// The edge of boxEdges at the bottom of the front side, from +x to -x.
enum { kLowerFrontEdge = 2 };

static inline F32* Floats(Vec3f& v) { return (F32*)&v; }
static inline void SetFloats(Vec3f& v, float x, float y, float z)
{
    Floats(v)[0] = x;
    Floats(v)[1] = y;
    Floats(v)[2] = z;
}
static inline Vec3f Corner(const Aabb& box, int i)
{
    const F32* f = (const F32*)&box;
    Vec3f r;
    SetFloats(r, f[boxCorners[i].x], f[boxCorners[i].y], f[boxCorners[i].z]);
    return r;
}
static inline void SetXZ(Vec3f& v, float x, float z) { v.x = x; v.z = z; }
static inline void SetSegment(RayShape& ray, const Segment& s) { ray.Start() = s.a; ray.Dir() = s.b - s.a; }
static inline ObbShape* BodyBox(CMover* self)
{
    ActorInterface& body = *self;
    return (ObbShape*)body.ActorInterface_v14();
}

// CCollisionMgr::Find for the actors of a list instead of all.
static inline PooledListChunk* FindInList(CCollisionMgr* mgr, CStageEntity* query, ActorList* list)
{
    MarkPool* p = &mgr->pool;
    PooledListChunk* n = CCollisionMgr::NewResult(p);
    if (!n) return 0;
    CCollisionMgr__CastList(mgr, n, p, query, list, list->head);
    if (!n->items) {
        PoolDelete(n);
        n = 0;
    }
    return n;
}

extern "C" {
// Sets the speed along the heading. On the ground the velocity follows the slope the mover stands on, unless it is moving up;
// otherwise only x and z change.
void CMover__MoveForward(CMover* self, float speed)
{
    if (self->onGround && !(self->vel.Ref().y > 0.0f)) {
        Vec3f v(0.0f, 0.0f, speed);
        v = v * self->rot;
        self->vel = v;
    } else {
        Vec3f& angles = self->angles;
        Vec3f& vel = self->vel;
        vel.x = sinf(angles.y) * speed;
        vel.z = cosf(angles.y) * speed;
    }
    self->moveSpeed = speed;
}

// Mover__MoveBackward: sets x and z of the velocity against the heading.
void CMover__MoveBackward(CMover* self, float speed)
{
    Vec3f& angles = self->angles;
    Vec3f& vel = self->vel;
    vel.x = -sinf(angles.y) * speed;
    vel.z = -cosf(angles.y) * speed;
}

// Mover__PlaceOnGround: puts the actor `offset` above the ground, which is looked for from one unit above it downwards.
void CActor__PlaceOnGround(CActor* self, float offset)
{
    gCollision->pool.Rewind();
    CQueryXZ query;
    query.Ignore(self);
    query.excludeMask = kLayer02000000;
    query.Above(self->pos, 1.0f);
    if (gCollision->Find(&query)) Self(self->pos).y = query.end.y + offset;
}

// Angle from b to a.
static inline float AngleDiff(float a, float b) { return WrapPi(a - b); }

// Mover__AlignWithGround: turns the pitch by a fifth of the way to the slope between two points of the ground, `front` and `back`
// along the forward axis. Nothing happens if there is no ground or the new pitch is above 20 degrees.
void CSimple__AlignWithGround(CSimple* self, float front, float back)
{
    gCollision->pool.Rewind();
    CQueryXZ query;
    query.Ignore(self);
    query.excludeMask = kLayer02000000;
    Vec3f forward; forward = self->rot.Row(2);
    Vec3f at = self->pos + forward * front;
    query.Above(at, 1.0f);
    if (!gCollision->Find(&query)) return;
    float frontY = Self(query.end).y;
    at = self->pos + forward * back;
    query.Above(at, 1.0f);
    if (!gCollision->Find(&query)) return;
    float backY = Self(query.end).y;
    float slope = Atan2(backY - frontY, Abs(front) + Abs(back));
    float old = self->angles.x;
    float pitch = WrapPi(slope - old) * 0.2f + old;
    if (Abs(AngleDiff(0.0f, pitch)) > Rad(20.0f)) return;
    // Both branches are the same in the original.
    if (Abs(AngleDiff(0.0f, pitch)) < Rad(5.0f))
        CSimple__SetAngleX(self, pitch);
    else
        CSimple__SetAngleX(self, pitch);
}

// One direction of CMover__AvoidPit: a ray of length `radius` along the forward axis of `dir`, and if that is free, one from its end down
// by `drop`. The bit is set for an obstacle, for a missing floor, for a floor under water and for one with a surface that the
// mover avoids. The last two clear the bits of the directions before. SET is = for the first direction and |= for the others.
#define PROBE_DIRECTION(bit, SET) \
    end = dir.Fwd(); \
    end = start + end * radius; \
    seg.a = start; \
    seg.b = end; \
    SetSegment(query.GetRay(), seg); \
    query.excludeMask = *ignoredLayers; \
    found = hit.Fill(query.GetRay(), FindInList(gCollision, &query, &nearActors)); \
    if (!found) { \
        seg.a = end; \
        end.y -= drop; \
        seg.b = end; \
        SetSegment(query.GetRay(), seg); \
        query.excludeMask = kLayerNone; \
        found = hit.Fill(query.GetRay(), FindInList(gCollision, &query, &nearActors)); \
        if (!found) { \
            blocked SET bit; \
        } else { \
            WaterHit water; \
            if (Water__CastSegment(gWater, &seg, &water, 0) || Water__CastSegmentPools(gSplashes, &seg, &water, 0) != -1) { \
                if (!(hit.pos.y >= water.pos.y)) blocked = bit; \
            } else { \
                for (int i = 0; i < ((const Array<S32>&)self->unk_5A4).Count(); i++) \
                    if (hit.surface == ((const Array<S32>&)self->unk_5A4)[i]) { blocked = bit; break; } \
            } \
        } \
    } else { \
        blocked SET bit; \
    }

// Mover__AvoidPit: looks for obstacles and pits around the front of the mover. Bits 0 to 4 are the directions from -60 to 60 degrees
// in steps of 30 (positive to +x), bits 5 and 6 say that there is no ground within `drop` under the lower front corners of the
// box at +x and -x. The rays forward do not see the layers in ignoredLayers.
int CMover__AvoidPit(CMover* self, const Flags* ignoredLayers, float radius, float drop)
{
    Mat33 dir, turn;
    Vec3f start, left, right, end;
    Segment seg;
    ObbShape* box;
    int blocked = 0;
    int found;
    gCollision->pool.Rewind();
    RayHit hit;
    CQueryLine query;
    query.ray.SetMode(kRayNearest);
    query.Ignore(self);
    box = BodyBox(self);
    SetY(start, 0.0f);
    SetXZ(start, X(self->obbCenterLocal), Z(self->obbCenterLocal) + Z(box->box.hi));
    start = start * self->rot + self->CActor::pos;
    start.y = Self(self->obbCenterLocal).y - box->Half().y * 0.5f + Self(self->CActor::pos).y;

    // Only the actors near enough are tested by the rays.
    ActorList nearActors(gActorMgr);
    CQueryAabb around;
    Vec3f above(radius, radius, radius);
    Vec3f below(radius, radius + drop, radius);
    around.box.Set(start - below, start + above);
    around.includeMask = kLayer10000000;
    PooledListChunk* list = gCollision->Find(&around);
    if (list)
        for (Contact* c = Contact::First(list); c; c = c->next) ActorList__Add(&nearActors, c->b);
    gCollision->pool.Rewind();

    turn.SetIdentity();
    turn.SetRotY(Rad(-60.0f));
    dir = self->rot * turn;
    PROBE_DIRECTION(1, =)
    turn.SetRotY(Rad(30.0f));
    dir = dir * turn;
    PROBE_DIRECTION(2, |=)
    dir = dir * turn;
    PROBE_DIRECTION(4, |=)
    dir = dir * turn;
    PROBE_DIRECTION(8, |=)
    dir = dir * turn;
    PROBE_DIRECTION(0x10, |=)

    int a = boxEdges[kLowerFrontEdge].a, b = boxEdges[kLowerFrontEdge].b;
    right = Corner(box->box, a);
    left = Corner(box->box, b);
    right = right * self->rot + self->CActor::pos;
    left = left * self->rot + self->CActor::pos;
    left.y = right.y = Self(self->obbCenterLocal).y - box->Half().y + Self(self->CActor::pos).y;
    seg.a = right;
    right.y -= drop;
    seg.b = right;
    SetSegment(query.GetRay(), seg);
    query.excludeMask = kLayerNone;
    found = hit.Fill(query.GetRay(), FindInList(gCollision, &query, &nearActors));
    if (!found) blocked |= 0x20;
    seg.a = left;
    left.y -= drop;
    seg.b = left;
    SetSegment(query.GetRay(), seg);
    found = hit.Fill(query.GetRay(), FindInList(gCollision, &query, &nearActors));
    if (!found) blocked |= 0x40;
    return blocked;
}

static inline int Cast(CQueryLine& query, RayHit& hit) { return hit.Fill(query.GetRay(), gCollision->Find(&query)); }

// Mover__AvoidObstacle: looks for the static world around the front of the mover, `height` above the bottom of its box. Bits 16
// to 20 are the directions from -60 to 60 degrees in steps of 30 (positive to +x) in which something is nearer than `length`.
int CMover__AvoidObstacle(CMover* self, float length, float height)
{
    int blocked = 0;
    Mat33 dir;
    Mat33 turn;
    Vec3f start;
    Vec3f forward;
    CQueryLine query;
    query.GetRay().SetMode(kRayNearest);
    query.includeMask = kLayerC0000000;
    RayHit hit;
    gCollision->pool.Rewind();
    ObbShape* box = BodyBox(self);
    SetY(start, 0.0f);
    SetXZ(start, X(self->obbCenterLocal), Z(self->obbCenterLocal) + Z(box->Half()));
    start = start * self->rot + self->CActor::pos;
    start.y = Y(self->obbCenterLocal) - Y(box->Half()) + Y(self->CActor::pos) + height;
    turn.SetIdentity();
    turn.SetRotY(Rad(-60.0f));
    dir = self->rot * turn;
    forward = dir.Fwd();
    query.GetRay().Set(start, forward * length);
    if (Cast(query, hit)) blocked = 0x10000;
    turn.SetRotY(Rad(30.0f));
    dir = dir * turn;
    forward = dir.Fwd();
    query.GetRay().Dir() = forward * length;
    if (Cast(query, hit)) blocked |= 0x20000;
    dir = dir * turn;
    forward = dir.Fwd();
    query.GetRay().Dir() = forward * length;
    if (Cast(query, hit)) blocked |= 0x40000;
    dir = dir * turn;
    forward = dir.Fwd();
    query.GetRay().Dir() = forward * length;
    if (Cast(query, hit)) blocked |= 0x80000;
    dir = dir * turn;
    forward = dir.Fwd();
    query.GetRay().Dir() = forward * length;
    if (Cast(query, hit)) blocked |= 0x100000;
    return blocked;
}
}
