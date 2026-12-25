#ifndef GAME_BEE_SWARM_H
#define GAME_BEE_SWARM_H
// A swarm of bees.
#include "port/types.h"
#include "game/check.h"
#include "math/vec.h"
#include "game/array.h"
#include "game/floater.h"

// One bee of a swarm: a particle that follows a point near the swarm.
struct SwarmBee {
    U32 particle;                   // id of a Particle
    Vec3f position;                 // 0x04
    Vec3f goal;                     // 0x10
    Vec3f velocity;                 // 0x1C
    F32 speed;                      // 0x28, the start value of the particle
    F32 leash;                      // 0x2C, the longest step in one frame
};
SIZE_CHECK(SwarmBee, 0x30);

// A swarm of bees. Descriptive name (the type table calls it "bees").
class CBeeSwarm : public CMover {
public:
    Array<SwarmBee> bees;           // 0x5CC
    S32 maxBees;                    // 0x5E4
    F32 radius;                     // 0x5E8
    Vec3f lastPosition;             // 0x5EC
    Vec3f startPosition;            // 0x5F8, new bees appear here
    S32 gone;                       // 0x604
    S32 leaving;                    // 0x608
    S32 arriving;                   // 0x60C

    CBeeSwarm();                                                        // 0x800B162C
    virtual ~CBeeSwarm();                                               // slot 6, 0x800B16D0
    virtual int CanRemove();                                            // slot 8, 0x800B259C
    virtual int GetSaveSize();                                            // slot 22, 0x800B25E0
    virtual int SaveRestore(void* record, int save);                      // slot 23, 0x800B25C0
    virtual void EndStep(F32 dt);                               // slot 27, 0x800B206C
    virtual int Setup();                                           // slot 45, 0x800B1FE4
    virtual void HandleEvent(int id, void* data, CActor* sender);       // EventHandler slot 1, 0x800B1F78
};
SIZE_CHECK(CBeeSwarm, 0x610);
OFFSET_CHECK(CBeeSwarm, maxBees, 0x5E4);
OFFSET_CHECK(CBeeSwarm, gone, 0x604);

#endif
