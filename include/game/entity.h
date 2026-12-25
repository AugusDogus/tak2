#ifndef GAME_ENTITY_H
#define GAME_ENTITY_H
// Things on the stage that take part in collision: the base class, its class ids, the collision layers, the static world.
#include "port/types.h"
#include "math/geom.h"
#include "game/check.h"
#include "game/events.h"
#include "game/flags.h"

class CActor;
class CollisionInterface;
struct CollisionPair;
struct Contact;             // two entities that touch (game/collision.h)
struct MarkPool;
struct StaticBox;
struct Touch;
template <class E> struct PooledArray;

// The class ids whose symbols have no name yet (kClass_Simple and the other named ones are in game/events.h).
#define kClass_Terrain          kClass_Terrain        // 0x20000000, the class of CStageTerrain
#define kClass_Query            kClass_Query        // 0x60000000, parent of the collision queries
#define kClass_QueryAabb        kClass_QueryAabb        // 0x6C000000
#define kClass_QueryObb         kClass_QueryObb        // 0x70000000
#define kClass_QuerySphere      kClass_QuerySphere        // 0x78000000
#define kClass_RigidBody        kClass_RigidBody        // 0x94000000
#define kClass_ShatterPieces    kClass_ShatterPieces        // 0x95000000
#define kClass_Weapon           kClass_Weapon        // 0x96000000, parent of kClass_Missile
#define kClass_Rope             kClass_Rope        // 0x98800000
#define kClass_Plant            kClass_Plant        // 0x98C00000
#define kClass_SuspensionBridge kClass_SuspensionBridge        // 0x99000000
#define kClass_Trampoline       kClass_Trampoline        // 0x99400000
#define kClass_VolTrigger       kClass_VolTrigger        // 0x99800000
#define kClass_Zipline          kClass_Zipline        // 0x9A000000
#define kClass_Device           kClass_Device        // 0x98500000
#define kClass_Teeter           kClass_Teeter        // 0x98580000
#define kClass_TriggerBox       kClass_TriggerBox        // 0x98600000
#define kClass_Nutcracker       kClass_Nutcracker        // 0x984A0000
#define kClass_Exploder         kClass_Exploder        // 0x984D0000
#define kClass_PowerCannon      kClass_PowerCannon        // 0x98498000

extern "C" {
extern TypeId kClass_Terrain[], kClass_Query[], kClass_QueryAabb[], kClass_QueryObb[], lbl_803C5CDC[], kClass_QuerySphere[], kClass_RigidBody[],
    kClass_Rope[], kClass_ShatterPieces[], kClass_Weapon[], kClass_Plant[], kClass_SuspensionBridge[], kClass_Trampoline[], kClass_VolTrigger[], kClass_Zipline[],
    kClass_Device[], kClass_Teeter[], kClass_TriggerBox[], lbl_803C5E2C[], kClass_Nutcracker[], lbl_803C5E6C[], kClass_Exploder[], kClass_PowerCannon[];
}

// Collision layers and actor categories, set by StaticInit__GameMgrAndLayers. A name holds the value of the flag; what is
// known about the users of a layer is in the comment.
#define kLayerTerrain kLayerTerrain
#define kLayerStaticBoxes kLayerStaticBoxes
#define kLayerAvatars kLayerAvatars     // avatars
#define kLayer04000000 kLayer04000000     // set on some avatars
#define kLayer02000000 kLayer02000000     // no ground, the ground queries exclude it: avatars, fighters, pickups, missiles, ziplines
#define kLayer01000000 kLayer01000000     // movers, avatars, missiles
#define kLayer00800000 kLayer00800000
#define kLayer00200000 kLayer00200000     // ziplines
#define kLayer00000001 kLayer00000001     // missiles
#define kLayer00000002 kLayer00000002     // vehicles and mounts with a rider
#define kLayer00000004 kLayer00000004     // devices, ziplines, pickups
#define kLayer00000008 kLayer00000008     // exploders
#define kLayer00000010 kLayer00000010
#define kLayer00000020 kLayer00000020     // pickups
#define kLayer00000040 kLayer00000040
#define kLayer00000080 kLayer00000080
#define kLayer00000200 kLayer00000200
#define kLayer00000400 kLayer00000400     // pickups
#define kLayer00000800 kLayer00000800     // enemies
#define kLayer00001000 kLayer00001000
#define kLayer0A000000 kLayer0A000000     // kLayerAvatars | kLayer02000000

