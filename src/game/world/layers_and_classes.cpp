// The collision layers and the class ids of all collision objects and actors. All units use them. Only the unit has this file: the parts
// refer to retail's variables, which static_init.cpp fills.
#include "game/entity.h"
#include "game/events.h"

#ifdef WHOLE_UNIT
// 24 bytes that no code uses lie here in retail. Two points fit: their constructor leaves no code.
static Vec3f gUnusedPoint1;
static Vec3f gUnusedPoint2;

extern "C" {
Flags kLayerNone(0);
Flags kLayerTerrain(0x80000000);
Flags kLayerStaticBoxes(0x40000000);
Flags kLayerQueries(0x20000000);
Flags kLayerActors(0x10000000);
Flags kLayerAvatars(0x08000000);
Flags kLayer04000000(0x04000000);
Flags kLayer02000000(0x02000000);
Flags kLayer01000000(0x01000000);
Flags kLayer00800000(0x00800000);
Flags kLayer00400000(0x00400000);
Flags kLayer00200000(0x00200000);
Flags kLayerAll = ~kLayerNone;
Flags kLayer1FBFFFFF = ~(kLayerTerrain.Plus(kLayerStaticBoxes).Plus(kLayerQueries).Plus(kLayer00400000));
Flags kLayerWorld = kLayerTerrain.Plus(kLayerStaticBoxes);
Flags kLayer00000001(0x0001);
Flags kLayer00000002(0x0002);
Flags kLayer00000004(0x0004);
Flags kLayer00000008(0x0008);
Flags kLayer00000010(0x0010);
Flags kLayer00000020(0x0020);
Flags kLayer00000040(0x0040);
Flags kLayer00000080(0x0080);
Flags kLayer00000200(0x0200);
Flags kLayer00000400(0x0400);
Flags kLayer00000800(0x0800);
Flags kLayer00001000(0x1000);
Flags kLayer0A000000 = kLayerAvatars.Plus(kLayer02000000);
}

// The headers declare the ids as arrays, but the constructor of an array element takes the addresses in another order: the original
// had plain variables, constructed directly, and inline functions that return them, for which TypeId::Ref stands.
#define CLASS_ID(name) extern TypeId name##_ asm(#name); TypeId name##_

CLASS_ID(kClass_Root)(4);
CLASS_ID(kClass_Terrain)(kClass_Root->Ref(), 1);
CLASS_ID(kClass_Static)(kClass_Root->Ref(), 2);
CLASS_ID(kClass_Query)(kClass_Root->Ref(), 3, 6);
CLASS_ID(kClass_Actor)(kClass_Root->Ref(), 4, 1);
CLASS_ID(kClass_QueryLine)(kClass_Query->Ref(), 1);
CLASS_ID(kClass_QueryXZ)(kClass_Query->Ref(), 2);
CLASS_ID(kClass_QueryAabb)(kClass_Query->Ref(), 3);
CLASS_ID(kClass_QueryObb)(kClass_Query->Ref(), 4);
CLASS_ID(kClass_Query5)(kClass_Query->Ref(), 5);
CLASS_ID(kClass_QuerySphere)(kClass_Query->Ref(), 6);
CLASS_ID(kClass_Protagonist)(kClass_Actor->Ref(), 1, 3);
CLASS_ID(kClass_RigidBody)(kClass_Protagonist->Ref(), 1, 3);
CLASS_ID(kClass_Simple)(kClass_Protagonist->Ref(), 2, 8);
CLASS_ID(kClass_Floater)(kClass_Simple->Ref(), 1, 5);
CLASS_ID(kClass_Rope)(kClass_Simple->Ref(), 2);
CLASS_ID(kClass_Mover)(kClass_Floater->Ref(), 1, 5);
CLASS_ID(kClass_Avatar)(kClass_Protagonist->Ref(), 3);
CLASS_ID(kClass_ShatterPieces)(kClass_RigidBody->Ref(), 1);
CLASS_ID(kClass_Weapon)(kClass_RigidBody->Ref(), 2, 1);
CLASS_ID(kClass_Catapult)(kClass_RigidBody->Ref(), 3);
CLASS_ID(kClass_Missile)(kClass_Weapon->Ref(), 1);
CLASS_ID(kClass_Plant)(kClass_Simple->Ref(), 3);
CLASS_ID(kClass_SuspensionBridge)(kClass_Simple->Ref(), 4);
CLASS_ID(kClass_Trampoline)(kClass_Simple->Ref(), 5);
CLASS_ID(kClass_VolTrigger)(kClass_Simple->Ref(), 6);
CLASS_ID(kClass_Zipline)(kClass_Simple->Ref(), 8);
CLASS_ID(kClass_Device)(kClass_Floater->Ref(), 2);
CLASS_ID(kClass_Teeter)(kClass_Floater->Ref(), 3);
CLASS_ID(kClass_TriggerBox)(kClass_Floater->Ref(), 4);
CLASS_ID(kClass_Floater5)(kClass_Floater->Ref(), 5);
CLASS_ID(kClass_Fighter)(kClass_Mover->Ref(), 1, 2);
CLASS_ID(kClass_Nutcracker)(kClass_Mover->Ref(), 2);
CLASS_ID(kClass_Pickup)(kClass_Mover->Ref(), 3);
CLASS_ID(kClass_Mover4)(kClass_Mover->Ref(), 4);
CLASS_ID(kClass_Exploder)(kClass_Mover->Ref(), 5);
CLASS_ID(kClass_Enemy)(kClass_Fighter->Ref(), 1);
CLASS_ID(kClass_PowerCannon)(kClass_Fighter->Ref(), 2);

#undef CLASS_ID
#endif
