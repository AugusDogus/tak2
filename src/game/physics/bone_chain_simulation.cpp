// The simulation of a DynamicBoneChain: forces and velocities of the nodes, link lengths, collision with oriented
// boxes, bending a rope to a point, and the debug display.
#define OWNS_80249FE8
#include "game/functions.h"
#include "game/chain.h"
#include "game/collision.h"
#include "game/engine.h"
#include "game/model.h"

extern "C" {
void DrawCylinder(const Vec3f* a, const Vec3f* b, int color, float radius) asm("DebugDraw__Cylinder");

void DynamicBoneChain__BeginStep(DynamicBoneChain* chain);
void DynamicBoneChain__Integrate(DynamicBoneChain* chain, float dt, Colliders* colliders);
void DynamicBoneChain__ApplyResults(DynamicBoneChain* chain);
void DynamicBoneChain__DrawBox(DynamicBoneChain* chain);
void DynamicBoneChain__SatisfyConstraints(DynamicBoneChain* chain, Colliders* colliders, int passes);
void DynamicBoneChain__CollideLinkWithBox(DynamicBoneChain* chain, int i, ObbShape* box);
int DynamicBoneChain__TestSegmentBox(DynamicBoneChain* chain, ObbShape* box, Vec3f* center, Vec3f* half, Vec3f* ext, F32* depthSq, Vec3f* push);
void DynamicBoneChain__PointToBoxSpace(DynamicBoneChain* chain, ObbShape* box, Vec3f* pos, Vec3f* local, Vec3f* ext, float radius);
void DynamicBoneChain__SegmentToBoxSpace(DynamicBoneChain* chain, ObbShape* box, int i, Vec3f* local, Vec3f* center, Vec3f* half, Vec3f* ext);
int DynamicBoneChain__IsInsideBox(DynamicBoneChain* chain, Vec3f* p, Vec3f* ext);
int DynamicBoneChain__NearestBoxSide(DynamicBoneChain* chain, Vec3f* p, Vec3f* ext);
void DynamicBoneChain__MoveToBoxSide(DynamicBoneChain* chain, int side, ObbShape* box, Vec3f* local, Vec3f* ext, Vec3f* pos);
int DynamicBoneChain__BendLinkToPoint(DynamicBoneChain* chain, Vec3f* p, int i, S32* low);
}

// Result of DynamicBoneChain__TestSegmentBox.
enum BoxContact {
    kContactNone = 0,
    kContactPosX = 1,
    kContactNegX = 2,
    kContactPosY = 3,
    kContactNegY = 4,
    kContactPosZ = 5,
    kContactNegZ = 6,
    kContactEdge = 7
};

// The node is where its control bone or its control position puts it.
static inline int IsHeld(const DynamicBoneChain* chain, int i)
{
    int r = 0;
    if (!(chain->nodes[i].controlMask & lbl_80407058) && (chain->nodes[i].controlMask & lbl_80407054)) r = 1;
    return r;
}
static inline int Collides(const DynamicBoneChain* chain, int i)
{
    int mask = chain->nodes[i].controlMask;
    int r = 0;
    if ((mask & lbl_80407058) || !(mask & lbl_80407054)) {
        if (!(mask & lbl_80407068)) r = 1;
    }
    return r;
}
// The goal of the node comes from the skeleton.
static inline int FollowsSkeleton(const DynamicBoneChain* chain, int i)
{
    int mask = chain->nodes[i].controlMask;
    int r = 0;
    if (mask & lbl_80407058) r = !(mask & lbl_80407054);
    return r;
}

static inline Vec3f operator+=(Vec3f& v, float s) { v = v + s; return v; }
static inline Vec3f operator-=(Vec3f& v, float s) { v = v - s; return v; }

// Sums that read the components through getters: with the operators of Vec3f the loop of DynamicBoneChain__Integrate forms the addresses
// of the wind and the gravity again for every node.
static inline Vec3f Plus(const Vec3f& a, const Vec3f& b) { return Vec3f(a.X() + b.X(), a.Y() + b.Y(), a.Z() + b.Z()); }
static inline Vec3f Minus(const Vec3f& a, const Vec3f& b) { return Vec3f(a.X() - b.X(), a.Y() - b.Y(), a.Z() - b.Z()); }
static inline Vec3f Add(Vec3f& v, const Vec3f& d) { Vec3f t = Plus(v, d); v = t; return t; }

// Cross of math/geom.h by way of locals, which keeps the address of the result out of the loop.
static inline Vec3f CrossByLocals(const Vec3f& a, const Vec3f& b)
{
    Vec3f r;
    float x = a.Y() * b.Z() - b.Y() * a.Z();
    float y = -(a.X() * b.Z() - b.X() * a.Z());
    float z = a.X() * b.Y() - b.X() * a.Y();
    Self(r).Set(x, y, z);
    return r;
}

// BoneChain::Grow with the comparisons the other way round.
static inline void Grow(BoneChain* chain, const Vec3f& p)
{
    chain->lo = Min(p, chain->lo);
    chain->hi = Max(p, chain->hi);
}

