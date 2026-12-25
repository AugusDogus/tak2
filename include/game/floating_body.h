#ifndef GAME_FLOATING_BODY_H
#define GAME_FLOATING_BODY_H

#include "port/types.h"
#include "game/check.h"
#include "math/vec.h"
#include "math/mtx.h"
#include "game/query.h"

class CActor;
class CStageEntity;
struct AvatarFloatTuning;
struct Contact;

// Moves an actor over a river surface: buoyancy, current and collisions. Descriptive name; AvatarModeFloat has one at 0x8.
// The vtable pointer is at 0x120.
class FloatingBody {
public:
    GP(AvatarFloatTuning) tuning;
    RayHit surfaceHit;              // 0x004, the last probe of the surface
    F32 surfaceHitTime;             // 0x048
    F32 airTime;                    // 0x04C
    S32 hovering;                   // 0x050, on juju: collision layer 3 is part of the surface too
    S32 noSurface;                  // 0x054, does not look for the surface any more
    F32 lastSubmersion;             // 0x058
    Vec3f position;                 // 0x05C
    Vec3f velocity;                 // 0x068
    Mtx44 matrix;                   // 0x074
    F32 weight;                     // 0x0B4
    F32 submersion;                 // 0x0B8
    S32 inWater;                    // 0x0BC
    S32 riding;                     // 0x0C0
    Mtx44 surface;                  // 0x0C4, frame of the surface; its axes lie in the first three rows
    Vec3f torque;                   // 0x104
    Vec3f force;                    // 0x110
    GP(CActor) actor;               // 0x11C

    FloatingBody(CActor* actor, AvatarFloatTuning* tuning);                   // 0x800DA920
    virtual void Start();                                               // slot 0, 0x800DB0E0
    virtual void Step(float dt);                                        // slot 1, 0x800DB1B8
    virtual int Touch(CStageEntity* other, Contact* contact, int skip); // slot 2, 0x800DD73C
};
SIZE_CHECK(FloatingBody, 0x124);
OFFSET_CHECK(FloatingBody, position, 0x5C);
OFFSET_CHECK(FloatingBody, submersion, 0xB8);
OFFSET_CHECK(FloatingBody, surface, 0xC4);
OFFSET_CHECK(FloatingBody, actor, 0x11C);

#endif
