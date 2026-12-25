#ifndef GAME_TEETER_H
#define GAME_TEETER_H
// A seesaw.
#include "port/types.h"
#include "game/check.h"
#include "math/vec.h"
#include "game/floater.h"

// A seesaw that tilts under the weight of its riders. Original name; settings: teeter_info.
class CTeeter : public CFloater {
public:
    S32 seesaw;                     // 0x4EC, tilts about one axis only
    F32 unk_4F0;                    // 0x4F0, set to 0.5, never read
    F32 mass;                       // 0x4F4, moment of inertia of the empty board
    F32 minXAngle;                  // 0x4F8, radians
    F32 maxXAngle;                  // 0x4FC
    F32 minZAngle;                  // 0x500
    F32 maxZAngle;                  // 0x504
    F32 initXAngle;                 // 0x508
    F32 maxRotationSpeed;           // 0x50C
    F32 lastHeading;                // 0x510, heading that the plane was made for
    Vec3f normal;                   // 0x514, plane through the axis: the distance to it is the lever of a rider
    F32 offset;                     // 0x520
    GP(CActor) riders[5];           // 0x524
    S32 riderCount;                 // 0x538
    F32 angularAccelX;              // 0x53C, of the riders' weight, radians per second squared
    F32 lastSpeedX;                 // 0x540, angVel at the start of the step
    F32 angularAccelZ;              // 0x544, always 0
    F32 lastSpeedZ;                 // 0x548
    U32 creakTime;                  // 0x54C, milliseconds
    S32 swinging;                   // 0x550, the next stop thumps
    Vec3f lastAngles;               // 0x554
    S32 tiltSent;                   // 0x560, message 0x20138 went out

    CTeeter();                                                          // 0x800A5E60
    virtual const char* GetTypeName();                                  // slot 4, 0x800A7054
    virtual void HandleEvent(int id, void* data, CActor* sender);       // EventHandler slot 1, 0x800A7060
    virtual ~CTeeter();                                                 // slot 6, 0x80184200
    virtual void BeginStep();                               // slot 25, 0x800A621C
    virtual void Move(F32 dt);                               // slot 26, 0x800A6748
    virtual int Setup();                                           // slot 45, 0x800A5EC8
    virtual void ProtagonistOn(CActor* who);                            // slot 47, 0x800A63DC
    virtual void ProtagonistOff(CActor* who);                           // slot 49, 0x800A6678
};
SIZE_CHECK(CTeeter, 0x564);
OFFSET_CHECK(CTeeter, normal, 0x514);
OFFSET_CHECK(CTeeter, riders, 0x524);
OFFSET_CHECK(CTeeter, lastAngles, 0x554);
#ifdef UNIT_COPIES       // see game/unit.h
inline CTeeter::~CTeeter() {}
#endif

#endif