// a * b for affine matrices, written out element by element.
static inline Mtx44 MulElements(const Mtx44& a, const Mtx44& b)
{
    Mtx44 t;
    t.m[0][0] = a.m[0][0] * b.m[0][0] + a.m[0][1] * b.m[1][0] + a.m[0][2] * b.m[2][0];
    t.m[0][1] = a.m[0][0] * b.m[0][1] + a.m[0][1] * b.m[1][1] + a.m[0][2] * b.m[2][1];
    t.m[0][2] = a.m[0][0] * b.m[0][2] + a.m[0][1] * b.m[1][2] + a.m[0][2] * b.m[2][2];
    t.m[0][3] = 0.0f;
    t.m[1][0] = a.m[1][0] * b.m[0][0] + a.m[1][1] * b.m[1][0] + a.m[1][2] * b.m[2][0];
    t.m[1][1] = a.m[1][0] * b.m[0][1] + a.m[1][1] * b.m[1][1] + a.m[1][2] * b.m[2][1];
    t.m[1][2] = a.m[1][0] * b.m[0][2] + a.m[1][1] * b.m[1][2] + a.m[1][2] * b.m[2][2];
    t.m[1][3] = 0.0f;
    t.m[2][0] = a.m[2][0] * b.m[0][0] + a.m[2][1] * b.m[1][0] + a.m[2][2] * b.m[2][0];
    t.m[2][1] = a.m[2][0] * b.m[0][1] + a.m[2][1] * b.m[1][1] + a.m[2][2] * b.m[2][1];
    t.m[2][2] = a.m[2][0] * b.m[0][2] + a.m[2][1] * b.m[1][2] + a.m[2][2] * b.m[2][2];
    t.m[2][3] = 0.0f;
    t.m[3][0] = a.m[3][0] * b.m[0][0] + a.m[3][1] * b.m[1][0] + a.m[3][2] * b.m[2][0] + b.m[3][0];
    t.m[3][1] = a.m[3][0] * b.m[0][1] + a.m[3][1] * b.m[1][1] + a.m[3][2] * b.m[2][1] + b.m[3][1];
    t.m[3][2] = a.m[3][0] * b.m[0][2] + a.m[3][1] * b.m[1][2] + a.m[3][2] * b.m[2][2] + b.m[3][2];
    t.m[3][3] = 1.0f;
    return t;
}

// Mtx44::SetEulerZXY, which the header defines too early for Mul to be inlined into it.
static inline void SetEulerZXY(Mtx44& m, const Vec3f& angles)
{
    Mtx44 tx;
    Mtx44& x = tx;
    Mtx44 y;
    Mtx44 z;
    Mtx44 xy;
    x.SetRotX(angles.x);
    y.SetRotY(angles.y);
    z.SetRotZ(angles.z);
    xy.Mul(x, y);
    m.Mul(z, xy);
}

static inline const Mtx44& BoneMatrix(Bone* bone) { return *(const Mtx44*)Bone__GetWorldMatrix(bone); }

// One step of dt seconds.
extern "C" void DynamicBoneChain__Update(DynamicBoneChain* chain, float dt, Colliders* colliders)
{
    DynamicBoneChain__BeginStep(chain);
    DynamicBoneChain__Integrate(chain, dt, colliders);
    DynamicBoneChain__ApplyResults(chain);
}

// Start of a step: velocities from the last step, the wind at the mean position of the nodes that feel it, the frame of
// the box, and the number of links that follow the skeleton.
extern "C" void DynamicBoneChain__BeginStep(DynamicBoneChain* chain)
{
    if (!IsZero(chain->dt, chain->globalDamping)) {
        float inv = chain->globalDamping / chain->dt;
        for (int i = 0; i < chain->count; i++) {
            chain->nodes[i].vel = (chain->links[i].pos - chain->nodes[i].pos) * inv;
            chain->nodes[i].pos = chain->links[i].pos;
            chain->nodes[i].prevGoal = chain->nodes[i].goal;
        }
    }
    Vec3f pos(0.0f, 0.0f, 0.0f);
    Vec3f vel(0.0f, 0.0f, 0.0f);
    int n = 0;
    chain->boxUsed = 0;
    for (int i = 0; i < chain->count; i++) {
        if (chain->nodes[i].controlMask & kChainWind) {
            n++;
            pos += chain->nodes[i].pos;
            vel += chain->nodes[i].vel;
        }
        int used = chain->boxUsed;
        if (chain->nodes[i].controlMask & kChainBox) used |= 1;
        chain->boxUsed = used != 0;
    }
    ZeroVec(chain->wind);
    chain->windSpeed = 0.0f;
    if (n > 0) {
        float k = 1.0f / (float)n;
        pos *= k;
        vel *= k;
        WindMgr__ApplyForces(&pos, &chain->wind, 0x10);
        if (!IsZero(gTime.dt, 1.0f)) chain->wind *= 1.0f / gTime.dt;
        else ZeroVec(chain->wind);
        Vec3f d = chain->wind - vel;
        chain->windSpeed = d.Length();
    }
    if (chain->boxUsed && chain->interactiveBox) {
        U8 id;
        if (Skeleton__FindBoneIdByName(chain->links[0].bone->skeleton, &id, chain->boxParent)) {
            chain->boxBone = (Bone*)Skeleton__GetBoneById(chain->links[0].bone->skeleton, id);
            SetEulerZXY(chain->boxLocal, chain->boxOrientation);
            chain->boxLocal.SetPos(chain->boxLocation);
        } else {
            chain->boxBone = 0;
            SetEulerZXY(chain->box, chain->boxOrientation);
            chain->box.SetPos(chain->boxLocation);
            Matrix__InvertAffine(&chain->box, &chain->boxInverse);
        }
    }
    if (chain->nodes[0].controlMask & kChainSpring) chain->nodes[0].controlMask |= kChainPinned;
    chain->skeletonLinks = chain->count - 1;
    while (chain->skeletonLinks > 0 && !FollowsSkeleton(chain, chain->skeletonLinks)) chain->skeletonLinks--;
    if (chain->nextChain) DynamicBoneChain__BeginStep(chain->nextChain);
}

