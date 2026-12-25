#ifndef GAME_TRIGGER_BOX_H
#define GAME_TRIGGER_BOX_H
// Boxes that send an event when something touches, enters or leaves them.
#include "port/types.h"
#include "game/check.h"
#include "math/vec.h"
#include "game/floater.h"

class Path;

// TriggerType::flags and CTriggerBox::flags.
enum TriggerFlags {
    kTriggerOnce = 0x1,
    kTriggerRemove = 0x2,           // removed after it fired
    kTriggerSteppedOn = 0x4,        // only by a contact from above
    kTriggerSendToAll = 0x8,
    kTriggerSendToSelf = 0x10,      // to the box, whose script hears of it
    kTriggerSendToToucher = 0x20,   // to the actor that fired it, unless kTriggerSendToSelf is set
    kTriggerVolumetric = 0x40,      // watches the volume and knows when it is left
    kTriggerAvatar = 0x80,          // fired by avatars
    kTriggerEnvActor = 0x100,       // fired by other actors
    kTriggerPlate = 0x200,          // the types of kTriggerKindPlate have it; nothing tests it
    kTriggerStartsDisabled = 0x400,
    kTriggerListens = 0x800,        // hears the events for actors
    kTriggerInsideBox = 0x1000,     // the position in the box counts, not the shape
    kTriggerBehindPath = 0x2000,    // an avatar in the water on one side of splinePath counts
    kTriggerMissile = 0x4000,       // fired by missiles
    kTriggerNoContacts = 0x8000,    // collides with none of those that may fire it
    kTriggerAlwaysAwake = 0x10000,
    kTriggerWatchesActors = 0x20000,// keeps the list of the actors inside
    kTriggerWatchesPlayers = 0x40000,   // with more than one player: kTriggerWatchesActors
    kTriggerPressurePlate = 0x80000 // the pressure plates of Gloomleaf Swamp: only those that may fire the box count in protagonistsOn
};

// TriggerType::kind
enum TriggerKind {
    kTriggerKindVolume = 0,
    kTriggerKindPlate = 1,
    kTriggerKindCheckPoint = 2,
    kTriggerKindParticle = 3
};

// Row of the trigger table.
struct TriggerType {
    GP(char) name;
    S32 kind;                       // 0x04, TriggerKind
    U32 flags;                      // 0x08, TriggerFlags
    S32 actorType;                  // 0x0C, the actor type that fires it, -1: any
    S32 eventData;                  // 0x10, the data of the events is its address; -1: the actor that fired it instead
    S32 enterEvent;                 // 0x14
    S32 leaveEvent;                 // 0x18
    S32 surface;                    // 0x1C, index of a surface name, -1: none
};
SIZE_CHECK(TriggerType, 0x20);

// A trigger with a shape. Name from the debug print of the class sizes; settings: trigger_info.
class CTriggerBox : public CFloater {
public:
    S32 typeIndex;                  // 0x4EC, row of the trigger table
    F32 delay;                      // 0x4F0, until the event is sent
    GP(CActor) toucher;             // 0x4F4
    Vec3f cameraLocation;           // 0x4F8
    Vec3f cameraFocus;              // 0x504
    F32 cameraTime;                 // 0x510, setting trigger_camera_time
    F32 cameraTimeLeft;             // 0x514
    S32 savedCameraMode;            // 0x518
    GP(Path) splinePath;            // 0x51C, setting spline_path
    S32 enabled;                    // 0x520
    S32 fired;                      // 0x524
    S32 hasCamera;                  // 0x528
    S32 occupied;                   // 0x52C
    S32 touchedNow;                 // 0x530, in this frame
    S32 protagonistsOn;             // 0x534, those that stand on it
    U32 flags;                      // 0x538, TriggerFlags
    S32 checkpointOnce;             // 0x53C, setting Checkpoint_Trigger_Once
    GP(GP(CActor)) actorsInside;    // 0x540, up to 16, a null pointer ends the list
    S32 eventData;                  // 0x544, replaces that of the type when it is not 0

    CTriggerBox();                                                      // 0x800A98D8
    virtual const char* GetTypeName();                                  // slot 4, 0x800ABF00
    virtual ~CTriggerBox();                                             // slot 6, 0x800A9960
    virtual void PreUpdate();                                           // slot 14, 0x800ABA04
    virtual void DebugDrawInRect(const F32* rect);                            // slot 19, 0x800AB954
    virtual int GetSaveSize();                                            // slot 22, 0x800ABF14
    virtual int SaveRestore(void* record, int save);                      // slot 23, 0x800ABF50
    virtual int ResolveContactForBoth(CActor* other, Contact* contact, U32* mine, U32* theirs);   // slot 30, 0x800ABC88
    virtual void OnTouched(CActor* other, Contact* contact);      // slot 33, 0x800ABCE4
    virtual int Setup();                                           // slot 45, 0x800A99D8
    virtual void ProtagonistOn(CActor* who);                            // slot 47, 0x800AB680
    virtual void ProtagonistOff(CActor* who);                           // slot 49, 0x800AB7AC
    virtual void UpdateEnvActive();                                          // slot 50, 0x800AB8D4
    virtual int GetCollisionUse();                                           // slot 55, 0x800ABD6C
    virtual void HandleEvent(int id, void* data, CActor* sender);       // EventHandler slot 1, 0x800ABDC8
};
SIZE_CHECK(CTriggerBox, 0x548);
OFFSET_CHECK(CTriggerBox, cameraTime, 0x510);
OFFSET_CHECK(CTriggerBox, enabled, 0x520);
OFFSET_CHECK(CTriggerBox, flags, 0x538);
OFFSET_CHECK(CTriggerBox, actorsInside, 0x540);

extern "C" {
extern TriggerType gTriggerTypes[];              // the last row has an empty name
}

#endif
