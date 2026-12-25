#ifndef GAME_ENTITY_H
#define GAME_ENTITY_H
// Things on the stage that take part in collision: the base class, its class ids, the collision layers, the static world.
#include "port/types.h"
#include "math/vec.h"
#include "game/check.h"
#include "game/events.h"
#include "game/flags.h"

class CActor;
class CollisionInterface;
struct CollisionPair;
struct Contact;             // two entities that touch (game/collision.h)
struct MarkPool;
struct StaticBox;
struct TerrainQuadtree;
struct Touch;
template <class E> struct PooledArray;

// The class ids whose symbols have no name yet (kClass_Simple and the other named ones are in game/events.h).
#define kClass_Terrain          lbl_803C5C5C        // 0x20000000, the class of CStageTerrain
#define kClass_Query            lbl_803C5C7C        // 0x60000000, parent of the collision queries
#define kClass_QueryAabb        lbl_803C5CBC        // 0x6C000000
#define kClass_QueryObb         lbl_803C5CCC        // 0x70000000
#define kClass_QuerySphere      lbl_803C5CEC        // 0x78000000
#define kClass_RigidBody        lbl_803C5D0C        // 0x94000000
#define kClass_ShatterPieces    lbl_803C5D6C        // 0x95000000
#define kClass_Weapon           lbl_803C5D7C        // 0x96000000, parent of kClass_Missile
#define kClass_Rope             lbl_803C5D3C        // 0x98800000
#define kClass_Plant            lbl_803C5DAC        // 0x98C00000
#define kClass_SuspensionBridge lbl_803C5DBC        // 0x99000000
#define kClass_Trampoline       lbl_803C5DCC        // 0x99400000
#define kClass_VolTrigger       lbl_803C5DDC        // 0x99800000
#define kClass_Zipline          lbl_803C5DEC        // 0x9A000000
#define kClass_Device           lbl_803C5DFC        // 0x98500000
#define kClass_Teeter           lbl_803C5E0C        // 0x98580000
#define kClass_TriggerBox       lbl_803C5E1C        // 0x98600000
#define kClass_Nutcracker       lbl_803C5E4C        // 0x984A0000
#define kClass_Exploder         lbl_803C5E7C        // 0x984D0000
#define kClass_PowerCannon      lbl_803C5E9C        // 0x98498000

extern "C" {
extern TypeId lbl_803C5C5C[], lbl_803C5C7C[], lbl_803C5CBC[], lbl_803C5CCC[], lbl_803C5CDC[], lbl_803C5CEC[], lbl_803C5D0C[],
    lbl_803C5D3C[], lbl_803C5D6C[], lbl_803C5D7C[], lbl_803C5DAC[], lbl_803C5DBC[], lbl_803C5DCC[], lbl_803C5DDC[], lbl_803C5DEC[],
    lbl_803C5DFC[], lbl_803C5E0C[], lbl_803C5E1C[], lbl_803C5E2C[], lbl_803C5E4C[], lbl_803C5E6C[], lbl_803C5E7C[], lbl_803C5E9C[];
}

// Collision layers and actor categories, set by StaticInit__GameMgrAndLayers. A name holds the value of the flag; what is
// known about the users of a layer is in the comment.
#define kLayer80000000 lbl_80405BC0
#define kLayer40000000 lbl_80405BC4
#define kLayer08000000 lbl_80405BD0     // avatars
#define kLayer04000000 lbl_80405BD4     // set on some avatars
#define kLayer02000000 lbl_80405BD8     // no ground, the ground queries exclude it: avatars, fighters, pickups, missiles, ziplines
#define kLayer01000000 lbl_80405BDC     // movers, avatars, missiles
#define kLayer00800000 lbl_80405BE0
#define kLayer00200000 lbl_80405BE8     // ziplines
#define kLayer00000001 lbl_80405BF8     // missiles
#define kLayer00000002 lbl_80405BFC     // vehicles and mounts with a rider
#define kLayer00000004 lbl_80405C00     // devices, ziplines, pickups
#define kLayer00000008 lbl_80405C04     // exploders
#define kLayer00000010 lbl_80405C08
#define kLayer00000020 lbl_80405C0C     // pickups
#define kLayer00000040 lbl_80405C10
#define kLayer00000080 lbl_80405C14
#define kLayer00000200 lbl_80405C18
#define kLayer00000400 lbl_80405C1C     // pickups
#define kLayer00000800 lbl_80405C20     // enemies
#define kLayer00001000 lbl_80405C24
#define kLayer0A000000 lbl_80405C28     // kLayer08000000 | kLayer02000000