// Moves the nodes by dt seconds, then keeps the links at their length. Held nodes go to their control. The others take
// up wind, drag and gravity; with kChainSpring a damped spring pulls them to a goal, which is the control or, without
// kChainPinned, the place where the skeleton would have the end of the link.
extern "C" void DynamicBoneChain__Integrate(DynamicBoneChain* chain, float dt, Colliders* colliders)
{
    chain->dt = dt;
    if (Bone__IsRenderable(chain->links[1].bone)) {
        Mat33 frame;
        if (chain->skeletonLinks > 0) {
            Mtx44 m;
            Vec3f pos;
            F32 scaleX, scaleY, scaleZ, shearX, shearY, shearZ;
            Bone* root = chain->links[0].bone;
            m = MulElements(root->def->bind, BoneMatrix(root)) * *chain->world;
            Matrix__Decompose(&m, &frame, &pos, &scaleX, &scaleY, &scaleZ, &shearX, &shearY, &shearZ);
        }
        Mtx44 boneMtx;
        Mat33 linkFrame;        // stays that of the last skeleton link for the links behind it
        Mat33 swing;
        Vec3f x, y, z, goal;
        for (int i = 0; i < chain->count; i++) {
            if (i > 0 && i <= chain->skeletonLinks) linkFrame = chain->links[i].rot * frame;
            if (IsHeld(chain, i)) {
                chain->nodes[i].activeInvMass = 0.0f;
                if (chain->nodes[i].control)
                    chain->links[i].pos = chain->nodes[i].controlPos * BoneMatrix(chain->nodes[i].control) * *chain->world;
                else
                    chain->links[i].pos = chain->nodes[i].controlPos;
                chain->nodes[i].goal = chain->links[i].pos;
            } else {
                // links[i].pos is first the acceleration, then the velocity, then the new position.
                chain->nodes[i].activeInvMass = chain->nodes[i].invMass;
                chain->links[i].pos = chain->nodes[i].force;
                if (chain->nodes[i].controlMask & kChainWind) {
                    float k = chain->nodes[i].dragCoefficient * chain->windSpeed;
                    chain->links[i].pos += Minus(chain->wind, chain->nodes[i].vel) * k;
                }
                chain->links[i].pos *= chain->nodes[i].activeInvMass;
                if (chain->nodes[i].controlMask & kChainGravity) Add(chain->links[i].pos, chain->gravity);
                chain->links[i].pos = chain->nodes[i].vel + chain->links[i].pos * chain->dt;
                if (!(chain->nodes[i].controlMask & kChainSpring)) {
                    chain->links[i].pos *= chain->dt;
                    chain->links[i].pos += chain->nodes[i].pos;
                    chain->nodes[i].goal = chain->links[i].pos;
                } else {
                    if (chain->nodes[i].controlMask & kChainPinned) {
                        if (chain->nodes[i].control)
                            goal = chain->nodes[i].controlPos * BoneMatrix(chain->nodes[i].control) * *chain->world;
                        else
                            goal = chain->nodes[i].controlPos;
                    } else {
                        if (chain->nodes[i].control) {
                            Bone__GetParentSpaceMatrix(chain->nodes[i].control, &boneMtx);
                            boneMtx.GetRot(chain->links[i].rot);
                        }
                        goal = linkFrame.Fwd();
                        goal = goal * (chain->scale * chain->links[i].bone->def->length) + chain->links[i - 1].pos;
                    }
                    // Implicit step of the spring.
                    float c = 2.0f * chain->nodes[i].dampingFactor * chain->nodes[i].naturalFrequency;
                    float g = chain->dt * (chain->dt * chain->nodes[i].naturalFrequency * chain->nodes[i].naturalFrequency + c);
                    float inv = 1.0f / (g + 1.0f);
                    chain->links[i].pos += (chain->nodes[i].pos - chain->nodes[i].prevGoal) * c;
                    chain->links[i].pos *= chain->dt;
                    chain->links[i].pos += chain->nodes[i].pos + goal * g;
                    chain->links[i].pos *= inv;
                    chain->nodes[i].goal = goal;
                }
            }
            // Turns the frame of the next link to where this one points now.
            if (i > 0 && i < chain->skeletonLinks) {
                z = linkFrame * (chain->nodes[i].pos - chain->nodes[i - 1].pos);
                if (!Normalize(z)) z.Set(0.0f, 0.0f, 1.0f);
                if (z.x > 0.99999f) {
                    z.Set(1.0f, 0.0f, 0.0f);
                    y.Set(0.0f, 1.0f, 0.0f);
                } else if (z.x < -0.99999f) {
                    z.Set(-1.0f, 0.0f, 0.0f);
                    y.Set(0.0f, 1.0f, 0.0f);
                } else {
                    y.Set(0.0f, z.z, -z.y);
                    NormFast(y);
                }
                x = CrossByLocals(y, z);
                swing.SetRows(x, y, z);
                frame = swing * linkFrame;
            }
        }
        DynamicBoneChain__SatisfyConstraints(chain, colliders, (int)(chain->iterationRate * chain->dt) + 1);
        if (chain->nextChain) DynamicBoneChain__Integrate(chain->nextChain, chain->dt, colliders);
    }
}

