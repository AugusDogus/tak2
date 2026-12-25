#ifndef GAME_NUTCRACKER_H
#define GAME_NUTCRACKER_H
// The throne that an avatar rides down a path.
#include "port/types.h"
#include "game/check.h"
#include "math/vec.h"
#include "game/floater.h"

class CAvatar;

// A throne that an avatar rides down a path. Descriptive name (the type table calls it "nutcracker").
class CNutcracker : public CMover {
public:
    Vec3f unk_5CC[4];
    Vec3f mountPosition;            // 0x5FC, seat of the rider in the frame of the throne
    Mtx33 mountRotation;            // 0x608
    GP(ControllerMap) ridePad;      // 0x62C, of the rider
    Vec3f moveVelocity;             // 0x630, given to the rider, who faces that way; always zero
    Vec3f riderVelocity;            // 0x63C, given to the rider in each frame; nothing sets it
    Vec3f startPosition;            // 0x648
    S32 ridden;                     // 0x654
    S32 unk_658;                    // 0x658, set to 0, never read; so are unk_660, unk_670, unk_678, unk_6A8 and unk_6DC
    S32 unk_65C;
    S32 unk_660;
    char unk_664[8];
    F32 startHeading;               // 0x66C, radians, but the state of the rider takes it for degrees
    F32 unk_670;
    F32 unk_674;
    F32 unk_678;
    S32 resetting;                  // 0x67C
    F32 resetTime;                  // 0x680
    F32 lastSpeed;                  // 0x684
    F32 leanBack;                   // 0x688, 0.1 to 1 by the stick, forward to back, middle 0.5: pose of the rider
    F32 lean;                       // 0x68C, 0 to 1 by the sideways motion, middle 0.5: pose of the rider
    S32 throwsRider;                // 0x690, set: the rider is thrown off to the side at the end; nothing sets it
    F32 rideSpeed;                  // 0x694
    F32 rideDistance;               // 0x698, PathFollower::distance in this frame
    GP(Path) guidePath;             // 0x69C, runs above its own path: the top of the throne points to it
    F32 guideRatio;                 // 0x6A0, length of guidePath by that of its own path
    S32 released;                   // 0x6A4, the rider pressed the button
    F32 unk_6A8;
    char unk_6AC[8];
    F32 speedChange;                // 0x6B4, by the stick, for one step
    F32 startSpeed;                 // 0x6B8
    F32 uphillGain;                 // 0x6BC
    F32 downhillGain;               // 0x6C0
    F32 speedKept;                  // 0x6C4
    F32 unk_6C8;                    // 0x6C8, set to 0.6, never read
    F32 minSpeed;                   // 0x6CC
    F32 maxSpeed;                   // 0x6D0
    F32 brakeGain;                  // 0x6D4
    F32 accelerationGain;           // 0x6D8
    F32 unk_6DC;
    Mtx33 startRotation;            // 0x6E0
    U32 emitter;                    // 0x704, id of an Emitter
    char unk_708[0xC];

    CNutcracker();                                                      // 0x800F3330
    virtual int Setup();                                           // slot 45, 0x800F33A4
    virtual void HandleEvent(int id, void* data, CActor* sender);       // EventHandler slot 1, 0x800F3764
    virtual ~CNutcracker();                                             // slot 6, 0x80182984
    virtual void PreUpdate();                                           // slot 14, 0x800F3940
    virtual void PostUpdate();                                           // slot 16, 0x800F3E38
    virtual void GetSeatPosition(Vec3f* out);                                 // slot 59, 0x800F3E90
    virtual void GetSeatRotation(Mtx33* out);                                 // slot 60, 0x800F3F48
    virtual int ReturnsFive();                                          // slot 65, 0x801829D8, nothing calls it
};
SIZE_CHECK(CNutcracker, 0x714);
OFFSET_CHECK(CNutcracker, mountRotation, 0x608);
OFFSET_CHECK(CNutcracker, startPosition, 0x648);
OFFSET_CHECK(CNutcracker, rideSpeed, 0x694);
OFFSET_CHECK(CNutcracker, startRotation, 0x6E0);
#ifdef UNIT_COPIES       // see game/unit.h
inline CNutcracker::~CNutcracker() {}
inline int CNutcracker::ReturnsFive() { return 5; }
#endif

#endif
