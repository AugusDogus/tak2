// Static objects of the game code: the game itself, the collision layers, the class ids and the tables of a few modules.
#define OWNS_8017FF88
#include "game/functions.h"
#include "game/array.h"
#include "game/avatar.h"
#include "game/engine.h"
#include "game/entity.h"
#include "game/events.h"
#include "game/flags.h"
#include "game/menu.h"
#include "game/world.h"

class CRiverRunWoody;
struct EnemyGroup;

extern "C" {
extern ControllerMap lbl_803C4CB4[4];                   // per controller
extern AvatarInventory lbl_803C57EC[2];                 // per player
extern Vec3f lbl_803C5EAC[4];                           // scale of the splash models
extern Array<GP(void)> lbl_803C605C;                    // not used elsewhere
extern Array<GP(EnemyGroup)> gEnemyGroups;              // all groups
extern Array<GP(CRiverRunWoody)> lbl_803C6098;          // all Woodies on the river
extern Vec3f lbl_803C63D0;                              // the hands on a zipline from the position of the avatar
extern Vec3f lbl_803C63DC;                              // eye of AvatarRoamFlea__Begin from the position of the avatar
extern Vec3f lbl_803C63E8;                              // the launched actor of AvatarRoamFlea__Think, likewise
extern Vec3f lbl_803C63F4;                              // scale of that actor
extern U32 lbl_80405C2C;                                // all of the next six
extern U32 lbl_8040516C, lbl_80405170, lbl_80405174, lbl_80405178, lbl_8040517C, lbl_80405180;     // result flags of AvatarTrickTracker__UpdateTricks
}

inline void* operator new(unsigned, void* p) { return p; }

// The two display types with the constructors that the header does not declare.
struct ClearedSpriteSet : HudSpriteSet {
    ClearedSpriteSet()
    {
        sprites[0] = 0;
        sprites[1] = 0;
        sprites[2] = 0;
        sprites[3] = 0;
        sprites[4] = 0;
        sprites[5] = 0;
    }
};
struct ClearedBar : HudBar {
    ClearedBar()
    {
        frame = 0;
        fill = 0;
    }
};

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
            HudSpriteSet* p = lbl_803BF7B8;
            int i = 1;
            do {
                new (p) ClearedSpriteSet;
                p++;
            } while (i-- != 0);
        }
        {
            HudBar* p = lbl_803BF7E8;
            int i = 1;
            do {
                new (p) ClearedBar;
                p++;
            } while (i-- != 0);
        }
        CGameMgr__ctor((char*)&gGameMgrStatic);
        {
            ControllerMap* p = lbl_803C4CB4;
            int i = 3;
            do {
                ControllerMap__ctor((char*)p);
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
            AvatarInventory* p = lbl_803C57EC;
            int i = 1;
            do {
                AvatarInventory__ctor((char*)p);
                p++;
            } while (i-- != 0);
        }

        kLayerNone.v = 0;
        kLayer80000000.v = 0x80000000;
        kLayer40000000.v = 0x40000000;
        kLayer20000000.v = 0x20000000;
        kLayer10000000.v = 0x10000000;
        kLayer08000000.v = 0x08000000;
        kLayer04000000.v = 0x04000000;
        kLayer02000000.v = 0x02000000;
        kLayer01000000.v = 0x01000000;
        kLayer00800000.v = 0x00800000;
        kLayer00400000.v = 0x00400000;
        kLayer00200000.v = 0x00200000;
        kLayerAll.v = SetComplement(kLayerAll, kLayerNone).v;
        kLayer1FBFFFFF.v = SetComplement(kLayer1FBFFFFF, kLayer80000000.Plus(kLayer40000000).Plus(kLayer20000000).Plus(kLayer00400000)).v;
        kLayerC0000000.v = SetUnion(kLayerC0000000, kLayer80000000, kLayer40000000).v;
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
        kLayer0A000000.v = SetUnion(kLayer0A000000, kLayer08000000, kLayer02000000).v;

        InitRootClass(kClass_Root[0], 4);
        InitClass(kClass_Root[0], kClass_Terrain[0], 1);
        InitClass(kClass_Root[0], kClass_40000000[0], 2);
        InitClass(kClass_Root[0], kClass_Query[0], 3, 6);
        InitClass(kClass_Root[0], kClass_Actor[0], 4, 1);
        InitClass(kClass_Query[0], kClass_64000000[0], 1);
        InitClass(kClass_Query[0], kClass_68000000[0], 2);
        InitClass(kClass_Query[0], kClass_QueryAabb[0], 3);
        InitClass(kClass_Query[0], kClass_QueryObb[0], 4);
        InitClass(kClass_Query[0], lbl_803C5CDC[0], 5);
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
        InitClass(kClass_Floater[0], lbl_803C5E2C[0], 5);
        InitClass(kClass_Mover[0], kClass_Fighter[0], 1, 2);
        InitClass(kClass_Mover[0], kClass_Nutcracker[0], 2);
        InitClass(kClass_Mover[0], kClass_Pickup[0], 3);
        InitClass(kClass_Mover[0], lbl_803C5E6C[0], 4);
        InitClass(kClass_Mover[0], kClass_Exploder[0], 5);
        InitClass(kClass_Fighter[0], kClass_Enemy[0], 1);
        InitClass(kClass_Fighter[0], kClass_PowerCannon[0], 2);

        {
            Vec3f* scale = lbl_803C5EAC;
            new (scale) Vec3f(2.0f, 3.0f, 2.0f);
            scale++;
            new (scale) Vec3f(1.7f, 2.2f, 1.7f);
            scale++;
            new (scale) Vec3f(1.0f, 1.0f, 1.0f);
            scale++;
            new (scale) Vec3f(1.0f, 1.0f, 1.0f);
        }
        new (&lbl_803C605C) Array<GP(void)>(8);
        new (&gEnemyGroups) Array<GP(EnemyGroup)>(32, 8);
        new (&lbl_803C6098) Array<GP(CRiverRunWoody)>(8);
        {
            // Forty objects with an empty constructor.
            int i = 39;
            do {
            } while (i-- != 0);
        }
        new (&lbl_803C63D0) Vec3f(0.0f, 0.75f, 0.0f);
        new (&lbl_803C63DC) Vec3f(-0.35f, 0.7f, 0.0f);
        new (&lbl_803C63E8) Vec3f(-0.35f, 0.7f, 0.25f);
        new (&lbl_803C63F4) Vec3f(0.2f, 0.2f, 0.2f);
        lbl_80405C2C = lbl_8040516C | lbl_80405170 | lbl_80405174 | lbl_80405178 | lbl_8040517C | lbl_80405180;
    } else {
        lbl_803C6098.~Array();
        gEnemyGroups.~Array();
        lbl_803C605C.~Array();
        if (lbl_803C57EC != 0) {
            AvatarInventory* p = lbl_803C57EC + 2;
            while (p != lbl_803C57EC) AvatarInventory__dtor((char*)--p, 0);
        }
        if (lbl_803C4CB4 != 0) {
            ControllerMap* p = lbl_803C4CB4 + 4;
            while (p != lbl_803C4CB4) --p;
        }
        CGameMgr__dtor((char*)&gGameMgrStatic, 2);
    }
}