// End of a step: clears the forces and moves the bones to the nodes.
extern "C" void DynamicBoneChain__ApplyResults(DynamicBoneChain* chain)
{
    for (int i = 0; i < chain->count; i++) ZeroVec(chain->nodes[i].force);
    if (chain->nextChain) DynamicBoneChain__ClearForces(chain->nextChain);
    BoneChain__PoseBones(chain);
    DynamicBoneChain__DrawBox(chain);
}

// Draws the box of the chain and of those that follow it.
extern "C" void DynamicBoneChain__DrawBox(DynamicBoneChain* chain)
{
    if (chain->interactiveBox || chain->unk_74) {
        Vec3f lo = -chain->boxSize;
        DebugDraw__BoxTransformed(&chain->boxSize, &lo, &chain->box, 6);
    }
    if (chain->nextChain) DynamicBoneChain__DrawBox(chain->nextChain);
}

// Brings the links to their length in a number of passes, moves the nodes out of the oriented boxes among the colliders
// and into the box of the chain, and updates the bounds.
extern "C" void DynamicBoneChain__SatisfyConstraints(DynamicBoneChain* chain, Colliders* colliders, int passes)
{
    Vec3f d;
    int i;
    float scaleSq = chain->scale * chain->scale;
    for (int pass = 0; pass < passes; pass++) {
        for (i = 1; i < chain->count; i++) {
            d = chain->links[i].pos - chain->links[i - 1].pos;
            float k = LenSq(d);
            float restSq = scaleSq * chain->nodes[i].restLengthSq;
            float den = (k + restSq) * (chain->nodes[i - 1].activeInvMass + chain->nodes[i].activeInvMass);
            k -= restSq;
            if (!IsZero(den, k)) {
                k /= den;
                d *= k;
                chain->links[i - 1].pos += d * chain->nodes[i - 1].activeInvMass;
                chain->links[i].pos -= d * chain->nodes[i].activeInvMass;
            }
        }
    }
    chain->collided = 0;
    if (colliders) {
        for (ObbShape* box = (ObbShape*)colliders->First(); box; box = (ObbShape*)colliders->Next()) {
            if (Collides(chain, 0)) {
                if (!Collides(chain, 1)) {
                    Vec3f ext;
                    DynamicBoneChain__PointToBoxSpace(chain, box, &chain->links[0].pos, &lbl_803D575C, &ext, chain->scale * chain->nodes[0].radius);
                    if (DynamicBoneChain__IsInsideBox(chain, &lbl_803D575C, &ext)) {
                        int side = DynamicBoneChain__NearestBoxSide(chain, &lbl_803D575C, &ext);
                        DynamicBoneChain__MoveToBoxSide(chain, side, box, &lbl_803D575C, &ext, &chain->links[0].pos);
                        chain->collided = 1;
                    }
                } else {
                    lbl_803D575C = MulRows(chain->links[0].pos - *box->pos, *box->rot);
                }
            }
            for (i = 1; i < chain->count; i++) DynamicBoneChain__CollideLinkWithBox(chain, i, box);
        }
    }
    if (chain->boxUsed) {
        if (chain->boxBone) {
            chain->box = MulElements(chain->boxLocal * chain->boxBone->def->bind, BoneMatrix(chain->boxBone)) * *chain->world;
            Matrix__InvertAffine(&chain->box, &chain->boxInverse);
        }
        for (i = 0; i < chain->count; i++) {
            if (!IsHeld(chain, i) && (chain->nodes[i].controlMask & kChainBox)) {
                Vec3f p = chain->links[i].pos * chain->boxInverse;
                if (p.x > chain->BoxSize().x) p.x = chain->BoxSize().x;
                else if (p.x < -chain->BoxSize().x) p.x = -chain->BoxSize().x;
                if (p.y > chain->BoxSize().y) p.y = chain->BoxSize().y;
                else if (p.y < -chain->BoxSize().y) p.y = -chain->BoxSize().y;
                if (p.z > chain->BoxSize().z) p.z = chain->BoxSize().z;
                else if (p.z < -chain->BoxSize().z) p.z = -chain->BoxSize().z;
                chain->links[i].pos = p * chain->box;
            }
        }
    }
    if (chain->hook) chain->hook->Run();
    chain->lo = chain->nodes[0].pos;
    chain->hi = chain->nodes[0].pos;
    for (i = 1; i < chain->count; i++) Grow(chain, chain->nodes[i].pos);
    chain->lo -= chain->maxLinkLength * chain->scale;
    chain->hi += chain->maxLinkLength * chain->scale;
}

