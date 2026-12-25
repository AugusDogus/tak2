#ifndef GAME_POWER_CANNON_H
#define GAME_POWER_CANNON_H
// The cannon that an avatar gets into.
#include "port/types.h"
#include "game/check.h"
#include "math/vec.h"
#include "game/fighter.h"

class CAvatar;

// The cannon that an avatar gets into. Descriptive name (the type table calls it "powercannon").
class CPowerCannon : public CFighter {
public:
    S32 nextFuse;                   // 0x7C8
    Vec3f unk_7CC[4];
    Vec3f mountPosition;            // 0x7FC, seat of the rider in the frame of the cannon
    Mtx33 mountRotation;            // 0x808
    GP(ControllerMap) aimPad;       // 0x82C, of the gunner
    Vec3f moveVelocity;             // 0x830, given to the gunner, who faces that way; always zero
    Vec3f gunnerVelocity;           // 0x83C, given to the gunner in each frame; nothing sets it
    Vec3f startPosition;            // 0x848
    Vec3f aimAngles;                // 0x854, pitch, heading, roll
    S32 cannonActive;               // 0x860, set by Planetarium__SetCannonActive: it can be entered and aimed
    S32 unk_864;                    // 0x864, set to 0, never read; so are unk_86C, unk_880 to unk_888 and unk_8A8
    S32 gunnerLeft;                 // 0x868, 1 once the gunner got out, 0 when one gets in; nothing reads it
    S32 unk_86C;
    S32 mountSet;                   // 0x870, mountPosition is valid
    F32 turnInput;                  // 0x874
    F32 tiltInput;                  // 0x878
    F32 lastHeading;                // 0x87C, radians, but the state of the gunner takes it for degrees, except when it gets out
    F32 unk_880;
    F32 unk_884;
    F32 unk_888;
    S32 large;                      // 0x88C
    S32 occupied;                   // 0x890
    S32 resetting;                  // 0x894
    F32 resetTime;                  // 0x898
    F32 turnRange;                  // 0x89C, degrees, 360: no limit
    F32 startHeading;               // 0x8A0
    S32 unk_8A4;
    S32 unk_8A8;
    S32 turnSound;                  // 0x8AC, handle
    S32 firing;                     // 0x8B0
    S32 shotWeapon;                 // 0x8B4, weapon type of the shot, -1: none yet
    F32 cooldown;                   // 0x8B8
    S32 unk_8BC;
    GP(CAvatar) gunner;             // 0x8C0
    GP(CActor) fuses[3];            // 0x8C4, the last three of Planetarium__GunkFuseRegisterHit; get event 0x200F1 when they are replaced

    CPowerCannon();                                                     // 0x800DDDD4
    virtual ~CPowerCannon();                                            // slot 6, 0x800DDE48
    virtual void UpdateModel();                                           // slot 12, 0x800DE228
    virtual void PreUpdate();                                           // slot 14, 0x800DE248
    virtual void PostUpdate();                                           // slot 16, 0x800DEBF0
    virtual int GetSaveSize();                                            // slot 22, 0x800DF18C
    virtual int SaveRestore(void* record, int save);                      // slot 23, 0x800DF1C8
    virtual int Setup();                                           // slot 45, 0x800DDECC
    virtual void GetSeatPosition(Vec3f* out);                                 // slot 59, 0x800DEC10
    virtual void GetSeatRotation(Mtx33* out);                                 // slot 60, 0x800DEE38
    virtual void HandleEvent(int id, void* data, CActor* sender);       // EventHandler slot 1, 0x800DE0C4
};
SIZE_CHECK(CPowerCannon, 0x8D0);
OFFSET_CHECK(CPowerCannon, mountPosition, 0x7FC);
OFFSET_CHECK(CPowerCannon, aimAngles, 0x854);
OFFSET_CHECK(CPowerCannon, large, 0x88C);
OFFSET_CHECK(CPowerCannon, fuses, 0x8C4);

#endif
