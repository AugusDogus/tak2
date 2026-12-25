// The narrow test of two entities: walks their shape trees, makes a pair for every two shapes that touch and collects the pairs in a contact.
#define OWNS_8021EC98
#include "game/functions.h"
#include "game/collision.h"
#include "game/entity.h"
#include "game/pool.h"

// Bits of CollisionPair::done for the first test of each pair class. All are 1, the original keeps them in constants.
#define kAabbAabbTested lbl_80406F94
#define kAabbMeshTested lbl_80406F9C
#define kRayAabbTested lbl_80406FDC
#define kRayObbTested lbl_80406FE8
#define kRaySphereTested lbl_80406FFC
#define kObbObbSpheresTested lbl_80407018
#define kObbMeshTested lbl_80407034
#define kSphereObbSpheresTested lbl_80407048
#define kSphereMeshTested lbl_80407050

extern "C" {
extern const U32 lbl_80406F94, lbl_80406F9C, lbl_80406FDC, lbl_80406FE8, lbl_80406FFC, lbl_80407018, lbl_80407034, lbl_80407048,
    lbl_80407050;

int CStageEntity__TestShapes(CStageEntity* a, CStageEntity* b, GP(Contact)* out, MarkPool* pool);
int CStageEntity__TestTreeWithShape(CStageEntity* tree, CStageEntity* single, int treeFirst, GP(Contact)* out, MarkPool* pool);
void Contact__AddTreeWithShape(Contact* contact, CollisionInterface* node, CollisionShape* shape, int nodeFirst, MarkPool* pool);
int CStageEntity__TestTrees(CStageEntity* a, CStageEntity* b, GP(Contact)* out, MarkPool* pool);
void Contact__AddTrees(Contact* contact, CollisionInterface* a, CollisionInterface* b, MarkPool* pool);
void RayAabbPair__Test(RayAabbPair* pair);
void RayObbPair__Test(RayObbPair* pair);
void RaySpherePair__Test(RaySpherePair* pair);
}

// ---- Layers ----

static inline bool HasAny(const Flags& layers, U32 mask) { return (mask & layers.v) != 0; }
static inline bool LacksAny(const Flags& layers, U32 mask) { return (mask & ~layers.v) != 0; }
// Whether the masks of a let it collide with b.
static inline bool Accepts(const CStageEntity* a, const CStageEntity* b)
{
    const Flags& layers = b->category;
    return (HasAny(layers, a->includeMask.v) || LacksAny(layers, a->includeLacking.v)) && !HasAny(layers, a->excludeMask.v) &&
           !LacksAny(layers, a->excludeLacking.v);
}

// ---- Pairs ----

static inline void Delete(PooledObject* object)
{
    if (object) PoolDelete(object);
}

// The full test of each pair class. It runs once, the result stays in the pair.
static inline int Test(RayMeshPair* pair) { return pair->Test(); }
static inline int Test(RayObbPair* pair)
{
    if (!(pair->done & kRayObbTested)) RayObbPair__Test(pair);
    return pair->hit;
}
static inline int Test(ObbMeshPair* pair)
{
    if (!(pair->done & kObbMeshTested)) pair->Test();
    return pair->hit;
}
static inline int Test(ObbObbPair* pair) { return pair->Test(); }
static inline int Test(RayAabbPair* pair)
{
    if (!(pair->done & kRayAabbTested)) RayAabbPair__Test(pair);
    return pair->hit;
}
static inline int Test(AabbMeshPair* pair)
{
    if (!(pair->done & kAabbMeshTested)) AabbMeshPair__Test(pair);
    return pair->hit;
}
static inline int Test(AabbObbPair* pair) { return pair->Test(); }
static inline int Test(AabbAabbPair* pair)
{
    if (pair->done & kAabbAabbTested) return pair->hit;
    pair->hit = 0;
    pair->done |= kAabbAabbTested;
    return pair->hit = pair->a->box.Overlaps(pair->b->box);
}
static inline int Test(RaySpherePair* pair)
{
    if (!(pair->done & kRaySphereTested)) RaySpherePair__Test(pair);
    return pair->hit;
}
static inline int Test(SphereMeshPair* pair)
{
    if (!(pair->done & kSphereMeshTested)) SphereMeshPair__Test(pair);
    return pair->hit;
}
static inline int Test(SphereObbPair* pair) { return pair->Test(); }