// Moves link i out of a box. lbl_803D575C holds the node before it in the space of the box, from the call for that link.
// When both nodes collide the segment between them is pushed out, otherwise only the end point.
extern "C" void DynamicBoneChain__CollideLinkWithBox(DynamicBoneChain* chain, int i, ObbShape* box)
{
    if (!Collides(chain, i - 1)) {
        if (!Collides(chain, i)) return;
        if (i == chain->count - 1 || !Collides(chain, i + 1)) {
            Vec3f ext;
            DynamicBoneChain__PointToBoxSpace(chain, box, &chain->links[i].pos, &lbl_803D575C, &ext, chain->scale * chain->nodes[i].radius);
            if (DynamicBoneChain__IsInsideBox(chain, &lbl_803D575C, &ext)) {
                int side = DynamicBoneChain__NearestBoxSide(chain, &lbl_803D575C, &ext);
                DynamicBoneChain__MoveToBoxSide(chain, side, box, &lbl_803D575C, &ext, &chain->links[i].pos);
                chain->collided = 1;
            }
        } else {
            lbl_803D575C = MulRows(chain->links[i].pos - *box->pos, *box->rot);
        }
        return;
    }
    if (!Collides(chain, i)) return;
    Vec3f p;
    Vec3f center;
    Vec3f half;
    Vec3f ext;
    Vec3f push;
    F32 depthSq;
    DynamicBoneChain__SegmentToBoxSpace(chain, box, i, &p, &center, &half, &ext);
    switch (DynamicBoneChain__TestSegmentBox(chain, box, &center, &half, &ext, &depthSq, &push)) {
    case kContactNone:
        lbl_803D575C = p;
        return;
    case kContactPosX:
        if (X(lbl_803D575C) < ext.x) SetX(lbl_803D575C, ext.x);
        if (X(p) < ext.x) SetX(p, ext.x);
        break;
    case kContactNegX:
        if (X(lbl_803D575C) > -ext.x) SetX(lbl_803D575C, -ext.x);
        if (X(p) > -ext.x) SetX(p, -ext.x);
        break;
    case kContactPosY:
        if (Y(lbl_803D575C) < ext.y) SetY(lbl_803D575C, ext.y);
        if (Y(p) < ext.y) SetY(p, ext.y);
        break;
    case kContactNegY:
        if (Y(lbl_803D575C) > -ext.y) SetY(lbl_803D575C, -ext.y);
        if (Y(p) > -ext.y) SetY(p, -ext.y);
        break;
    case kContactPosZ:
        if (Z(lbl_803D575C) < ext.z) SetZ(lbl_803D575C, ext.z);
        if (Z(p) < ext.z) SetZ(p, ext.z);
        break;
    case kContactNegZ:
        if (Z(lbl_803D575C) > -ext.z) SetZ(lbl_803D575C, -ext.z);
        if (Z(p) > -ext.z) SetZ(p, -ext.z);
        break;
    case kContactEdge:
        lbl_803D575C += push;
        p += push;
        break;
    }
    chain->links[i - 1].pos = lbl_803D575C * *box->rot + *box->pos;
    chain->links[i].pos = p * *box->rot + *box->pos;
    lbl_803D575C = p;
    chain->collided = 1;
}

