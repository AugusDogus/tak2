#ifndef GAME_AVATAR_WEAPONS_H
#define GAME_AVATAR_WEAPONS_H
// What the avatar fights with.
#include "port/types.h"
#include "game/check.h"
#include "math/vec.h"
#include "game/functor.h"
#include "game/ring.h"
#include "game/weapons.h"

class CActor;
class CAvatar;

// The weapons of the avatar and the shot that is prepared (descriptive name). The handlers are registered with the scripts.
struct AvatarWeapons {
    EventFunctor<AvatarWeapons> onNewWeapon;
    EventFunctor<AvatarWeapons> onWeaponHide; // 0x10
    EventFunctor<AvatarWeapons> onWeaponShow; // 0x20
    EventFunctor<AvatarWeapons> onWeaponLaunch; // 0x30
    EventFunctor<AvatarWeapons> onWeaponEnableCollision; // 0x40
    WeaponInventory inventory;          // 0x50
    char unk_200[0x1A4];
    S32 hand;                           // 0x3A4, Avatar__WeaponHand
    Vec3f shotDirection;                // 0x3A8, Avatar__SetWeaponShotDirToBone
    F32 scale;                          // 0x3B4
    S32 hit;                            // 0x3B8, result of the last test of the weapon
    S32 hitsEnabled;                    // 0x3BC, always 1
    S32 launch;                         // 0x3C0, launch in this frame
    S32 hasTarget;                      // 0x3C4
    Vec3f target;                       // 0x3C8, Avatar__LaunchWeaponAtTarget
    S32 collisionEnabled;               // 0x3D4
    RingRef<CActor> hitActors;          // 0x3D8, hit by the current swing
    GP(CAvatar) avatar;                 // 0x3E0

    AvatarWeapons(CAvatar* avatar);                     // 0x8011D7C0
#ifndef WHOLE_UNIT       // there the compiler makes it
    ~AvatarWeapons();                                   // 0x80182AD8
#endif
    void NewWeapon() asm("NewWeapon");
    void WeaponHide() asm("WeaponHide");
    void WeaponShow() asm("WeaponShow");
    void WeaponLaunch() asm("WeaponLaunch");
    void WeaponEnableCollision() asm("WeaponEnableCollision");
};
SIZE_CHECK(AvatarWeapons, 0x3E4);
OFFSET_CHECK(AvatarWeapons, hand, 0x3A4);

#endif
