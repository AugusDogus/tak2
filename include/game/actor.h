#ifndef GAME_ACTOR_H
#define GAME_ACTOR_H
// Actors: what is placed on the stage with a model and scripts, and the lists that update them.
#include "port/types.h"
#include "math/vec.h"
#include "game/check.h"
#include "game/collision.h"
#include "game/entity.h"

class ActorInterface;
class ActorSfxPlayer;
class CActor;
class CActorMgr;
class ActorList;
struct ActorListNode;
struct BoneChainSet;
struct ModelRef;
struct SecondaryModelSet;
struct VoiceHandle;
struct ts_Actor;
class Weapon;

// Sounds of one actor. The class name is original, from the messages it prints.
class CActorSoundEmitter {
public:
    GP(CActor) owner;
    GP(ActorSfxPlayer) player;   // 0x04
    GP(VoiceHandle) voice;  // 0x08, the voice line that plays, or 0
    // vtable pointer at 0x0C

    // group is the address of the name of a sound group.
    CActorSoundEmitter(CActor* owner, int group);                                   // 0x8023D93C
    virtual ~CActorSoundEmitter();                                                  // slot 0, 0x8023D9B8
    virtual void PlaySoundNoOffset(const char* sound);                              // slot 1, 0x8023DA28
    virtual void PlayAtBone(const char* sound, const char* bone);                   // slot 2, 0x8023DAEC
    virtual void PlaySound(const char* sound, Vec3f* offset);                       // slot 3, 0x8023DA78
    virtual int Stop(const char* sound);                                            // slot 4, 0x8023DBB0, Sfx__Stop
    virtual int ChangeVolume(const char* sound, F32 volume);                        // slot 5, 0x8023DBD4, Sfx__ChangeVolume
    virtual int ChangePitch(const char* sound, F32 pitch);                          // slot 6, 0x8023DBF8, Sfx__ChangePitch
    virtual bool IsPlaying(const char* sound);                                      // slot 7, 0x8023DC1C, Sfx__IsPlaying
    virtual void PlayVoice(const char* name);                                       // slot 8, 0x8023DC40
    virtual void StopVoice();                                                       // slot 9, 0x8023DDA8, Voice__Stop
    virtual int IsVoicePlaying();                                                   // slot 10, 0x8023DDE4, Voice__IsPlaying
};
SIZE_CHECK(CActorSoundEmitter, 0x10);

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
    F32 maxStep;                    // 0x7C, longest time step of Actor_v15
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
    S32 unk_118;                    // address of the LightSet that the instance had at first, never read
    S32 unk_11C;                    // set to 0, never read
    char unk_120[4];
    S32 restoreArg;                 // 0x124, argument of the restore entry points of the script

    CActor(const TypeId& id);                                               // 0x8023A7FC
    virtual CollisionInterface* StageEntity_v01(CStageEntity* other);       // slot 1, 0x8023D758
    virtual void StageEntity_v03(Contact* contact);                         // slot 3, 0x8023D804
    virtual const char* GetTypeName();                                      // slot 4, 0x8023D8B8
    virtual ~CActor();                                                      // slot 6, 0x8023A8B4
    virtual int Actor_v07(ModelRef* model);                                 // slot 7, creates the instance, 0 if that fails
    virtual int Actor_v08();                                                // slot 8, not zero if it may be removed now
    virtual void Actor_v09(F32 x, F32 z, F32 yaw);                          // slot 9, places it at rest
    virtual Vec3f* Actor_v10();                                             // slot 10, position
    virtual void Actor_v11(int hide);                                       // slot 11
    virtual void Actor_v12();                                               // slot 12, model after all movement
    virtual void Actor_v13(int force, int fixedStep);                       // slot 13, animation step
    virtual void Actor_v14();                                               // slot 14, before the movement
    virtual void Actor_v15(F32 dt);                                         // slot 15, one step of the movement
    virtual void Actor_v16();                                               // slot 16, after the movement
    virtual void Actor_v17();                                               // slot 17, pos or rot changed
    virtual void Actor_v18();                                               // slot 18, sets up the bone chains
    virtual void Actor_v19(const F32* rect);                                // slot 19, debug display inside an XZ rectangle
    virtual void Actor_v20();                                               // slot 20, writes pos and rot to the instance
    virtual void Actor_v21();                                               // slot 21, changes the instance matrix after that
    virtual int Actor_v22();                                                // slot 22, size of the save record
    virtual int Actor_v23(void* record, int save);                          // slot 23, saves or restores, returns the size

    const Vec3f& Pos() const { return pos; }
    const Mtx33& Rot() const { return rot; }
    const Vec3f& Vel() const { return vel; }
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

struct ProtagonistNode;