// The cheap test of the bounding spheres that comes before Test.
static inline int TestSpheres(ObbObbPair* pair)
{
    if (!(pair->done & kObbObbSpheresTested)) {
        Vec3f d = pair->a->Pos() - pair->b->Pos();
        float r = pair->a->radius + pair->b->radius;
        pair->spheresHit = LenSq(d.Ref()) < r * r;
        pair->done |= kObbObbSpheresTested;
    }
    return pair->spheresHit;
}
static inline int TestSpheres(SphereObbPair* pair)
{
    if (!(pair->done & kSphereObbSpheresTested)) {
        Vec3f d = pair->sphere->Center() - pair->box->Pos();
        float r = pair->sphere->radius + pair->box->radius;
        pair->spheresHit = LenSq(d.Ref()) < r * r;
        pair->done |= kSphereObbSpheresTested;
    }
    return pair->spheresHit;
}

// Makes a pair of the class Pair; 0 if the shapes do not touch or there is no memory.
template <class Pair, class A, class B> struct PairMaker {
    static Pair* New(CollisionShape* a, CollisionShape* b, MarkPool* pool)
    {
        if (pool) {
            // In two steps: new (pool) Pair gives other code for ObbObbPair.
            Pair* pair = (Pair*)pool->Alloc(sizeof(Pair));
            if (pair) new ((void*)pair) Pair(pool, (A*)a, (B*)b);
            return pair;
        }
        return new Pair(pool, (A*)a, (B*)b);
    }
    static CollisionPair* Make(CollisionShape* a, CollisionShape* b, MarkPool* pool)
    {
        Pair* pair = New(a, b, pool);
        if (pair) {
            if (Test(pair)) return pair;
            Delete(pair);
        }
        return 0;
    }
    static CollisionPair* MakeWithSpheres(CollisionShape* a, CollisionShape* b, MarkPool* pool)
    {
        Pair* pair = New(a, b, pool);
        if (pair) {
            if (TestSpheres(pair) && Test(pair)) return pair;
            Delete(pair);
        }
        return 0;
    }
};

// Tests two shapes. The pair class follows from their types; combinations without a class never touch.
static inline CollisionPair* MakePair(CollisionShape* x, CollisionShape* y, MarkPool* pool)
{
    CollisionShape *hi, *lo;
    if (x->type >= y->type) {
        hi = x;
        lo = y;
    } else {
        hi = y;
        lo = x;
    }
    switch (hi->type) {
    case kShapeMesh: return 0;
    case kShapeRay:
        switch (lo->type) {
        case kShapeMesh: return PairMaker<RayMeshPair, RayShape, MeshShape>::Make(hi, lo, pool);
        }
        return 0;
    case kShapeObb:
        switch (lo->type) {
        case kShapeMesh: return PairMaker<ObbMeshPair, ObbShape, MeshShape>::Make(hi, lo, pool);
        case kShapeRay: return PairMaker<RayObbPair, RayShape, ObbShape>::Make(lo, hi, pool);
        case kShapeObb: return PairMaker<ObbObbPair, ObbShape, ObbShape>::MakeWithSpheres(hi, lo, pool);
        }
        return 0;
    case kShapeAabb:
        switch (lo->type) {
        case kShapeMesh: return PairMaker<AabbMeshPair, AabbShape, MeshShape>::Make(hi, lo, pool);
        case kShapeRay: return PairMaker<RayAabbPair, RayShape, AabbShape>::Make(lo, hi, pool);
        case kShapeObb: return PairMaker<AabbObbPair, AabbShape, ObbShape>::Make(hi, lo, pool);
        case kShapeAabb: return PairMaker<AabbAabbPair, AabbShape, AabbShape>::Make(hi, lo, pool);
        }
        return 0;
    case kShapeSphere:
        switch (lo->type) {
        case kShapeMesh: return PairMaker<SphereMeshPair, SphereShape, MeshShape>::Make(hi, lo, pool);
        case kShapeRay: return PairMaker<RaySpherePair, RayShape, SphereShape>::Make(lo, hi, pool);
        case kShapeObb: return PairMaker<SphereObbPair, SphereShape, ObbShape>::MakeWithSpheres(hi, lo, pool);
        case kShapeAabb: return 0;
        case kShapeSphere: return 0;
        }
    }
    return 0;
}