extern "C" {
extern Flags kLayerNone;
extern Flags kLayer80000000;
extern Flags kLayer40000000;
extern Flags kLayer20000000;            // collision queries, and actors that are always on stage
extern Flags kLayer10000000;            // every CActor
extern Flags kLayer08000000;
extern Flags kLayer04000000;
extern Flags kLayer02000000;
extern Flags kLayer01000000;
extern Flags kLayer00800000;
extern Flags kLayer00400000;
extern Flags kLayer00200000;
extern Flags kLayerAll;
extern Flags kLayer1FBFFFFF;            // all but 80000000, 40000000, 20000000 and 00400000
extern Flags kLayerC0000000;            // kLayer80000000 | kLayer40000000
extern Flags kLayer00000001;
extern Flags kLayer00000002;
extern Flags kLayer00000004;
extern Flags kLayer00000008;
extern Flags kLayer00000010;
extern Flags kLayer00000020;
extern Flags kLayer00000040;
extern Flags kLayer00000080;
extern Flags kLayer00000200;
extern Flags kLayer00000400;
extern Flags kLayer00000800;
extern Flags kLayer00001000;
extern Flags kLayer0A000000;
}

// Rectangle on the ground plane.
struct RectXZ {
    F32 minX, minZ, maxX, maxZ;

    bool Overlaps(const RectXZ* r) const { return maxX >= r->minX && minX <= r->maxX && minZ <= r->maxZ && maxZ >= r->minZ; }
};
SIZE_CHECK(RectXZ, 0x10);

// Bounds of an entity for the broad phase (descriptive name).
struct StageVolume {
    S32 kind;               // 0 rectangle, 1 segment, 2 box
    RectXZ rect;            // 0x04
    Vec3f start;            // 0x14, segment
    Vec3f delta;            // 0x20
    Vec3f lo, hi;           // 0x2C, box
};
SIZE_CHECK(StageVolume, 0x44);
OFFSET_CHECK(StageVolume, lo, 0x2C);

// Base of actors, collision queries and the static world. The type string is "StageEntity", the C is by analogy.
class CStageEntity {
public:
    TypeId type;
    Flags category;         // 0x10, the layers this entity is in (Actor__SetActorCategory)
    // Collides with an entity that has a layer of includeMask or lacks one of includeLacking, unless the entity has a
    // layer of excludeMask or lacks one of excludeLacking.
    Flags includeMask;      // 0x14
    Flags includeLacking;   // 0x18
    Flags excludeMask;      // 0x1C
    Flags excludeLacking;   // 0x20
    S32 selectShape;        // 0x24, not zero: StageEntity_v01 chooses the shape for each other entity
    GP(CActor) ignoreActor; // 0x28, no collision with this one
    GP(void) shape;         // 0x2C, the shape when selectShape is zero
    // vtable pointer at 0x30