extern "C" {
extern Flags kLayerNone;
extern Flags kLayerTerrain;
extern Flags kLayerStaticBoxes;
extern Flags kLayerQueries;            // collision queries, and actors that are always on stage
extern Flags kLayerActors;            // every CActor
extern Flags kLayerAvatars;
extern Flags kLayer04000000;
extern Flags kLayer02000000;
extern Flags kLayer01000000;
extern Flags kLayer00800000;
extern Flags kLayer00400000;
extern Flags kLayer00200000;
extern Flags kLayerAll;
extern Flags kLayer1FBFFFFF;            // all but 80000000, 40000000, 20000000 and 00400000
extern Flags kLayerWorld;            // kLayerTerrain | kLayerStaticBoxes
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

// Bounds of an entity for the broad phase (descriptive name).
struct StageVolume {
    enum Kind { kRect = 0, kSegment = 1, kBox = 2 };

    S32 kind;               // which of the members below holds the bounds
    RectXZ rect;            // 0x04
    Vec3f start;            // 0x14, segment
    Vec3f delta;            // 0x20
    Aabb box;               // 0x2C
};
SIZE_CHECK(StageVolume, 0x44);
OFFSET_CHECK(StageVolume, start, 0x14);
OFFSET_CHECK(StageVolume, box, 0x2C);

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
    S32 selectShape;        // 0x24, not zero: GetCollisionInterface chooses the shape for each other entity
    GP(CActor) ignoreActor; // 0x28, no collision with this one
    GP(void) shape;         // 0x2C, the shape when selectShape is zero
    // vtable pointer at 0x30

    CStageEntity(const TypeId& id)
    {
        type.value = id.value;
        type.mask = id.mask;
        type.childMask = id.childMask;
        type.childShift = id.childShift;
        category.Clear();
        includeMask.Clear();
        includeLacking.Clear();
        excludeMask.Clear();
        excludeLacking.Clear();
        category = kLayerNone;
        includeMask = kLayerAll;
        includeLacking = kLayerNone;
        excludeMask = kLayerNone;
        excludeLacking = kLayerNone;
        selectShape = 1;
        ignoreActor = 0;
        shape = 0;
    }
    // Without clearing the layers first, which LensFlare::Draw needs. The second argument only selects this constructor.
    CStageEntity(const TypeId& id, int)
    {
        type.value = id.value;
        type.mask = id.mask;
        type.childMask = id.childMask;
        type.childShift = id.childShift;
        category = kLayerNone;
        includeMask = kLayerAll;
        includeLacking = kLayerNone;
        excludeMask = kLayerNone;
        excludeLacking = kLayerNone;
        selectShape = 1;
        ignoreActor = 0;
        shape = 0;
    }
    virtual int GetStageVolume(StageVolume* out);                      // slot 0, bounds; 0 if there are none
    virtual CollisionInterface* GetCollisionInterface(CStageEntity* other);   // slot 1, shape tree against other; may be 0
    virtual int EndCollision(Contact* contact);                      // slot 2, end of a test that v01 began
    virtual void DebugDraw(Contact* contact);                     // slot 3, debug display
    virtual const char* GetTypeName();                                  // slot 4
    virtual void AppendInstanceName(char* text);                           // slot 5, appends the instance name
};
SIZE_CHECK(CStageEntity, 0x34);
OFFSET_CHECK(CStageEntity, category, 0x10);
OFFSET_CHECK(CStageEntity, excludeMask, 0x1C);
OFFSET_CHECK(CStageEntity, shape, 0x2C);

// Node of the shape tree of an entity (descriptive name).
class CollisionInterface {
public:
    // vtable pointer at 0x00
    virtual void* GetCollisionShape() { return 0; }                  // slot 0, the shape
    virtual int RejectsPair(CollisionPair* pair) { return 0; }          // slot 1, not zero rejects the pair
    virtual void ReportCollision(int report, Touch* touch) {}      // slot 2, CollisionReport and the touch made, or 0
    virtual CollisionInterface* NextChild() { return 0; }               // slot 3, the next child
};
SIZE_CHECK(CollisionInterface, 0x4);

#endif