extern "C" {
// Bits of CProtagonist::pushHint.
extern const S32 lbl_8040706C, lbl_80407070, lbl_80407074;
#define kHintImpotent lbl_8040706C      // 1: does not push others, is resolved last
#define kHintJuggernaut lbl_80407070    // 2: is not pushed by others, is resolved first
#define kHint4 lbl_80407074             // 4: only trampolines have it, nothing tests it
// Result bits of Protagonist_v30 and Protagonist_v31.
extern const S32 lbl_80407084, lbl_80407088, lbl_8040708C, lbl_80407090, lbl_80407094, lbl_80407098;
#define kContactIgnored lbl_80407084    // 0
#define kContactMoved lbl_80407088      // 1: the actor was moved out of the contact
#define kContactEndStep lbl_8040708C    // 2: the time step ends with this contact
#define kContactTooLate lbl_80407090    // 4: the step went too far, it is repeated with a shorter time
#define kContactMovedEndStep lbl_80407094 // 3
#define kContactEndStep2 lbl_80407098   // 2 once more
}

// What an actor can set in *result of Protagonist_v35, for the missile that hit it.
enum WeaponHitResult {
    kHitRemoveMissile = 1,          // it is removed without an impact
    kHitIgnored = 2                 // it flies on
};

// Actor that collides with others (original name, printed with its size).
class CProtagonist : public CActor {
public:
    S32 pushHint;                   // 0x128, kHintImpotent, kHintJuggernaut or 0 (Protagonist__SetInteractionHintNormal)
    char unk_12C[8];
    Flags chainLayers;              // 0x134, layers that the bone chains do not collide with
    ObbShape box;                   // 0x138, around the actor
    GP(CollisionVolumeSet) volumes; // 0x160, shapes that follow bones
    GP(GP(void)) volumeBones;       // 0x164, a bone for each volume
    GP(Vec3f) volumeCenters;        // 0x168
    S32 useVolumes;                 // 0x16C
    U32 numVolumes;                 // 0x170
    RectXZ reach;                   // 0x174, area that the box can reach in the frame
    GP(ProtagonistNode) groupNode;  // 0x184, place in a group of actors that stand on each other
    S32 stepping;                   // 0x188, set while the steps of a frame are tried
    S32 nonProtagonist;             // 0x18C, moves without collision (Actor__ToNonProtagonistCast)

    CProtagonist(const TypeId& id);                                         // 0x802500A0
    virtual int StageEntity_v00(StageVolume* out);                          // slot 0, 0x802524F4
    virtual const char* GetTypeName();                                      // slot 4, 0x80252650
    virtual ~CProtagonist();                                                // slot 6, 0x8025013C
    virtual int Actor_v07(ModelRef* model);                                 // slot 7, 0x802503A4
    virtual void Actor_v15(F32 dt);                                         // slot 15, 0x80250A74: slots 25, 26 and 27
    virtual void Actor_v20();                                               // slot 20, 0x80250BA0
    virtual int Actor_v22();                                                // slot 22, 0x80252468
    virtual int Actor_v23(void* record, int save);                          // slot 23, 0x802524A4
    virtual void Protagonist_v24(int force);                                // slot 24, animation, chains and volumes
    virtual void Protagonist_v25(F32 dt);                                   // slot 25, start of a step; the callers do not set dt
    virtual void Protagonist_v26(F32 dt);                                   // slot 26, moves
    virtual void Protagonist_v27(F32 dt);                                   // slot 27, end of a step
    virtual void Protagonist_v28();                                         // slot 28, gives up the rest of the frame, which is in f1
    virtual int Protagonist_v29(CActor* other);                             // slot 29, pushHint against other
    // Slot 30 resolves a contact for both sides, with result bits in mine and theirs, slot 31 for this side only.
    virtual int Protagonist_v30(CActor* other, Contact* contact, U32* mine, U32* theirs); // slot 30
    virtual int Protagonist_v31(CActor* other, Contact* contact, int otherMoved); // slot 31, result bits
    virtual int Protagonist_v32(CActor* other, Contact* contact);           // slot 32
    virtual void Protagonist_v33(CActor* other, Contact* contact);          // slot 33, touched
    virtual int Protagonist_v34();                                          // slot 34
    // Hit by a weapon. vel is a Vec3f*, contact a Contact*, *result takes WeaponHitResult.
    virtual int Protagonist_v35(CActor* by, Weapon* weapon, Vec3f* point, Vec3f* normal, F32 damage, F32 force, char* vel, S32* result,
        int contact);                                                       // slot 35
    virtual CollisionVolumeSet* Protagonist_v36();                          // slot 36, the volumes when they are used
    virtual void Protagonist_v37(int use);                                  // slot 37, sets useVolumes
    virtual void Protagonist_v38();                                         // slot 38, what it stands on has changed
    virtual void Protagonist_v39();                                         // slot 39, a pending change of that was dropped
    virtual void Protagonist_v40(void* parent);                             // slot 40, will stand on parent from the next step on
    virtual Vec3f* Protagonist_v41();                                       // slot 41, velocity
    virtual void Protagonist_v42(F32 dt);                                   // slot 42, sets reach for the time dt
    // What it stands on goes away. parent is the CProtagonist* that this one stood on.
    virtual void Protagonist_v43(int parent);                               // slot 43
    virtual void Protagonist_v44();                                         // slot 44, called for it and those that stand on it

