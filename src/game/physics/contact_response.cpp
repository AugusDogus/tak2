// RigidBodyInterface: how contacts change the velocities of rigid bodies, and the volumes of a body.
#include "game/functions.h"
#include "game/impact.h"
#include "game/offset.h"
#include "game/rigid_body.h"
#include "game/surface_pairs.h"

extern "C" {
extern char RigidBodyInterface__vtable[];         // vtable of RigidBodyInterface
extern char ActorInterface__vtable[];         // vtable of ActorInterface
}

static inline Vec3f DivideBy(Vec3f& v, float s) { v = v / s; return v; }
static inline bool Separating(float speed) { return speed >= 0.0f; }
static inline void Impact(float speed, const Vec3f& slide, const Vec3f* p, const Vec3f* n, CActor* a, CActor* b,
    U8 surfaceA, U8 surfaceB)
{
    gImpactListeners.OnImpact(p, n, a, b, surfaceA, surfaceB, speed, slide.Length());
}

// Destructor of RigidBodyInterface.
extern "C" void RigidBodyInterface__dtor(RigidBodyInterface* self, int flags)
{
    OFF(char*, self, 0) = RigidBodyInterface__vtable;
    if (self->volumes) CollisionVolumeSet__Destroy(self->volumes, 3);
    OFF(char*, self, 0) = ActorInterface__vtable;
    if (flags & 1) Heap_Delete(self);
}

// The velocity of the point after the contact follows from the pair of surfaces. The angular velocity is then the solution
// of (inertia + inertia of the mass at the point) * w = angular momentum about the point.
void RigidBodyInterface::ResolveContact(const Vec3f& p, const Vec3f& vel, const Vec3f& n, int surface)
{
    Vec3f center;
    Vec3f bodyVel;
    Vec3f angVel;
    Vec3f rel;
    Vec3f pointVel;
    Vec3f arm;          // from p to the centre, body space
    Mat33 orient;
    Mat33 inertia;
    SymMat33 s;
    float mass;
    GetState(&mass, &inertia, &center, &orient, &bodyVel, &angVel);
    pointVel = GetPointVelocity(p);
    arm = orient * (center - p);
    rel = pointVel - vel;
    float speed = Dot(n, rel);
    if (!Separating(speed)) {
        int mine = GetSurfaceType(p, n, -1);
        Vec3f slide = rel - n * speed;
        Impact(-speed, slide, &p, &n, GetActor(), 0, mine, surface);
        SurfacePair* pair = SurfSurf__GetPairCell(&gSurfSurfRecord, mine, surface);
        pointVel = rel * pair->cog + n * ((pair->cor - pair->cog) * speed) + vel;
        angVel = angVel * inertia + mass * Cross(arm, orient * (bodyVel - pointVel));
        s.m[0] = inertia.m[0] + mass * (arm.y * arm.y + arm.z * arm.z);
        s.m[1] = inertia.m[1] - mass * arm.x * arm.y;
        s.m[2] = inertia.m[2] - mass * arm.x * arm.z;
        s.m[3] = inertia.m[4] + mass * (arm.x * arm.x + arm.z * arm.z);
        s.m[4] = inertia.m[5] - mass * arm.y * arm.z;
        s.m[5] = inertia.m[8] + mass * (arm.x * arm.x + arm.y * arm.y);
        F32 x[3];
        x[0] = angVel.x;
        x[1] = angVel.y;
        x[2] = angVel.z;
        MathUtil__SolveSymmetricSystem(s.m, x, 3, 0.0001f);
        angVel.x = x[0];
        angVel.y = x[1];
        angVel.z = x[2];
        SetVelocity(pointVel - Cross(arm, angVel) * orient, angVel);
    }
}