// ---- Contacts ----

static inline Contact* NewContact(MarkPool* pool)
{
    if (pool) return new (pool) Contact(pool);
    return new Contact(pool);
}
static inline Touch* NewTouch(MarkPool* pool, CollisionShape* a, CollisionShape* b, CollisionPair* pair, int ownsPair)
{
    return pool ? new (pool) Touch(pool, a, b, pair, ownsPair) : new Touch(pool, a, b, pair, ownsPair);
}

extern "C" {
// Tests two entities. Returns their contact, or 0 if the masks exclude them or no shapes touch.
Contact* CStageEntity__TestContact(CStageEntity* a, CStageEntity* b, MarkPool* pool)
{
    if (a == b) return 0;
    if (!Accepts(a, b)) return 0;
    if (!Accepts(b, a)) return 0;
    GP(Contact) contact = 0;
    int ok;
    switch ((U32)a->selectShape << 1 | b->selectShape) {
    case 0: ok = CStageEntity__TestShapes(a, b, &contact, pool); break;
    case 1: ok = CStageEntity__TestTreeWithShape(b, a, 0, &contact, pool); break;
    case 2: ok = CStageEntity__TestTreeWithShape(a, b, 1, &contact, pool); break;
    case 3: ok = CStageEntity__TestTrees(a, b, &contact, pool); break;
    }
    // The goto keeps this exit in front, as in the game.
    if (!contact) {
    none:
        return 0;
    }
    if (!ok || !contact->touches) {
        Delete(contact);
        goto none;
    }
    contact->a = a;
    contact->b = b;
    return contact;
}

// Two entities with one shape each. The contact gets at most one touch.
int CStageEntity__TestShapes(CStageEntity* a, CStageEntity* b, GP(Contact)* out, MarkPool* pool)
{
    if (b == (void*)a->ignoreActor || a == (void*)b->ignoreActor) return 0;
    Contact* contact = NewContact(pool);
    *out = contact;
    if (!contact) return 0;
    CollisionShape* x = (CollisionShape*)a->shape;
    CollisionShape* y = (CollisionShape*)b->shape;
    CollisionPair* pair = MakePair(x, y, pool);
    if (pair) {
        Touch* touch = NewTouch(pool, x, y, pair, 1);
        if (!touch) {
            Delete(pair);
            return 0;
        }
        (*out)->Add(touch, 1);
    }
    return 1;
}

// An entity with a shape tree and one with a single shape. treeFirst: the shapes of the tree come first in the touches.
int CStageEntity__TestTreeWithShape(CStageEntity* tree, CStageEntity* single, int treeFirst, GP(Contact)* out, MarkPool* pool)
{
    if (tree == (void*)single->ignoreActor) return 0;
    CollisionInterface* root = tree->StageEntity_v01(single);
    if (root) {
        *out = NewContact(pool);
        if (*out) {
            Contact__AddTreeWithShape(*out, root, (CollisionShape*)single->shape, treeFirst, pool);
            return tree->StageEntity_v02(*out);
        }
        tree->StageEntity_v02(0);
    }
    return 0;
}

// Tests the shape with the node and everything below it.
void Contact__AddTreeWithShape(Contact* contact, CollisionInterface* node, CollisionShape* shape, int nodeFirst, MarkPool* pool)
{
    CollisionShape* own = (CollisionShape*)node->CollisionInterface_v00();
    if (own) {
        CollisionPair* pair = nodeFirst ? MakePair(own, shape, pool) : MakePair(shape, own, pool);
        if (!pair) {
            node->CollisionInterface_v02(kReportApart, 0);
        } else if (node->CollisionInterface_v01(pair)) {
            Delete(pair);
            node->CollisionInterface_v02(kReportRejected, 0);
        } else {
            Touch* touch = nodeFirst ? NewTouch(pool, own, shape, pair, 1) : NewTouch(pool, shape, own, pair, 1);
            if (!touch) {
                Delete(pair);
                node->CollisionInterface_v02(kReportRejected, 0);
                return;
            }
            contact->Add(touch, 1);
            node->CollisionInterface_v02(kReportTouch, touch);
        }
    }
    CollisionInterface* child;
    while ((child = node->CollisionInterface_v03()) != 0) Contact__AddTreeWithShape(contact, child, shape, nodeFirst, pool);
}

// Two entities with shape trees.
int CStageEntity__TestTrees(CStageEntity* a, CStageEntity* b, GP(Contact)* out, MarkPool* pool)
{
    CollisionInterface* rootA = a->StageEntity_v01(b);
    if (!rootA) return 0;
    CollisionInterface* rootB = b->StageEntity_v01(a);
    if (!rootB) {
        a->StageEntity_v02(0);
        return 0;
    }
    *out = NewContact(pool);
    if (!*out) {
        a->StageEntity_v02(0);
        b->StageEntity_v02(0);
        return 0;
    }
    Contact__AddTrees(*out, rootA, rootB, pool);
    return a->StageEntity_v02(*out) && b->StageEntity_v02(*out);
}

// Tests every shape of the tree a with every shape of the tree b. Nodes without a shape only lead to their children.
void Contact__AddTrees(Contact* contact, CollisionInterface* a, CollisionInterface* b, MarkPool* pool)
{
    CollisionInterface* child;
    CollisionShape* x = (CollisionShape*)a->CollisionInterface_v00();
    if (!x) {
        while ((child = a->CollisionInterface_v03()) != 0) Contact__AddTrees(contact, child, b, pool);
        return;
    }
    CollisionShape* y = (CollisionShape*)b->CollisionInterface_v00();
    if (!y) {
        a->CollisionInterface_v02(kReportNoShape, 0);
        while ((child = b->CollisionInterface_v03()) != 0) Contact__AddTrees(contact, a, child, pool);
        return;
    }
    CollisionPair* pair = MakePair(x, y, pool);
    if (!pair) {
        a->CollisionInterface_v02(kReportApart, 0);
        b->CollisionInterface_v02(kReportApart, 0);
    } else if (a->CollisionInterface_v01(pair) || b->CollisionInterface_v01(pair)) {
        Delete(pair);
        a->CollisionInterface_v02(kReportRejected, 0);
        b->CollisionInterface_v02(kReportRejected, 0);
    } else {
        Touch* touch = NewTouch(pool, x, y, pair, 1);
        if (!touch) {
            Delete(pair);
            a->CollisionInterface_v02(kReportRejected, 0);
            b->CollisionInterface_v02(kReportRejected, 0);
            return;
        }
        contact->Add(touch, 1);
        a->CollisionInterface_v02(kReportTouch, touch);
        b->CollisionInterface_v02(kReportTouch, touch);
    }
    child = a->CollisionInterface_v03();
    if (child) {
        do {
            Contact__AddTrees(contact, child, b, pool);
        } while ((child = a->CollisionInterface_v03()) != 0);
    } else {
        while ((child = b->CollisionInterface_v03()) != 0) Contact__AddTrees(contact, a, child, pool);
    }
}
}
