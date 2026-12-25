// Small parts of the collision code: ground rectangles, tables, the scratch memory lock, and the destructors of the pairs, contacts and arrays.
#define OWNS_802355B8
#include "game/functions.h"
#include "game/collision.h"
#include "game/offset.h"
#include "game/pool.h"

// TerrainMeshPart::allTriangles and allCount.
struct TriangleRange {
    GP(TerrainTriangle) triangles;
    S32 count;
};

extern "C" {
extern S8 lbl_80405FB4, lbl_80405FB5, lbl_80405FB6;
extern const F32 lbl_8037FF40[];        // -0.001
extern const F32 lbl_8037FF44[];        // 0.001
extern S32 lbl_80405758;                // 0x06C3761B: the combinations of three signs that mean inside

// Vtables of the classes that are destroyed here.
extern char lbl_80344EA0[];             // PooledObject
extern char lbl_8037FE18[];             // RayObbPair
extern char lbl_8037FE00[];             // RayAabbPair
extern char lbl_8037FDE8[];             // RaySpherePair
extern char lbl_8037FE60[];             // Touch
extern char lbl_8037FE78[];             // Contact
extern char lbl_8037FBC8[];             // PooledArray<Segment>
extern char lbl_8037FBE0[];             // PooledArray<Vec3f>
extern char lbl_8037FC60[];             // PooledArray<StaticBox*>
extern char lbl_8037FE30[];             // PooledArray<TriangleHit>
extern char lbl_8037FEA8[];             // PooledArray<MeshFace>
extern char lbl_8037FEC0[];             // PooledArray<MeshVertex>
extern char lbl_8037FED8[];             // PooledArray<MeshEdge>
}

static inline void Set(RectXZ* r, float minX, float minZ, float maxX, float maxZ)
{
    r->minX = minX;
    r->minZ = minZ;
    r->maxX = maxX;
    r->maxZ = maxZ;
}

// The destructors are not written as members: an inline ~PooledObject, which they need, would leave a second copy of it in this file.
static inline void SetVtable(PooledObject* self, char* vtable) { OFF(char*, self, 0x10) = vtable; }
// ~PooledObject, the end of every destructor.
static inline void Destroy(PooledObject* self, int flags)
{
    SetVtable(self, lbl_80344EA0);
    if (flags & 1) delete (char*)self;
}
static inline void Delete(PooledObject* object)
{
    if (object) PoolDelete(object);
}
// A pair that dies during the cast gives the ray back the hit and the limit from before it.
template <class T> static inline void DestroyRayPair(T* self, int flags, char* vtable)
{
    SetVtable(self, vtable);
    if (self->linked) {
        RayShape* ray = self->ray;
        CollisionPair* hit = self->prevHit;
        float limit = self->prevLimit;
        if (ray->active && self == ray->hit) {
            ray->hit = hit;
            ray->SetLimit(limit);
        }
    }
    Destroy(self, flags);
}
// In a pool the elements belong to the array, on the heap they are a block of their own.
template <class T> static inline void DestroyArray(PooledArray<T>* self, int flags, char* vtable)
{
    SetVtable(self, vtable);
    if (!self->pool && self->data) operator delete[](self->data);
    Destroy(self, flags);
}

