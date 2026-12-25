// Collision of the follow camera: contacts of the sphere around the camera and the vector that pushes it out of them.
#define OWNS_800F905C
#include "game/functions.h"
#include "game/actor.h"
#include "game/avatar.h"
#include "game/camera.h"
#include "game/collision.h"
#include "game/query.h"
#include "game/script.h"
#include "game/water.h"

// Bit of FollowCamera::flags: something is between the camera and the target. Simple actors do not push the camera then.
enum { kFollowViewBlocked = 0x40000 };

// Argument `pass` of the functions that collect contacts.
enum ContactPass {
    kPassNearest = 0,   // the contact point nearest to the camera
    kPassSecond = 1     // one on the other side of the camera
};

// Point of a water surface that a segment meets.
struct WaterHit {
    Vec3f pos;
    Vec3f normal;       // 0x0C
    GP(WaterMesh) mesh; // 0x18
    F32 t;              // 0x1C
};
SIZE_CHECK(WaterHit, 0x20);

extern "C" {
void FollowCamera__AddTerrainContact(FollowCamera* self, Contact* contact, int pass);
void FollowCamera__AddStaticContact(FollowCamera* self, Contact* contact, int pass);
void FollowCamera__AddActorContact(FollowCamera* self, Contact* contact, int pass);
int FollowCamera__ClosestPointOnEdge(FollowCamera* self, const Vec3f* normal, const Vec3f* a, const Vec3f* b, Vec3f* out);
void FollowCamera__AddContactPoint(FollowCamera* self, const Vec3f* point, int pass);
int FollowCamera__IgnoresContact(FollowCamera* self, CStageEntity* entity, int unused);
}

static inline int IsHidden(CStageEntity* entity) { return ((CActor*)entity)->ts->flags & 1; }
static inline bool Equal(const Vec3f& a, const Vec3f& b) { return a.x == b.x && a.y == b.y && a.z == b.z; }

// Tests a sphere of radius r around p. Returns 1 if the camera has to move, with the way out of the obstacles in `out`; when it only
// touches water, that is the way up to the surface. The fourth argument is not used.
extern "C" int FollowCamera__FindPushOut(FollowCamera* self, const Vec3f* p, float r, float, Vec3f* out)
{
    CQuerySphere q;
    SphereShape& s = q.sphere;
    s.Set(*p, r);
    q.Ignore(self->target);
    q.excludeMask = kLayer00000020.Plus(kLayer00000080);
    gCollision->pool.Rewind();
    PooledListChunk* result = gCollision->Find(&q);
    int inWater = 0;
    if (self->contactState) self->contactState--;
    float rise;
    Vec3f top;
    WaterHit hit;
    Vec3f low = *p;
    top = low;
    low.y -= r;
    top.y += r * 0.5f;
    Segment probe(top, low);
    {
        Segment seg;
        seg.Set(probe.a, probe.b);
        if (self->target->mode == AVATAR_MODE_SWIM) {
            seg.a.y += 0.75f;
            seg.b.y -= 0.75f;
        }
        if (Water__CastSegment(gWater, &seg, &hit, 0) || Water__CastSegmentPools(gSplashes, &seg, &hit, 0) != -1) {
            inWater = 1;
            rise = r - (p->y - hit.pos.y);
            if (rise < 0.0f) rise = 0.0f;
        }
    }
    if (result) {
        Contact* c;
        self->queryPos = *p;
        float rr = r * r;
        self->nearestDist = 3.39e38f;
        for (c = Contact::First(result); c; c = c->next) {
            CStageEntity* e = c->b;
            if (IsType(e, kClass_Simple) && FollowCamera__IgnoresContact(self, e, 0)) continue;
            if (IsType(e, kClass_Terrain)) {
                FollowCamera__AddTerrainContact(self, c, kPassNearest);
            } else if (IsType(e, kClass_40000000)) {
                FollowCamera__AddStaticContact(self, c, kPassNearest);
            } else {
                if (IsHidden(e)) continue;
                if (IsType(e, kClass_Simple) && (self->flags & kFollowViewBlocked)) continue;
                FollowCamera__AddActorContact(self, c, kPassNearest);
            }
        }
        self->secondDist = 3.39e38f;
        for (c = Contact::First(result); c; c = c->next) {
            CStageEntity* e = c->b;
            if (IsType(e, kClass_Simple) && FollowCamera__IgnoresContact(self, e, 0)) continue;
            if (IsType(e, kClass_Terrain)) {
                FollowCamera__AddTerrainContact(self, c, kPassSecond);
            } else if (IsType(e, kClass_40000000)) {
                FollowCamera__AddStaticContact(self, c, kPassSecond);
            } else {
                if (IsHidden(e)) continue;
                if (IsType(e, kClass_Simple) && (self->flags & kFollowViewBlocked)) continue;
                FollowCamera__AddActorContact(self, c, kPassSecond);
            }
        }
        if (self->nearestDist < rr) {
            float len = sqrtf(self->nearestDist);
            if (!IsZero(len, r)) {
                *out = self->queryDelta * (r / len - 1.0f);
                if (self->contactState) {
                    // Between two obstacles: no movement towards the second one.
                    Vec3f along, dir;
                    dir = self->queryPos - self->nearest;
                    float k = Dot(*out, self->second) / self->second.Length();
                    along = self->second * k;
                    *out = *out - along;
                }
                if (inWater && out->y < rise) out->y = rise;
                return 1;
            }
        }
    }
    if (inWater) {
        out->Set(0.0f, rise, 0.0f);
        return 1;
    }
    return 0;
}