// Separating axis test of a segment (center and half of it, in the space of the box) against a box of half size ext.
// Returns a BoxContact; push is the way out for kContactEdge. depthSq gets the square of the smallest overlap.
extern "C" int DynamicBoneChain__TestSegmentBox(DynamicBoneChain* chain, ObbShape* box, Vec3f* center, Vec3f* half, Vec3f* ext, F32* depthSq,
    Vec3f* push)
{
    Vec3f a;
    float cross[3];
    float scale[3];
    float overlap[6];       // on the axes of the box, then on their cross products with the segment
    a = Abs(*half);
    overlap[0] = X(*ext) + X(a) - Abs(X(*center));
    if (overlap[0] < 0.0f) return kContactNone;
    overlap[1] = Y(*ext) + Y(a) - Abs(Y(*center));
    if (overlap[1] < 0.0f) return kContactNone;
    overlap[2] = Z(*ext) + Z(a) - Abs(Z(*center));
    if (overlap[2] < 0.0f) return kContactNone;
    cross[0] = Z(*center) * Y(*half) - Y(*center) * Z(*half);
    overlap[3] = Y(*ext) * Z(a) + Z(*ext) * Y(a) - Abs(cross[0]);
    if (overlap[3] < 0.0f) return kContactNone;
    cross[1] = X(*center) * Z(*half) - Z(*center) * X(*half);
    overlap[4] = X(*ext) * Z(a) + Z(*ext) * X(a) - Abs(cross[1]);
    if (overlap[4] < 0.0f) return kContactNone;
    cross[2] = Y(*center) * X(*half) - X(*center) * Y(*half);
    overlap[5] = X(*ext) * Y(a) + Y(*ext) * X(a) - Abs(cross[2]);
    if (overlap[5] < 0.0f) return kContactNone;

    float sq;
    int axis = overlap[0] < overlap[1] ? (overlap[0] < overlap[2] ? 0 : 2) : (overlap[1] < overlap[2] ? 1 : 2);
    *depthSq = overlap[axis] * overlap[axis];
    scale[0] = overlap[3] / (Y(*half) * Y(*half) + Z(*half) * Z(*half));
    sq = overlap[3] * scale[0];
    if (sq < *depthSq) {
        *depthSq = sq;
        axis = 3;
    }
    scale[1] = overlap[4] / (X(*half) * X(*half) + Z(*half) * Z(*half));
    sq = overlap[4] * scale[1];
    if (sq < *depthSq) {
        *depthSq = sq;
        axis = 4;
    }
    scale[2] = overlap[5] / (X(*half) * X(*half) + Y(*half) * Y(*half));
    sq = overlap[5] * scale[2];
    if (sq < *depthSq) {
        *depthSq = sq;
        axis = 5;
    }
    switch (axis) {
    case 0:
        return X(*center) < 0.0f ? kContactNegX : kContactPosX;
    case 1:
        return Y(*center) < 0.0f ? kContactNegY : kContactPosY;
    case 2:
        return Z(*center) < 0.0f ? kContactNegZ : kContactPosZ;
    case 3:
        push->x = 0.0f;
        if (cross[0] >= 0.0f) {
            push->y = -scale[0] * Z(*half);
            push->z = scale[0] * Y(*half);
        } else {
            push->y = scale[0] * Z(*half);
            push->z = -scale[0] * Y(*half);
        }
        break;
    case 4:
        // The original uses half.z for push.z too, where the cross product needs half.x.
        push->y = 0.0f;
        if (cross[1] >= 0.0f) {
            push->x = scale[1] * Z(*half);
            push->z = -scale[1] * Z(*half);
        } else {
            push->x = -scale[1] * Z(*half);
            push->z = scale[1] * Z(*half);
        }
        break;
    default:
        push->z = 0.0f;
        if (cross[2] >= 0.0f) {
            push->x = -scale[2] * Y(*half);
            push->y = scale[2] * X(*half);
        } else {
            push->x = scale[2] * Y(*half);
            push->y = -scale[2] * X(*half);
        }
        break;
    }
    return kContactEdge;
}

// Brings a point into the space of a box. ext is the half size of the box, grown by the radius of the node.
extern "C" void DynamicBoneChain__PointToBoxSpace(DynamicBoneChain* chain, ObbShape* box, Vec3f* pos, Vec3f* local, Vec3f* ext, float radius)
{
    *local = MulRows(*pos - *box->pos, *box->rot);
    *ext = box->box.hi * chain->constraintScale;
    *ext += chain->constraintScale * radius;
}

// The same for link i, with the middle and the half of the segment that starts at the node before it (lbl_803D575C).
extern "C" void DynamicBoneChain__SegmentToBoxSpace(DynamicBoneChain* chain, ObbShape* box, int i, Vec3f* local, Vec3f* center, Vec3f* half,
    Vec3f* ext)
{
    *local = MulRows(chain->links[i].pos - *box->pos, *box->rot);
    *center = (lbl_803D575C + *local) * 0.5f;
    *half = *local - *center;
    *ext = box->box.hi * chain->constraintScale;
    *ext += chain->constraintScale * chain->scale * chain->nodes[i].radius;
}

// True when p is inside a box of half size ext.
extern "C" int DynamicBoneChain__IsInsideBox(DynamicBoneChain* chain, Vec3f* p, Vec3f* ext)
{
    int r = 0;
    if (p->x > -ext->x && p->y > -ext->y && p->z > -ext->z && p->x < ext->x && p->y < ext->y) r = p->z < ext->z;
    return r;
}

// The side of the box that is nearest to p: 0 to 2 for -x, -y and -z, 3 to 5 for +x, +y and +z.
extern "C" int DynamicBoneChain__NearestBoxSide(DynamicBoneChain* chain, Vec3f* p, Vec3f* ext)
{
    Vec3f d = *p + *ext;
    int side = 0;
    float least = X(d);
    if (Y(d) < least) {
        least = Y(d);
        side = 1;
    }
    if (Z(d) < least) {
        least = Z(d);
        side = 2;
    }
    d = *ext - *p;
    if (X(d) < least) {
        least = X(d);
        side = 3;
    }
    if (Y(d) < least) {
        least = Y(d);
        side = 4;
    }
    if (Z(d) < least) side = 5;
    return side;
}

// Moves a point in the space of the box onto a side of it (see DynamicBoneChain__NearestBoxSide); pos gets its place in the world.
extern "C" void DynamicBoneChain__MoveToBoxSide(DynamicBoneChain* chain, int side, ObbShape* box, Vec3f* local, Vec3f* ext, Vec3f* pos)
{
    switch (side) {
    case 0: local->x = -ext->x; break;
    case 1: local->y = -ext->y; break;
    case 2: local->z = -ext->z; break;
    case 3: local->x = ext->x; break;
    case 4: local->y = ext->y; break;
    case 5: local->z = ext->z; break;
    default: break;
    }
    *pos = *local * *box->rot + *box->pos;
}