extern "C" {
// Constructor of TriangleRange.
TriangleRange* fn_802378C0(TriangleRange* self)
{
    self->triangles = 0;
    self->count = 0;
    return self;
}

void fn_802378D4(TriangleRange* self, TerrainTriangle* triangles, int count)
{
    self->triangles = triangles;
    self->count = count;
}

void Rect__SetFromAabbXZ(RectXZ* self, const Aabb* box) { Set(self, box->lo.x, box->lo.z, box->hi.x, box->hi.z); }

// Makes the short side as long as the other one, around the same centre.
void Rect__ExpandToSquare(RectXZ* self)
{
    float maxX = self->maxX;
    float minX = self->minX;
    float maxZ = self->maxZ;
    float minZ = self->minZ;
    float width = maxX - minX;
    float depth = maxZ - minZ;
    if (width > depth) {
        float d = (width - depth) * 0.5f;
        self->minZ = minZ - d;
        self->maxZ = maxZ + d;
    } else if (width < depth) {
        float d = (depth - width) * 0.5f;
        self->minX = minX - d;
        self->maxX = maxX + d;
    }
}

// Initialises the globals of the collision code: the directions of the octree children and three bytes that no function reads.
void Collide__ConstructOrDestroyStatics(int construct, int priority)
{
    if (priority == 0xffff && construct) {
        lbl_80405FB4 = -1;
        lbl_80405FB5 = -1;
        lbl_80405FB6 = -1;
        Vec3f* v = lbl_803D56AC;
        v->Set(1.0f, 1.0f, 1.0f);
        v++;
        v->Set(-1.0f, 1.0f, 1.0f);
        v++;
        v->Set(1.0f, -1.0f, 1.0f);
        v++;
        v->Set(-1.0f, -1.0f, 1.0f);
        v++;
        v->Set(1.0f, 1.0f, -1.0f);
        v++;
        v->Set(-1.0f, 1.0f, -1.0f);
        v++;
        v->Set(1.0f, -1.0f, -1.0f);
        v++;
        v->Set(-1.0f, -1.0f, -1.0f);
    }
}

// ~AabbAabbPair
void AabbAabbPair__dtor(AabbAabbPair* self, int flags) { Destroy(self, flags); }

// ~AabbObbPair
void AabbObbPair__dtor(AabbObbPair* self, int flags) { Destroy(self, flags); }

// Sign of f: 0 negative, 1 about zero (within 0.001), 2 positive.
int Triangle__EdgeSign(float f)
{
    if (f < lbl_8037FF40[0]) return 0;
    if (f > lbl_8037FF44[0]) return 2;
    return 1;
}

// Whether a point is in a triangle, from the signs (Triangle__EdgeSign) of its distances to the three edges.
int Triangle__IsInsideFromEdgeSigns(int sign0, int sign1, int sign2)
{
    int bit = sign0 + sign1 * 3 + sign2 * 9;
    int mask = 1 << bit;
    if (lbl_80405758 & mask) return 1;
    return 0;
}

// Sets the number of the mesh part, the index into the tables of the corners and colours.
void TerrainTriangle__SetPart(TerrainTriangle* self, unsigned char part) { self->part = part; }

// Gives the scratch memory of the pool back.
void CollideStack__ReleaseMarker(TriangleCells* self)
{
    if (self->pool && self->lock) self->pool->Unlock(self->lock);
    self->lock = 0;
}

// ~RayObbPair
void RayObbPair__dtor(RayObbPair* self, int flags) { DestroyRayPair(self, flags, lbl_8037FE18); }

// ~RayAabbPair
void RayAabbPair__dtor(RayAabbPair* self, int flags) { DestroyRayPair(self, flags, lbl_8037FE00); }

// ~RaySpherePair
void RaySpherePair__dtor(RaySpherePair* self, int flags) { DestroyRayPair(self, flags, lbl_8037FDE8); }

// ~SphereObbPair
void SphereObbPair__dtor(SphereObbPair* self, int flags) { Destroy(self, flags); }

// ~Touch
void Touch__dtor(Touch* self, int flags)
{
    SetVtable(self, lbl_8037FE60);
    if (self->ownsPair) {
        Delete(self->pair);
    }
    Destroy(self, flags);
}

// ~Contact: deletes the touches that belong to it.
void Contact__dtor(Contact* self, int flags)
{
    SetVtable(self, lbl_8037FE78);
    while (self->touches) {
        Touch* touch = self->touches;
        if (touch->owned) {
            self->touches = touch->next;
            Delete(touch);
        } else {
            self->touches = touch->next;
        }
    }
    Destroy(self, flags);
}

// GetTypeName of CStageTerrain.
const char* CStageTerrain__GetTypeName() { return "Terrain"; }

// StageEntity_v03 of CStageTerrain: draws the triangles that the contact touches.
void CStageTerrain__DebugDrawContact(CStageTerrain* self, Contact* contact)
{
    for (Touch* touch = contact->touches; touch; touch = touch->next) {
        CollisionPair* pair = touch->pair;
        switch (pair->kind) {
        case kPairRayMesh: RayMeshPair__DebugDraw(pair); break;
        case kPairObbMesh: ObbMeshPair__DebugDraw(pair); break;
        case kPairAabbMesh: AabbMeshPair__DebugDraw((char*)pair); break;
        }
    }
}

// CollisionInterface_v00: an interface without a shape.
void* fn_802380B8() { return 0; }

void PooledArray_Segment__dtor(PooledArray<Segment>* self, int flags) { DestroyArray(self, flags, lbl_8037FBC8); }
void PooledArray_Vec3f__dtor(PooledArray<Vec3f>* self, int flags) { DestroyArray(self, flags, lbl_8037FBE0); }
void PooledArray_StaticBox__dtor(PooledArray<GP(StaticBox)>* self, int flags) { DestroyArray(self, flags, lbl_8037FC60); }
void PooledArray_TriangleHit__dtor(PooledArray<TriangleHit>* self, int flags) { DestroyArray(self, flags, lbl_8037FE30); }
void PooledArray_MeshFace__dtor(PooledArray<MeshFace>* self, int flags) { DestroyArray(self, flags, lbl_8037FEA8); }
void PooledArray_MeshVertex__dtor(PooledArray<MeshVertex>* self, int flags) { DestroyArray(self, flags, lbl_8037FEC0); }
void PooledArray_MeshEdge__dtor(PooledArray<MeshEdge>* self, int flags) { DestroyArray(self, flags, lbl_8037FED8); }

// The entry in the list of global constructors.
void Collide__StaticInit() { Collide__ConstructOrDestroyStatics(1, 0xffff); }
}