// Contact with the terrain: the point nearest to the camera of every triangle that faces it. Triangles with the surface
// "CamNoCollide" do not count.
extern "C" void FollowCamera__AddTerrainContact(FollowCamera* self, Contact* contact, int pass)
{
    for (Touch* touch = contact->touches; touch; touch = touch->next) {
        MeshFaces* touching = &((SphereMeshPair*)(CollisionPair*)touch->pair)->touching;
        int n = touching->Count();
        for (int i = 0; i < n; i++) {
            TerrainTriangle* t = (*touching->faces)[i].triangle;
            if (t->surface == self->noCollide) continue;
            Vec3f normal = t->Normal();
            Vec3f& a = t->P0();
            Vec3f& b = t->P1();
            Vec3f& c = t->P2();
            Vec3f p = self->queryPos - a;
            float dist = Dot(normal, p);
            if (dist <= 0.0f) continue;
            if (!FollowCamera__ClosestPointOnEdge(self, &normal, &a, &b, &p) && !FollowCamera__ClosestPointOnEdge(self, &normal, &b, &c, &p) &&
                !FollowCamera__ClosestPointOnEdge(self, &normal, &c, &a, &p))
                p = self->queryPos - normal * dist;
            FollowCamera__AddContactPoint(self, &p, pass);
        }
    }
}

// Contact with the static boxes of the level.
extern "C" void FollowCamera__AddStaticContact(FollowCamera* self, Contact* contact, int pass)
{
    for (Touch* touch = contact->touches; touch; touch = touch->next) {
        SphereObbPair* pair = (SphereObbPair*)(CollisionPair*)touch->pair;
        if (pair->kind == kPairSphereObb && ((StaticBox*)(ObbShape*)pair->box)->surface != self->noCollide)
            FollowCamera__AddContactPoint(self, &pair->point, pass);
    }
}

// Contact with an actor.
extern "C" void FollowCamera__AddActorContact(FollowCamera* self, Contact* contact, int pass)
{
    for (Touch* touch = contact->touches; touch; touch = touch->next) {
        SphereObbPair* pair = (SphereObbPair*)(CollisionPair*)touch->pair;
        if (pair->kind == kPairSphereObb) FollowCamera__AddContactPoint(self, &pair->point, pass);
    }
}

// If the camera is outside the edge from a to b of a triangle, writes the point of the edge nearest to it and returns 1.
extern "C" int FollowCamera__ClosestPointOnEdge(FollowCamera* self, const Vec3f* normal, const Vec3f* a, const Vec3f* b, Vec3f* out)
{
    Vec3f edge = *b - *a;
    Vec3f outward = Cross(edge, *normal);
    Vec3f d = self->queryPos - *a;
    if (Dot(d, outward) < 0.0f) return 0;
    float fromA = Dot(d, edge);
    if (fromA <= 0.0f) {
        *out = *a;
    } else {
        d = *b - self->queryPos;
        float toB = Dot(d, edge);
        if (toB <= 0.0f) {
            *out = *b;
        } else {
            *out = *a + edge * (fromA / (fromA + toB));
        }
    }
    return 1;
}

// Takes a contact point. The first pass keeps the nearest one. The second pass looks for a point on the other side of the camera; if there is
// one, contactState is set for the next 9 tests.
extern "C" void FollowCamera__AddContactPoint(FollowCamera* self, const Vec3f* point, int pass)
{
    if (pass != kPassNearest) {
        if (Equal(*point, self->nearest)) return;
        Vec3f toNearest, toPoint;
        toNearest = self->nearest - self->queryPos;
        toPoint = *point - self->queryPos;
        if (Dot(toNearest, toPoint) > 0.0f) return;
        float dist = LenSq(toNearest - toPoint);
        self->contactState = 9;
        if (dist < self->secondDist) {
            self->secondDist = dist;
            self->second = *point - self->nearest;
        }
    } else {
        Vec3f d = self->queryPos - *point;
        float dist = LenSq(d);
        if (dist < self->nearestDist) {
            self->queryDelta = d;
            self->nearestDist = dist;
            self->nearest = *point;
        }
    }
}
