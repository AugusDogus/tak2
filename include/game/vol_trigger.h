#ifndef GAME_VOL_TRIGGER_H
#define GAME_VOL_TRIGGER_H
// Volumes that act on the avatar inside.
#include "port/types.h"
#include "game/check.h"
#include "math/vec.h"
#include "game/simple.h"

class CAvatar;

// CVolTrigger::action, named after the table of the setting triggeraction.
enum VolTriggerAction {
    VOLTRIGGER_UPDRAFT = 1,
    VOLTRIGGER_WATER_GEYSER = 2,
    VOLTRIGGER_NOTIFY_SCRIPT = 10,
    VOLTRIGGER_NOTIFY_LEVEL = 11
};

struct VolTriggerActionName {
    GP(char) name;
    S32 action;                     // VolTriggerAction
};
SIZE_CHECK(VolTriggerActionName, 0x8);

enum GeyserPhase {
    kGeyserBottom = 0,
    kGeyserRising = 1,
    kGeyserTop = 2,
    kGeyserSinking = 3
};

// A volume that acts on the avatar inside: an updraft, a geyser or a message. Name from the debug print of the class
// sizes; settings: voltrigger_info.
class CVolTrigger : public CSimple {
public:
    char unk_40C[4];
    S32 triggerType;                // 0x410: 0 "AABB", 3 "Path", -1 neither
    S32 action;                     // 0x414, VolTriggerAction
    S32 entered;                    // 0x418
    S32 enabled;                    // 0x41C
    U32 bottomEmitter;              // 0x420, id of an Emitter
    U32 topEmitter;                 // 0x424, id of an Emitter
    GP(SwooshGenerator) swooshes;   // 0x428
    Vec3f topPosition;              // 0x42C
    Vec3f bottomPosition;           // 0x438
    F32 bottomOffset;               // 0x444, negative when the box is lower than the effect
    S32 sound;                      // 0x448, handle
    F32 radiusSq;                   // 0x44C
    F32 maxUpdraft;                 // 0x450, updraft
    F32 updraftRate;                // 0x454, maxUpdraft by the setting falloff
    F32 triggerDelay;               // 0x458, geyser
    F32 riseSpeed;                  // 0x45C
    F32 maxRiseSpeed;               // 0x460
    F32 acceleration;               // 0x464
    F32 activeTime;                 // 0x468
    F32 riseHeight;                 // 0x46C
    F32 topHeight;                  // 0x470
    F32 phaseTime;                  // 0x474
    S32 phase;                      // 0x478, GeyserPhase
    S32 id;                         // 0x47C, sent with the message to the level
    S32 avatarIndex;                // 0x480, the avatar inside, -1: none

    CVolTrigger();                                                      // 0x800AC0BC
    virtual const char* GetTypeName();                                  // slot 4, 0x800AD724
    virtual ~CVolTrigger();                                             // slot 6, 0x800AC118
    virtual void UpdateModel();                                           // slot 12, 0x80183288
    virtual void PreUpdate();                                           // slot 14, 0x800AC568
    virtual void DebugDrawInRect(const F32* rect);                            // slot 19, 0x800AC4AC
    virtual void Move(F32 dt);                               // slot 26, 0x800AC714
    virtual int Setup();                                           // slot 45, 0x800AC1AC
    virtual int GetCollisionUse();                                           // slot 55, 0x80183294
    virtual void HandleEvent(int id, void* data, CActor* sender);       // EventHandler slot 1, 0x800AD5F4
};
SIZE_CHECK(CVolTrigger, 0x484);
OFFSET_CHECK(CVolTrigger, action, 0x414);
OFFSET_CHECK(CVolTrigger, topPosition, 0x42C);
OFFSET_CHECK(CVolTrigger, maxUpdraft, 0x450);
OFFSET_CHECK(CVolTrigger, topHeight, 0x470);
#ifdef UNIT_COPIES       // see game/unit.h
inline void CVolTrigger::UpdateModel() { forceFirstFrame = 0; }
inline int CVolTrigger::GetCollisionUse() { return 0; }
#endif

extern "C" {
extern VolTriggerActionName kVolTriggerActions[];     // the last row has action 0
}

#endif
