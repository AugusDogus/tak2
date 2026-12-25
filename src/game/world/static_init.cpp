// Static objects of the game code: the game itself, the collision layers, the class ids and the tables of a few modules. In the unit the
// compiler writes this function from their definitions.
#ifndef WHOLE_UNIT
#include "game/functions.h"
#include "game/array.h"
#include "game/avatar.h"
#include "game/engine.h"
#include "game/entity.h"
#include "game/events.h"
#include "game/flags.h"
#include "game/menu.h"
#include "game/world.h"
#include "game/inline/placement_new.h"

class CRiverRunWoody;
class CSuspensionBridge;
struct EnemyGroup;

extern "C" {
extern ControllerMap gControllerMaps[4];                   // per controller
extern AvatarInventory gAvatarInventories[2];                 // per player
extern Vec3f gSplashScales[36];                           // scale of the splash models
extern Array<GP(CSuspensionBridge)> gSuspensionBridges;    // not used elsewhere
extern Array<GP(EnemyGroup)> gEnemyGroups;              // all groups
extern Array<GP(CRiverRunWoody)> gRiverRunWoodies;          // all Woodies on the river
extern Vec3f gZiplineHandOffset;                              // the hands on a zipline from the position of the avatar
extern Vec3f kFleaAimEye;                              // eye of AvatarRoamFlea__Begin from the position of the avatar
extern Vec3f kFleaStart;                              // the launched actor of AvatarRoamFlea__Think, likewise
extern Vec3f kFleaScale;                              // scale of that actor
extern U32 gTrickResultMask;                                // all of the next six
extern U32 kTrickRollLeft, kTrickSpinLeft, kTrickFlipLeft, kTrickRollRight, kTrickSpinRight, kTrickFlipRight;     // result flags of AvatarTrickTracker__UpdateTricks
}

// The next two return the set, and the caller stores it once more: the code needs this form.
static inline Flags& SetUnion(Flags& set, const Flags& a, const Flags& b)
{
    Flags r(a);
    r.v |= b.v;
    set.v = r.v;
    return set;
}
static inline Flags& SetComplement(Flags& set, const Flags& a)
{
    Flags r(~a.v);
    set.v = r.v;
    return set;
}

// Bits needed for the numbers 0 to last.
static inline U32 BitsFor(int last)
{
    U32 bits = 0;
    for (int n = last; n > 0; n >>= 1) bits++;
    return bits;
}
static inline U32 LowMask(U32 bits)
{
    U32 mask = 0;
    for (U32 i = 0; i < bits; i++) mask = (mask << 1) | 1;
    return mask;
}

// Class ids are bit fields from the top down: a class hands out the bits below its own to its subclasses 1 to last.
static inline void InitRootClass(TypeId& id, int last)
{
    U32 bits = BitsFor(last);
    id.childShift = 32 - bits;
    id.value = 0;
    id.mask = 0;
    id.childMask = LowMask(bits) << id.childShift;
}
static inline void InitClass(const TypeId& parent, TypeId& id, int number, int last = 0)
{
    U32 bits = BitsFor(last);
    id.value = parent.value | (number << parent.childShift);
    id.mask = parent.mask | parent.childMask;
    id.childShift = parent.childShift - bits;
    id.childMask = LowMask(bits) << id.childShift;
}

