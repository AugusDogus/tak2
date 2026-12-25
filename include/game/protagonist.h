#ifndef GAME_PROTAGONIST_H
#define GAME_PROTAGONIST_H
// CProtagonist, the actor that collides with others, and the interface of an actor to the collision code.
#include "port/types.h"
#include "math/vec.h"
#include "game/actor_base.h"
#include "game/check.h"
#include "game/collision.h"

class Weapon;
struct ProtagonistNode;

extern "C" {
// Bits of CProtagonist::pushHint.
extern const S32 kHintImpotent, kHintJuggernaut, kHint4;
#define kHintImpotent kHintImpotent      // 1: does not push others, is resolved last
#define kHintJuggernaut kHintJuggernaut    // 2: is not pushed by others, is resolved first
#define kHint4 kHint4             // 4: only trampolines have it, nothing tests it
// Result bits of ResolveContactForBoth and ResolveContact.
extern const S32 kContactIgnored, kContactMoved, kContactEndStep, kContactTooLate, kContactResolved, kContactEndStep2;
#define kContactIgnored kContactIgnored    // 0
#define kContactMoved kContactMoved      // 1: the actor was moved out of the contact
#define kContactEndStep kContactEndStep    // 2: the time step ends with this contact
#define kContactTooLate kContactTooLate    // 4: the step went too far, it is repeated with a shorter time
#define kContactResolved kContactResolved   // 3: kContactMoved and kContactEndStep
#define kContactEndStep2 kContactEndStep2   // 2 once more
}

// What an actor can set in *result of HitByWeapon, for the missile that hit it.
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
    virtual int GetStageVolume(StageVolume* out);                          // slot 0, 0x802524F4
    virtual const char* GetTypeName();                                      // slot 4, 0x80252650
    virtual ~CProtagonist();                                                // slot 6, 0x8025013C
    virtual int CreateInstance(ModelRef* model);                                 // slot 7, 0x802503A4
    virtual void Step(F32 dt);                                         // slot 15, 0x80250A74: slots 25, 26 and 27
    virtual void UpdateInstanceMatrix();                                               // slot 20, 0x80250BA0
    virtual int GetSaveSize();                                                // slot 22, 0x80252468
    virtual int SaveRestore(void* record, int save);                          // slot 23, 0x802524A4
    virtual void Animate(int force);                                // slot 24, animation, chains and volumes
    virtual void BeginStep() {}                                   // slot 25, start of a step
    virtual void Move(F32 dt) {}                                   // slot 26, moves
    virtual void EndStep(F32 dt) {}                                   // slot 27, end of a step
    virtual void GiveUpStep(F32 rest) {}                                 // slot 28, gives up the rest of the frame
    virtual int GetPushHint(CActor* other) { return pushHint; }                             // slot 29, pushHint against other
    // Slot 30 resolves a contact for both sides, with result bits in mine and theirs, slot 31 for this side only.
    virtual int ResolveContactForBoth(CActor* other, Contact* contact, U32* mine, U32* theirs) { return 0; } // slot 30
    virtual int ResolveContact(CActor* other, Contact* contact, int otherMoved) { return kContactIgnored; } // slot 31, result bits
    virtual int TryGrab(CActor* other, Contact* contact) { return 0; }           // slot 32
    virtual void OnTouched(CActor* other, Contact* contact) {}          // slot 33, touched
    virtual int ReturnsZero() { return 0; }                                          // slot 34
    // Hit by a weapon. vel is a Vec3f*, contact a Contact*, *result takes WeaponHitResult.
    virtual int HitByWeapon(CActor* by, Weapon* weapon, Vec3f* point, Vec3f* normal, F32 damage, F32 force, char* vel, S32* result,
        int contact) { return 0; }                                          // slot 35
    virtual CollisionVolumeSet* GetActiveVolumes() { return useVolumes ? volumes : 0; }                          // slot 36, the volumes when they are used
    virtual void SetUseVolumes(int use) { useVolumes = use; }                                  // slot 37, sets useVolumes
    virtual void OnParentChanged() {}                                         // slot 38, what it stands on has changed
    virtual void OnPendingParentDropped() {}                                         // slot 39, a pending change of that was dropped
    virtual void OnPendingParentReplaced(void* parent) {}                     // slot 40, a pending change of that was replaced by one to parent
    virtual Vec3f* GetVelocity() { return &vel; }                                       // slot 41, velocity
    virtual void UpdateReach(F32 dt);                                   // slot 42, sets reach for the time dt
    // What it stands on goes away. parent is the CProtagonist* that the removed actor stood on itself, or 0.
    virtual void OnParentRemoved(int parent) {}                               // slot 43
    virtual void OnParentMoved() {}                                         // slot 44, what it stands on, directly or not, has moved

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
    virtual ~ActorInterface() {}                                            // slot 4, 0x8018147C
    virtual CActor* GetActor() { return 0; }                      // slot 5, the actor, or 0
    virtual Vec3f WorldToLocalPoint(const Vec3f& point) = 0;               // slot 6, point: world to local
    virtual Vec3f LocalToWorldPoint(const Vec3f& point) = 0;               // slot 7, point: local to world
    virtual Vec3f GetPointVelocity(const Vec3f& point) = 0;               // slot 8, velocity at a world point
    virtual Vec3f WorldToLocalDir(const Vec3f& dir) = 0;                 // slot 9, direction: world to local
    virtual Vec3f LocalToWorldDir(const Vec3f& dir) = 0;                 // slot 10, direction: local to world
    virtual int GetSurfaceType(const Vec3f& point, const Vec3f& dir, int part) = 0; // slot 11, surface type
    virtual int GetNewestPart() { return -1; }                         // slot 12
    virtual void SetCurrentPart(int value) {}                           // slot 13
    virtual void* GetBox() { return 0; }                        // slot 14, the box
    virtual int SetVolumes(const OwnedObbShape* boxes, int count) { return 0; }    // slot 15
    virtual CollisionVolumeSet* GetVolumes() { return 0; }          // slot 16, the volumes when they are used
    virtual void UseVolumes(int use) {}                             // slot 17
    virtual ActorInterface* GetIgnoredInterface() { return 0; }              // slot 18, the one it does not collide with
    virtual void* GetCollisionShape() { return GetBox(); }             // slot 0, 0x801814E8
};
SIZE_CHECK(ActorInterface, 0x4);

#endif