extern "C" {
// Contact of a body with something that the contact does not move.
void RigidBodyInterface__CollideWithFixed(RigidBodyInterface* self, ActorInterface* other, const Vec3f& p, const Vec3f& n)
{
    Vec3f vel = other->GetPointVelocity(p);
    int surface = other->GetSurfaceType(p, -n, -1);
    self->ResolveContact(p, vel, n, surface);
}

// Contact of two bodies at the point p, n points to a. Solves for the angular momenta of both, then for their common impulse.
void RigidBodyInterface__CollideBodies(RigidBodyInterface* a, RigidBodyInterface* b, const Vec3f& p, const Vec3f& n)
{
    Vec3f pointVelA = a->GetPointVelocity(p);
    Vec3f pointVelB = b->GetPointVelocity(p);
    Vec3f rel = pointVelA - pointVelB;
    float speed = Dot(n, rel);
    if (!Separating(speed)) {
        int surfaceA = a->GetSurfaceType(p, n, -1);
        int surfaceB = b->GetSurfaceType(p, -n, -1);
        Vec3f slide = rel - n * speed;
        Impact(-speed, slide, &p, &n, a->GetActor(), b->GetActor(), surfaceA, surfaceB);
        SurfacePair* pair = SurfSurf__GetPairCell(&gSurfSurfRecord, surfaceA, surfaceB);
        rel = rel * pair->cog + n * ((pair->cor - pair->cog) * speed);
        Vec3f centerA, velA, angVelA, spinA;
        Vec3f centerB, velB, angVelB, spinB;
        Mat33 orientA, orientB, inverse;
        Mat33 inertia, inertiaA, inertiaB;      // in body space, the others in world space
        float massA, massB;
        a->GetState(&massA, &inertia, &centerA, &orientA, &velA, &angVelA);
        Matrix3__Transpose(&orientA, &inverse);
        inertiaA = Mat33(inverse) * inertia * Mat33(orientA);
        spinA = angVelA * orientA;
        b->GetState(&massB, &inertia, &centerB, &orientB, &velB, &angVelB);
        Matrix3__Transpose(&orientB, &inverse);
        inertiaB = Mat33(inverse) * inertia * Mat33(orientB);
        spinB = angVelB * orientB;
        Vec3f armA = centerA - p;
        Vec3f armB = centerB - p;
        Vec3f momentum = velA * massA + velB * massB;
        Vec3f angularA = spinA * inertiaA + massA * Cross(armA, velA);
        Vec3f angularB = spinB * inertiaB + massB * Cross(armB, velB);
        Vec3f w[2];
        float k = (massA + massB) / (massA * massB);
        w[0] = angularA * k - Cross(armA, momentum / massB + rel);
        w[1] = angularB * k - Cross(armB, momentum / massA - rel);
        SymMtx66 s;
        s.m[0] = k * inertiaA.m[0] + armA.y * armA.y + armA.z * armA.z;
        s.m[1] = k * inertiaA.m[1] - armA.x * armA.y;
        s.m[2] = k * inertiaA.m[2] - armA.x * armA.z;
        s.m[3] = -armA.y * armB.y - armA.z * armB.z;
        s.m[4] = armA.y * armB.x;
        s.m[5] = armA.z * armB.x;
        s.m[6] = k * inertiaA.m[4] + armA.x * armA.x + armA.z * armA.z;
        s.m[7] = k * inertiaA.m[5] - armA.y * armA.z;
        s.m[8] = armA.x * armB.y;
        s.m[9] = -armA.x * armB.x - armA.z * armB.z;
        s.m[10] = armA.z * armB.y;
        s.m[11] = k * inertiaA.m[8] + armA.x * armA.x + armA.y * armA.y;
        s.m[12] = armA.x * armB.z;
        s.m[13] = armA.y * armB.z;
        s.m[14] = -armA.x * armB.x - armA.y * armB.y;
        s.m[15] = k * inertiaB.m[0] + armB.y * armB.y + armB.z * armB.z;
        s.m[16] = k * inertiaB.m[1] - armB.x * armB.y;
        s.m[17] = k * inertiaB.m[2] - armB.x * armB.z;
        s.m[18] = k * inertiaB.m[4] + armB.x * armB.x + armB.z * armB.z;
        s.m[19] = k * inertiaB.m[5] - armB.y * armB.z;
        s.m[20] = k * inertiaB.m[8] + armB.x * armB.x + armB.y * armB.y;
        F32 x[6];
        x[0] = w[0].x;
        x[1] = w[0].y;
        x[2] = w[0].z;
        x[3] = w[1].x;
        x[4] = w[1].y;
        x[5] = w[1].z;
        MathUtil__SolveSymmetricSystem(s.m, x, 6, 0.0001f);
        w[0].x = x[0];
        w[0].y = x[1];
        w[0].z = x[2];
        w[1].x = x[3];
        w[1].y = x[4];
        w[1].z = x[5];
        rel = (rel + Cross(w[0], armA) - Cross(w[1], armB)) / (massA + massB);
        DivideBy(momentum, massA + massB);
        a->SetVelocity(rel * massB + momentum, orientA * w[0]);
        b->SetVelocity(rel * -massA + momentum, orientB * w[1]);
    }
}
}

// The frame of the box, not its type or the pointers to the frame.
static inline void CopyBox(OwnedObbShape& to, const OwnedObbShape& from)
{
    to.box.Set(from.box.lo, from.box.hi);
    to.radius = from.radius;
    to.ownRot.Assign(from.ownRot);
    to.ownPos = from.ownPos;
}

static inline void SetBox(CollisionVolume& volume, const OwnedObbShape& box) { CopyBox(volume.box, box); }

// Slot 15 of RigidBodyInterface: gives the body its own copy of the boxes, or no volumes if there are no boxes. 0 if the
// memory runs out.
extern "C" int RigidBodyInterface__SetVolumes(RigidBodyInterface* self, const OwnedObbShape* boxes, int count)
{
    if (self->volumes) CollisionVolumeSet__Destroy(self->volumes, 3);
    if (!boxes) {
        self->volumes = 0;
        return 1;
    }
    void* bounds = self->GetBox();
    self->volumes = new CollisionVolumeSet((ObbShape*)bounds, count);
    CollisionVolumeSet* set = self->volumes;
    if (!set) return 0;
    set->count = count;
    for (unsigned i = 0; i < set->count; i++) SetBox(set->volumes[i], boxes[i]);
    return 1;
}