    ObbShape* Shape() { return &box; }
};
SIZE_CHECK(CProtagonist, 0x190);
OFFSET_CHECK(CProtagonist, pushHint, 0x128);
OFFSET_CHECK(CProtagonist, chainLayers, 0x134);
OFFSET_CHECK(CProtagonist, box, 0x138);
OFFSET_CHECK(CProtagonist, volumes, 0x160);
OFFSET_CHECK(CProtagonist, numVolumes, 0x170);
OFFSET_CHECK(CProtagonist, reach, 0x174);
OFFSET_CHECK(CProtagonist, groupNode, 0x184);
OFFSET_CHECK(CProtagonist, stepping, 0x188);
OFFSET_CHECK(CProtagonist, nonProtagonist, 0x18C);

// Second base of CSimple, CAvatar and CRigidBody at 0x190 (descriptive name): the shape and the motion of an actor as the
// collision code and riders see them.
class ActorInterface : public CollisionInterface {
public:
    virtual void* CollisionInterface_v00();                                 // slot 0, 0x801814E8: ActorInterface_v14
    virtual ~ActorInterface();                                              // slot 4, 0x8018147C
    virtual CActor* ActorInterface_v05();                                   // slot 5, the actor, or 0
    virtual Vec3f ActorInterface_v06(const Vec3f& point) = 0;               // slot 6, point: world to local
    virtual Vec3f ActorInterface_v07(const Vec3f& point) = 0;               // slot 7, point: local to world
    virtual Vec3f ActorInterface_v08(const Vec3f& point) = 0;               // slot 8, velocity at a world point
    virtual Vec3f ActorInterface_v09(const Vec3f& dir) = 0;                 // slot 9, direction: world to local
    virtual Vec3f ActorInterface_v10(const Vec3f& dir) = 0;                 // slot 10, direction: local to world
    virtual int ActorInterface_v11(const Vec3f& point, const Vec3f& dir, int part) = 0; // slot 11, surface type
    virtual int ActorInterface_v12();                                       // slot 12
    virtual void ActorInterface_v13(int value);                             // slot 13
    virtual void* ActorInterface_v14();                                     // slot 14, the box
    virtual int ActorInterface_v15();                                       // slot 15
    virtual CollisionVolumeSet* ActorInterface_v16();                       // slot 16, the volumes when they are used
    virtual void ActorInterface_v17(int use);                               // slot 17
    virtual ActorInterface* ActorInterface_v18();                           // slot 18, the one it does not collide with
};
SIZE_CHECK(ActorInterface, 0x4);

// Membership of an actor in a list.
struct ActorListNode {
    GP(CActor) actor;
    GP(ActorListNode) prevOfActor;  // 0x04
    GP(ActorListNode) nextOfActor;  // 0x08
    GP(ActorList) list;             // 0x0C
    GP(ActorListNode) prev;         // 0x10
    GP(ActorListNode) next;         // 0x14
    // vtable pointer at 0x18

    ActorListNode(CActor* actor, ActorList* list);                          // 0x8023E4B0
    virtual ~ActorListNode();
};
SIZE_CHECK(ActorListNode, 0x1C);
OFFSET_CHECK(ActorListNode, next, 0x14);

// Hands out the nodes of its lists.
class ActorListOwner {
public:
    // vtable pointer at 0x00
    virtual ActorListNode* ActorListOwner_v00(CActor* actor, ActorList* list); // slot 0, creates a node
    virtual void ActorListOwner_v01(ActorListNode* node);                   // slot 1, frees a node
};
SIZE_CHECK(ActorListOwner, 0x4);

// List of actors (the methods are descriptive).
class ActorList {
public:
    GP(ActorListNode) head;
    GP(ActorListOwner) owner;       // 0x04
    // vtable pointer at 0x08

    ActorList(ActorListOwner* owner);                                       // 0x8023DE0C
    virtual ~ActorList();                                                   // slot 0, 0x8023DE2C
    virtual void ActorList_v01();                                           // slot 1, 0x8023E1D0: Actor_v14
    virtual void ActorList_v02();                                           // slot 2, 0x8023E234: Actor_v15 in small steps
    virtual void ActorList_v03();                                           // slot 3, 0x8023E2E8: Actor_v16
    virtual void ActorList_v04();                                           // slot 4, 0x8023E34C: Actor_v12

    // Next node, the first one after 0.
    ActorListNode* Next(ActorListNode* node)
    {
        if (node) return node->next;
        return head;
    }
};
SIZE_CHECK(ActorList, 0xC);

extern "C" {
extern GP(CActorMgr) gActorMgr;
extern S32 gActorSerial;            // CActor::serial of the next actor
extern S32 lbl_8040576C;            // EVENT_ACTOR_REMOVED once the world has started, sent to the groups in CActor::deathEvents
}

#endif