// Bends the chain to the point p, in a number of steps, at the link that is nearest to it. The search starts at link
// start and skips held links; with a negative start it covers the whole chain. Returns the link, or -1 when p is out of
// reach.
extern "C" int DynamicBoneChain__BendToPoint(DynamicBoneChain* chain, Vec3f* p, int start, int steps)
{
    float best = chain->count * chain->maxLinkLength;
    best *= best;
    Vec3f d = *p - chain->links[0].pos;
    float distSq = LenSq(d);
    int i;
    if (distSq > best) return -1;
    int cur = start;
    S32 low = cur;
    if (cur < 0) {
        if (!IsHeld(chain, 0)) {
            best = distSq;
            cur = 0;
        }
        for (i = 1; i < chain->count; i++) {
            if (!IsHeld(chain, i)) {
                d = *p - chain->links[i].pos;
                distSq = LenSq(d);
                if (distSq < best) {
                    best = distSq;
                    cur = i;
                }
            }
        }
        if (cur < 0) return -1;
        low = cur;
        if (!DynamicBoneChain__BendLinkToPoint(chain, p, cur, &low)) return -1;
    } else if (IsHeld(chain, cur)) {
        // The nearest free link by number.
        int below = start - 1;
        while (below >= 0 && IsHeld(chain, below)) below--;
        int above = start + 1;
        while (above < chain->count && IsHeld(chain, above)) above++;
        if (below < 0) {
            if (above >= chain->count) return -1;
            cur = above;
        } else if (above < chain->count) {
            int down = start - below;
            int up = above - start;
            cur = above;
            if (down <= up) cur = below;
        } else {
            cur = below;
        }
    }
    for (i = 0; i < steps; i++) {
        d = *p - chain->links[cur].pos;
        best = LenSq(d);
        int from = cur;
        int j = cur - 1;
        while (j >= 0 && !IsHeld(chain, j)) {
            d = *p - chain->links[j].pos;
            distSq = LenSq(d);
            if (distSq > best) break;
            cur = j;
            best = distSq;
            j = cur - 1;
        }
        j = from + 1;
        while (j < chain->count && !IsHeld(chain, j)) {
            d = *p - chain->links[j].pos;
            distSq = LenSq(d);
            if (distSq > best) break;
            cur = j;
            best = distSq;
            j = cur + 1;
        }
        if (!DynamicBoneChain__BendLinkToPoint(chain, p, cur, &low)) return -1;
    }
    return cur;
}

// Moves link i, or the two ends of the segment next to it, so that the chain passes through p, then brings the links
// from *low on back to their length. *low becomes the first link that moved. Returns 0 when p is beyond an end of the
// chain.
extern "C" int DynamicBoneChain__BendLinkToPoint(DynamicBoneChain* chain, Vec3f* p, int i, S32* low)
{
    Vec3f toA, toB, segA, segB;
    float ta, tb;       // place of p along the segments before and after the link, -0.5 to 0.5
    if (i == 0 || IsHeld(chain, i - 1)) {
        ta = 1.0f;
    } else {
        toA = *p - chain->links[i - 1].pos;
        segA = chain->links[i].pos - chain->links[i - 1].pos;
        ta = Dot(toA, segA) / Dot(segA, segA) - 0.5f;
        if (i == chain->count - 1 && ta > 0.5f) return 0;
    }
    if (i == chain->count - 1 || IsHeld(chain, i + 1)) {
        tb = -1.0f;
    } else {
        toB = *p - chain->links[i].pos;
        segB = chain->links[i + 1].pos - chain->links[i].pos;
        tb = Dot(toB, segB) / Dot(segB, segB) - 0.5f;
        if (i == 0 && tb < -0.5f) return 0;
    }
    float da = Abs(ta);
    float db = Abs(tb);
    if (da > 0.5f && db > 0.5f) {
        chain->links[i].pos = *p;
    } else {
        Vec3f d;
        float k;
        if (da < db) {
            k = ta - 0.5f;
            d = toA * (ta * 2.0f) - segA * (k * 2.0f * (ta + 1.0f));
            i--;
        } else {
            k = tb - 0.5f;
            d = toB * (tb * 2.0f) - segB * (k * 2.0f * (tb + 1.0f));
        }
        chain->links[i + 1].pos = *p - d * k;
        chain->links[i].pos = chain->links[i + 1].pos - d;
    }
    if (i < *low) *low = i;
    if (*low <= 0) *low = 1;
    float scaleSq = chain->scale * chain->scale;
    for (int j = *low; j < chain->count; j++) {
        Vec3f d;
        d = chain->links[j].pos - chain->links[j - 1].pos;
        float k = Dot(d, d);
        float restSq = scaleSq * chain->nodes[j].restLengthSq;
        float den = (k + restSq) * (chain->nodes[j - 1].activeInvMass + chain->nodes[j].activeInvMass);
        k = k - restSq;
        if (!IsZero(den, k)) {
            k /= den;
            d *= k;
            chain->links[j - 1].pos += d * chain->nodes[j - 1].activeInvMass;
            chain->links[j].pos -= d * chain->nodes[j].activeInvMass;
        }
    }
    (*low)--;
    return 1;
}