// Constructs (init 1) or destroys (init 0) the objects. The compiler made this function from their definitions.
extern "C" void StaticInit__GameMgrAndLayers(int init, int priority)
{
    if (priority != 0xFFFF) return;
    if (init) {
        {
            HudSpriteSet* p = gBoardMeters;
            int i = 1;
            do {
                new (p) HudSpriteSet;
                p++;
            } while (i-- != 0);
        }
        {
            HudBar* p = gCatapultBars;
            int i = 1;
            do {
                new (p) HudBar;
                p++;
            } while (i-- != 0);
        }
        CGameMgr__ctor(&gGameMgrStatic);
        {
            ControllerMap* p = gControllerMaps;
            int i = 3;
            do {
                new (p) ControllerMap;
                p++;
            } while (i-- != 0);
        }
        {
            // Four objects with an empty constructor.
            int i = 3;
            do {
            } while (i-- != 0);
        }
        {
            AvatarInventory* p = gAvatarInventories;
            int i = 1;
            do {
                AvatarInventory__ctor(p);
                p++;
            } while (i-- != 0);
        }

        kLayerNone.v = 0;
        kLayerTerrain.v = 0x80000000;
        kLayerStaticBoxes.v = 0x40000000;
        kLayerQueries.v = 0x20000000;
        kLayerActors.v = 0x10000000;
        kLayerAvatars.v = 0x08000000;
        kLayer04000000.v = 0x04000000;
        kLayer02000000.v = 0x02000000;
        kLayer01000000.v = 0x01000000;
        kLayer00800000.v = 0x00800000;
        kLayer00400000.v = 0x00400000;
        kLayer00200000.v = 0x00200000;
        kLayerAll.v = SetComplement(kLayerAll, kLayerNone).v;
        kLayer1FBFFFFF.v = SetComplement(kLayer1FBFFFFF, kLayerTerrain.Plus(kLayerStaticBoxes).Plus(kLayerQueries).Plus(kLayer00400000)).v;
        kLayerWorld.v = SetUnion(kLayerWorld, kLayerTerrain, kLayerStaticBoxes).v;
        kLayer00000001.v = 0x0001;
        kLayer00000002.v = 0x0002;
        kLayer00000004.v = 0x0004;
        kLayer00000008.v = 0x0008;
        kLayer00000010.v = 0x0010;
        kLayer00000020.v = 0x0020;
        kLayer00000040.v = 0x0040;
        kLayer00000080.v = 0x0080;
        kLayer00000200.v = 0x0200;
        kLayer00000400.v = 0x0400;
        kLayer00000800.v = 0x0800;
        kLayer00001000.v = 0x1000;
        kLayer0A000000.v = SetUnion(kLayer0A000000, kLayerAvatars, kLayer02000000).v;

        InitRootClass(kClass_Root[0], 4);
        InitClass(kClass_Root[0], kClass_Terrain[0], 1);
        InitClass(kClass_Root[0], kClass_Static[0], 2);
        InitClass(kClass_Root[0], kClass_Query[0], 3, 6);
        InitClass(kClass_Root[0], kClass_Actor[0], 4, 1);
        InitClass(kClass_Query[0], kClass_QueryLine[0], 1);
        InitClass(kClass_Query[0], kClass_QueryXZ[0], 2);
        InitClass(kClass_Query[0], kClass_QueryAabb[0], 3);
        InitClass(kClass_Query[0], kClass_QueryObb[0], 4);
        InitClass(kClass_Query[0], kClass_Query5[0], 5);
        InitClass(kClass_Query[0], kClass_QuerySphere[0], 6);
        InitClass(kClass_Actor[0], kClass_Protagonist[0], 1, 3);
        InitClass(kClass_Protagonist[0], kClass_RigidBody[0], 1, 3);
        InitClass(kClass_Protagonist[0], kClass_Simple[0], 2, 8);
        InitClass(kClass_Simple[0], kClass_Floater[0], 1, 5);
        InitClass(kClass_Simple[0], kClass_Rope[0], 2);
        InitClass(kClass_Floater[0], kClass_Mover[0], 1, 5);
        InitClass(kClass_Protagonist[0], kClass_Avatar[0], 3);
        InitClass(kClass_RigidBody[0], kClass_ShatterPieces[0], 1);
        InitClass(kClass_RigidBody[0], kClass_Weapon[0], 2, 1);
        InitClass(kClass_RigidBody[0], kClass_Catapult[0], 3);
        InitClass(kClass_Weapon[0], kClass_Missile[0], 1);
        InitClass(kClass_Simple[0], kClass_Plant[0], 3);
        InitClass(kClass_Simple[0], kClass_SuspensionBridge[0], 4);
        InitClass(kClass_Simple[0], kClass_Trampoline[0], 5);
        InitClass(kClass_Simple[0], kClass_VolTrigger[0], 6);
        InitClass(kClass_Simple[0], kClass_Zipline[0], 8);
        InitClass(kClass_Floater[0], kClass_Device[0], 2);
        InitClass(kClass_Floater[0], kClass_Teeter[0], 3);
        InitClass(kClass_Floater[0], kClass_TriggerBox[0], 4);
        InitClass(kClass_Floater[0], kClass_Floater5[0], 5);
        InitClass(kClass_Mover[0], kClass_Fighter[0], 1, 2);
        InitClass(kClass_Mover[0], kClass_Nutcracker[0], 2);
        InitClass(kClass_Mover[0], kClass_Pickup[0], 3);
        InitClass(kClass_Mover[0], kClass_Mover4[0], 4);
        InitClass(kClass_Mover[0], kClass_Exploder[0], 5);
        InitClass(kClass_Fighter[0], kClass_Enemy[0], 1);
        InitClass(kClass_Fighter[0], kClass_PowerCannon[0], 2);

        {
            Vec3f* scale = gSplashScales;
            new (scale) Vec3f(2.0f, 3.0f, 2.0f);
            scale++;
            new (scale) Vec3f(1.7f, 2.2f, 1.7f);
            scale++;
            new (scale) Vec3f(1.0f, 1.0f, 1.0f);
            scale++;
            new (scale) Vec3f(1.0f, 1.0f, 1.0f);
        }
        new (&gSuspensionBridges) Array<GP(CSuspensionBridge)>(8);
        new (&gEnemyGroups) Array<GP(EnemyGroup)>(32, 8);
        new (&gRiverRunWoodies) Array<GP(CRiverRunWoody)>(8);
        {
            // Forty objects with an empty constructor.
            int i = 39;
            do {
            } while (i-- != 0);
        }
        new (&gZiplineHandOffset) Vec3f(0.0f, 0.75f, 0.0f);
        new (&kFleaAimEye) Vec3f(-0.35f, 0.7f, 0.0f);
        new (&kFleaStart) Vec3f(-0.35f, 0.7f, 0.25f);
        new (&kFleaScale) Vec3f(0.2f, 0.2f, 0.2f);
        gTrickResultMask = kTrickRollLeft | kTrickSpinLeft | kTrickFlipLeft | kTrickRollRight | kTrickSpinRight | kTrickFlipRight;
    } else {
        gRiverRunWoodies.~Array();
        gEnemyGroups.~Array();
        gSuspensionBridges.~Array();
        if (gAvatarInventories != 0) {
            AvatarInventory* p = gAvatarInventories + 2;
            while (p != gAvatarInventories) AvatarInventory__dtor(--p, 0);
        }
        if (gControllerMaps != 0) {
            ControllerMap* p = gControllerMaps + 4;
            while (p != gControllerMaps) --p;
        }
        CGameMgr__dtor(&gGameMgrStatic, 2);
    }
}
#endif
