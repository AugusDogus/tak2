#ifndef GAME_AVATAR_TUNING_H
#define GAME_AVATAR_TUNING_H
// The settings of the avatar that all of its modes share.
#include "port/types.h"
#include "game/check.h"
#include "math/vec.h"
#include "game/functor.h"

class CAvatar;

// Room that the body needs around the position of the avatar.
struct AvatarBodyExtents {
    F32 halfWidth;
    F32 front;
    F32 back;                               // 0x08, negative
    F32 top;
    F32 bottom;                             // 0x10
};
SIZE_CHECK(AvatarBodyExtents, 0x14);

// Settings of the avatar and the size of its body (descriptive name). The names in capitals or with a prefix are those of
// the settings.
struct AvatarTuning {
    GP(char) fileName;                  // of the variable file
    S32 UseCollision;                   // 0x4
    AvatarBodyExtents minCollision;     // 0x8, MinCollisionHalfWidth, Front, Back, Top, Bottom
    AvatarBodyExtents minCollisionNow;  // 0x1C
    GP(AvatarBodyExtents) minExtents;   // 0x30, the smallest box in use
    AvatarBodyExtents collision;        // 0x34, CollisionHalfWidth, Front, Back, Top, Bottom
    AvatarBodyExtents collisionNow;     // 0x48
    AvatarBodyExtents collisionGoal;    // 0x5C, collisionNow moves toward it
    F32 collisionBlend;                 // 0x70, share of the way in one frame, 0 for none
    GP(AvatarBodyExtents) extents;      // 0x74, the box in use
    EventFunctor<AvatarTuning> updateCollision; // 0x78, for the scripts
    GP(CAvatar) avatar;                 // 0x88
    char CollisionSurface[20];          // 0x8C
    S32 collisionSurfaceId;             // 0xA0
    GP(S32) surfaceId;                  // 0xA4
    F32 Gravity;                        // 0xA8
    F32 Mass;                           // 0xAC
    F32 BlendRatio;                     // 0xB0
    F32 jujuJumpCost;                   // 0xB4
    F32 jujuDoubleJumpCost;             // 0xB8
    F32 jujuMidAirDashCost;             // 0xBC
    F32 jujuMoveCostPerSecond;          // 0xC0
    F32 jujuReplenishAmountPerSecond;   // 0xC4
    F32 jujuAnimalGuiseCost;            // 0xC8
    F32 jujuChargeThwarkSwingCost;      // 0xCC
    F32 jujuChargeThwarkThrowCost;      // 0xD0
    F32 jujuKungLaoCost;                // 0xD4
    F32 jujuBolaThrowCost;              // 0xD8
    F32 jujuRollUppercutCost;           // 0xDC
    F32 jujuJumpRollCost;               // 0xE0
    F32 jujuThwarkSwingCost;            // 0xE4
    F32 jujuLightningCost;              // 0xE8
    F32 jujuGroundPoundCost;            // 0xEC
    F32 SpiritJaguarAttackCost;         // 0xF0
    F32 SpiritPiranhaAttackCost;        // 0xF4
    F32 SpiritEagleAttackCost;          // 0xF8
    F32 SpiritDragonAttackCost;         // 0xFC

    AvatarTuning();                                     // 0x8011C8FC
    ~AvatarTuning();                                    // 0x8011C9EC
    void UpdateCollision(int thread) asm("UpdateCollision_8011D3C0");

    void MinBounds(Vec3f& lo, Vec3f& hi) const
    {
        lo.Set(-minExtents->halfWidth, minExtents->bottom, minExtents->back);
        hi.Set(minExtents->halfWidth, minExtents->top, minExtents->front);
    }
    void Bounds(Vec3f& lo, Vec3f& hi) const
    {
        lo.Set(-extents->halfWidth, extents->bottom, extents->back);
        hi.Set(extents->halfWidth, extents->top, extents->front);
    }
};
SIZE_CHECK(AvatarTuning, 0x100);

#endif