// Draws the shapes that collide: capsules between free nodes, a sphere for a free node between held ones. The color goes
// up by one for each; lines adds the links and their ends.
extern "C" void DynamicBoneChain__DebugDraw(DynamicBoneChain* chain, int color, int lines)
{
    if (!IsHeld(chain, 0) && IsHeld(chain, 1)) {
        DebugDraw__Sphere_801BDB9C(&chain->links[0].pos, color % 7, chain->constraintScale * chain->scale * chain->nodes[0].radius);
        color++;
    }
    for (int i = 1; i < chain->count; i++) {
        int c = color % 7;
        int drawn = 0;
        if (IsHeld(chain, i - 1)) {
            if (!IsHeld(chain, i) && (i == chain->count - 1 || IsHeld(chain, i + 1))) {
                DebugDraw__Sphere_801BDB9C(&chain->links[i].pos, color % 7, chain->constraintScale * chain->scale * chain->nodes[i].radius);
                drawn = 1;
            }
        } else if (!IsHeld(chain, i)) {
            DrawCylinder(&chain->links[i - 1].pos, &chain->links[i].pos, c,
                chain->scale * chain->constraintScale * chain->nodes[i].radius);
            float outer = chain->constraintScale * 1.414f;
            DrawCylinder(&chain->links[i - 1].pos, &chain->links[i].pos, c + 8, chain->scale * outer * chain->nodes[i].radius);
            drawn = 1;
        }
        if (lines) {
            DebugDraw__Line_801BDA74(&chain->links[i - 1].pos, &chain->links[i].pos, c);
            DebugDraw__Point_801BDB48(&chain->links[i - 1].pos, c, 0.05f);
            DebugDraw__Point_801BDB48(&chain->links[i].pos, c, 0.05f);
            drawn = 1;
        }
        if (drawn) color++;
    }
}

// Places the box of the chain: m is its frame on the bone, or in the world without one.
extern "C" void DynamicBoneChain__SetRootTransform(DynamicBoneChain* chain, Bone* bone, Mtx44* m)
{
    chain->boxBone = bone;
    if (bone) {
        chain->boxLocal = *m;
    } else {
        chain->box = *m;
        Matrix__InvertOrthonormal(m, &chain->boxInverse);
    }
}

// Puts the nodes at the given points, the held ones at their controls, brings the links to their length and leaves
// everything at rest.
extern "C" void DynamicBoneChain__SetPositions(DynamicBoneChain* chain, Vec3f* points, int passes)
{
    int i;
    for (i = 0; i < chain->count; i++) {
        if (IsHeld(chain, i)) {
            chain->nodes[i].activeInvMass = 0.0f;
            if (chain->nodes[i].control)
                chain->links[i].pos = chain->nodes[i].controlPos * BoneMatrix(chain->nodes[i].control) * *chain->world;
            else
                chain->links[i].pos = chain->nodes[i].controlPos;
        } else {
            chain->nodes[i].activeInvMass = chain->nodes[i].invMass;
            chain->links[i].pos = points[i];
        }
    }
    chain->boxUsed = 0;
    DynamicBoneChain__SatisfyConstraints(chain, 0, passes);
    for (i = 0; i < chain->count; i++) {
        chain->nodes[i].pos = chain->links[i].pos;
        chain->nodes[i].prevGoal = chain->nodes[i].pos;
        chain->nodes[i].goal = chain->nodes[i].prevGoal;
        ZeroVec(chain->nodes[i].vel);
    }
    BoneChain__PoseBones(chain);
}

// Makes the chain of the bones "<name>1", "<name>2", ... of an instance. world defaults to the matrix of the instance.
// Returns 0 and leaves the chain empty when that fails.
extern "C" int BoneChain__BindNumberedBones(BoneChain* chain, Instance* inst, char* name, Mtx44* world)
{
    if (BoneChain__SetName(chain, name)) {
        // A bone name has at most 16 characters, which limits the number.
        int limit = 1;
        int digits = 16 - strlen(name);
        if (digits > 0) {
            do {
                limit *= 10;
                if (--digits <= 0) break;
            } while (limit <= 0x7FFFFFFF / 10);
            if (digits > 0) limit = 0x7FFFFFFF;
        }
        Skeleton* skeleton = inst->skeleton;
        int count = 1;
        char boneName[0x18];
        Bone* bone;
        while (count < limit) {
            sprintf(boneName, "%s%d", name, count);
            if (!Skeleton__FindBoneByName(skeleton, &bone, boneName)) break;
            count++;
        }
        if (chain->AllocateBones(count)) {
            for (int i = 1; i < count; i++) {
                sprintf(boneName, "%s%d", name, i);
                Skeleton__FindBoneByName(skeleton, &bone, boneName);
                if (!chain->SetBone(i, bone)) return chain->ClearBones();
            }
            if (!world) world = &inst->mtx;
            if (chain->Attach(inst, world)) return 1;
        }
    }
    return chain->ClearBones();
}