    CStageEntity(const TypeId& id)
    {
        type = id;
        category = kLayerNone;
        includeMask = kLayerAll;
        includeLacking = kLayerNone;
        excludeMask = kLayerNone;
        excludeLacking = kLayerNone;
        selectShape = 1;
        ignoreActor = 0;
        shape = 0;
    }
    // The form of CActor, which copies the id word by word and clears the layers before it sets them.
    CStageEntity(const TypeId& id, S32 none)
    {
        type.value = id.value;
        type.mask = id.mask;
        type.childMask = id.childMask;
        type.childShift = id.childShift;
        category.v = none;
        includeMask.v = none;
        includeLacking.v = none;
        excludeMask.v = none;
        excludeLacking.v = none;
        category = kLayerNone;
        includeMask = kLayerAll;
        includeLacking = kLayerNone;
        excludeMask = kLayerNone;
        excludeLacking = kLayerNone;
        selectShape = 1;
        ignoreActor = 0;
        shape = 0;
    }
    virtual int StageEntity_v00(StageVolume* out);                      // slot 0, bounds; 0 if there are none
    virtual CollisionInterface* StageEntity_v01(CStageEntity* other);   // slot 1, shape tree against other; may be 0
    virtual int StageEntity_v02(Contact* contact);                      // slot 2, end of a test that v01 began
    virtual void StageEntity_v03(Contact* contact);                     // slot 3, debug display
    virtual const char* GetTypeName();                                  // slot 4
    virtual void StageEntity_v05(char* text);                           // slot 5, appends the instance name
};
SIZE_CHECK(CStageEntity, 0x34);
OFFSET_CHECK(CStageEntity, category, 0x10);
OFFSET_CHECK(CStageEntity, excludeMask, 0x1C);
OFFSET_CHECK(CStageEntity, shape, 0x2C);

// Node of the shape tree of an entity (descriptive name).
class CollisionInterface {
public:
    // vtable pointer at 0x00
    virtual void* CollisionInterface_v00();                             // slot 0, the shape
    virtual int CollisionInterface_v01(CollisionPair* pair);            // slot 1, not zero rejects the pair
    virtual void CollisionInterface_v02(int report, Touch* touch);      // slot 2, CollisionReport and the touch made, or 0
    virtual CollisionInterface* CollisionInterface_v03();               // slot 3, the next child
};
SIZE_CHECK(CollisionInterface, 0x4);

// Shape node that gives out the static boxes found for an entity (descriptive name).
class FoundBoxes : public CollisionInterface {
public:
    GP(MarkPool) pool;          // 0x04, memory for boxes
    GP(PooledArray<GP(StaticBox)>) boxes; // 0x08
    S32 current;                // 0x0C, -1 before the first box

    FoundBoxes() { boxes = 0; }
    void SetPool(MarkPool* p) { pool = p; }
    virtual void* CollisionInterface_v00();                             // slot 0, 0x8023554C: the current box
};
SIZE_CHECK(FoundBoxes, 0x10);

// The static scenery (type string "Static", the class name is descriptive). Its shapes are the static boxes near the entity
// that asks.
class CStageStatic : public CStageEntity, public CollisionInterface {
public:
    GP(U32) layers;             // 0x38, CCollisionMgr::layers
    // The words of a List<TerrainQuadtree>, which needs the complete type: one tree for each section of the level.
    struct PartList {
        GP(TerrainQuadtree) head;
        GP(TerrainQuadtree) tail;
        S32 owns;
        S32 count;
    } parts;                    // 0x3C
    FoundBoxes found;           // 0x4C

    CStageStatic(const TypeId& id) : CStageEntity(id) {}
    virtual CollisionInterface* StageEntity_v01(CStageEntity* other);
    virtual int StageEntity_v02(Contact* contact);
    virtual void StageEntity_v03(Contact* contact);
    virtual const char* GetTypeName();
    virtual void* CollisionInterface_v00();
    virtual CollisionInterface* CollisionInterface_v03();
};
SIZE_CHECK(CStageStatic, 0x5C);
OFFSET_CHECK(CStageStatic, layers, 0x38);
OFFSET_CHECK(CStageStatic, found, 0x4C);

// The terrain (type string "Terrain", the class name is descriptive). Its shape, a MeshShape, follows at 0x34; it is
// CCollisionMgr::terrainShape because game/collision.h needs this header.
class CStageTerrain : public CStageEntity {
public:
    CStageTerrain(const TypeId& id) : CStageEntity(id) {}
    virtual void StageEntity_v03(Contact* contact);
    virtual const char* GetTypeName();
};

#endif
