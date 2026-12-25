#ifndef GAME_ACTOR_BASE_H
#define GAME_ACTOR_BASE_H
// CActor, what is placed on the stage with a model and scripts. A header of its own, because the order in which the classes with
// virtual functions are defined is that of their vtables: the original defines this one before those of game/pool.h and game/collision.h.
#include "port/types.h"
#include "math/vec.h"
#include "game/actor_sound.h"
#include "game/check.h"
#include "game/entity.h"

class ActorInterface;
struct ActorListNode;
struct BoneChainSet;
struct LightSet;
struct ModelRef;
struct SecondaryModelSet;
struct ts_Actor;

// ActorLight::source, where the light colour comes from.
enum ActorLightSource {
    kLightNone = 0,
    kLightFloor = 1,
    kLightScript = 2,       // colour given by the script
    kLightFloorOnce = 3,    // the floor colour is read once, then the source becomes kLightFloorRead
    kLightFloorRead = 4
};

// Light on an actor (Actor__SetLightColorSource and the other natives with LightColor in their name).
struct ActorLight {
    S32 source;             // 0xB0 of the actor, ActorLightSource
    F32 floor;              // 0xB4, lower limit of the brightness
    U16 floorColor;         // 0xB8, colour of the ground with 5, 6 and 5 bits, red in the low ones; 0xFFFF when not read yet
    Vec3f color;            // 0xBC
    F32 intensity;          // 0xC8, brightness in use
    F32 targetIntensity;    // 0xCC
    S32 intensityReached;   // 0xD0
    F32 intensityRate;      // 0xD4
    GP(const Vec3f) baseAmbient;  // 0xD8, Actor__SetBaseAmbientLight
    char unk_DC[0xC];
    Vec3f current;          // 0xE8, colour in use
    Vec3f target;           // 0xF4
    S32 targetReached;      // 0x100
    F32 rate;               // 0x104
};
SIZE_CHECK(ActorLight, 0x58);
OFFSET_CHECK(ActorLight, color, 0xC);
OFFSET_CHECK(ActorLight, target, 0x44);

// Base of everything with a model on the stage (original name, printed with its size).
class CActor : public CStageEntity {
public:
    Vec3f pos;                      // 0x34
    Mtx33 rot;                      // 0x40
    Vec3f vel;                      // 0x64
    Vec3f angVel;                   // 0x70, Simple__SetRotVel, Floater__SetAngularVelocity
    F32 maxStep;                    // 0x7C, longest time step of Step
    GP(ts_Actor) ts;                // 0x80, the model instance with its script threads
    GP(ActorListNode) listNodes;    // 0x84, one for each list the actor is in
    S32 deleteWhenUnlisted;         // 0x88, deleted when it leaves its last list
    S32 dying;                      // 0x8C, deleted by the manager when holdCount is not positive
    S32 holdCount;                  // 0x90
    S32 active;                     // 0x94, updated by the lists
    GP(ActorInterface) collision;   // 0x98, shape tree, CSimple and CAvatar are their own
    S32 forceUpdate;                // 0x9C, the next animation step also runs when nothing moves
    GP(BoneChainSet) chains;        // 0xA0
    GP(SecondaryModelSet) secondaryModels; // 0xA4
    GP(CActorSoundEmitter) sounds;  // 0xA8
    S32 unk_AC;                     // set to 0, never read
    ActorLight light;               // 0xB0
    U32 saveKey;                    // 0x108, number of the actor, how it is saved in the top byte
    U32 deathEvents;                // 0x10C, event groups that are told about the removal
    S32 serial;                     // 0x110
    F32 deathDelay;                 // 0x114, seconds until CActor__MarkForDeath takes effect, 0 for none
    GP(LightSet) firstLights;       // 0x118, those that the instance had at first, never read
    S32 unk_11C;                    // set to 0, never read
    char unk_120[4];
    S32 restoreArg;                 // 0x124, argument of the restore entry points of the script

    CActor(const TypeId& id);                                               // 0x8023A7FC
    virtual CollisionInterface* GetCollisionInterface(CStageEntity* other);       // slot 1, 0x8023D758
    virtual void DebugDraw(Contact* contact);                         // slot 3, 0x8023D804
    virtual const char* GetTypeName();                                      // slot 4, 0x8023D8B8
    virtual ~CActor();                                                      // slot 6, 0x8023A8B4
    virtual int CreateInstance(ModelRef* model);                                 // slot 7, creates the instance, 0 if that fails
    virtual int CanRemove() { return 1; }                                              // slot 8, not zero if it may be removed now
    virtual void PlaceAt(F32 x, F32 z, F32 yaw);                          // slot 9, places it at rest
    virtual Vec3f* GetPosition() { return &pos; }                                           // slot 10, position
    virtual void Hide(int hide);                                       // slot 11
    virtual void UpdateModel();                                               // slot 12, model after all movement
    virtual void AdvanceAnimation(int force, int fixedStep);                       // slot 13, animation step
    virtual void PreUpdate() {}                                            // slot 14, before the movement
    virtual void Step(F32 dt) {}                                       // slot 15, one step of the movement
    virtual void PostUpdate();                                               // slot 16, after the movement
    virtual void OnMoved() {}                                            // slot 17, pos or rot changed
    virtual void SetupChains();                                               // slot 18, sets up the bone chains
    virtual void DebugDrawInRect(const F32* rect) {}                              // slot 19, debug display inside an XZ rectangle
    virtual void UpdateInstanceMatrix();                                               // slot 20, writes pos and rot to the instance
    virtual void AdjustInstanceMatrix() {}                                            // slot 21, changes the instance matrix after that
    virtual int GetSaveSize();                                                // slot 22, size of the save record
    virtual int SaveRestore(void* record, int save);                          // slot 23, saves or restores, returns the size

    const Vec3f& Pos() const { return pos; }
    const Mtx33& Rot() const { return rot; }
    const Vec3f& Vel() const { return vel; }
    void Stop();                                // in game/inline/actor.h
};
SIZE_CHECK(CActor, 0x128);
OFFSET_CHECK(CActor, pos, 0x34);
OFFSET_CHECK(CActor, vel, 0x64);
OFFSET_CHECK(CActor, ts, 0x80);
OFFSET_CHECK(CActor, active, 0x94);
OFFSET_CHECK(CActor, sounds, 0xA8);
OFFSET_CHECK(CActor, light, 0xB0);
OFFSET_CHECK(CActor, saveKey, 0x108);
OFFSET_CHECK(CActor, deathDelay, 0x114);
OFFSET_CHECK(CActor, restoreArg, 0x124);

// How an actor is kept in a saved game: top byte of CActor::saveKey (Simple__SetSaveGameSaveState and its siblings).
enum {
    SAVE_GAME_NONE = 0,
    SAVE_GAME_RESPAWN = 0x10000000,
    SAVE_GAME_STATE = 0x20000000,
    SAVE_GAME_NO_STATE = 0x40000000,
    SAVE_GAME_NUMBER_MASK = 0xFFFFFF
};

#endif
