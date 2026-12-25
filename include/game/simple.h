#ifndef GAME_SIMPLE_H
#define GAME_SIMPLE_H
// CSimple: the plain environment actor and base of all actors that levels place.
#include "port/types.h"
#include "math/vec.h"
#include "game/check.h"
#include "game/actor.h"
#include "game/actor_types.h"
#include "game/events.h"

struct GroundShadow;
struct Instance;

// Result bits of CSimple::GetCollisionUse, what the actor collides with.
enum {
    kUseCollisionLayers = 1,        // CSimple::collisionLayers
    kUseLayerWorld = 2,          // the static world
    kUseLayerQueries = 4           // collision queries
};

// Actor with settings from the level, scale, alpha, rotation to an angle, and a carrier (original name, printed with its
// size). Members are named after the script natives and the level settings that access them.
class CSimple : public CProtagonist, public ActorInterface, public EventHandler {
public:
    S32 readerArg1;                 // 0x1B0, both are passed to the settings reader, which ignores them
    S32 readerArg0;                 // 0x1B4
    char name[0x20];                // 0x1B8, level setting env_name
    char modelName[0x20];           // 0x1D8
    S32 collisionParticipating;     // 0x1F8, bits that replace the result of GetCollisionUse, -1 for none
    S32 actorType;                  // 0x1FC, ActorType
    S32 surfaceType;                // 0x200, index of the surface (Simple__SetSurfaceType)
    S32 frameEvent;                 // 0x204, event sent to itself in every frame, -1 for none
    S32 turned;                     // 0x208, angles changed, rot has to be built again
    S32 rotatingToX;                // 0x20C, until angles reaches targetAngles
    S32 rotatingToY;                // 0x210
    S32 rotatingToZ;                // 0x214
    S32 rotateDelayed;              // 0x218, rotateDelay is not zero
    S32 scaled;                     // 0x21C, scale is not 1
    S32 flat;                       // 0x220, scale has a zero, the model is hidden
    S32 scaling;                    // 0x224, scaleRate is not zero
    S32 scaleDelayed;               // 0x228, scaleDelay is not zero
    S32 dieAtTargetScale[3];        // 0x22C
    S32 dieAtTargetAlpha;           // 0x238
    S32 shifted;                    // 0x23C, modelOffset is not zero
    S32 shiftIsLocal;               // 0x240, modelOffset turns with rot
    char unk_244[4];
    S32 forceFirstFrame;            // 0x248, Simple__ForceFirstFrame
    S32 envActiveLocked;            // 0x24C, Simple__SetAndLockEnvActive
    S32 envActive;                  // 0x250, near enough to be updated
    S32 onActiveList;               // 0x254, state the manager was told
    S32 alwaysOnStage;              // 0x258
    S32 hasTarget;                  // 0x25C, targetPos and the two values after it are set
    S32 touched;                    // 0x260, touched another actor in this frame
    S32 hasAttributes;              // 0x264, created from a level file
    S32 skipScatterUpdate;          // 0x268
    S32 fadeOutBeforeRemoval;       // 0x26C, CanRemove starts a fade of fadeOutTime
    S32 obbInWorldLocked;           // 0x270, obbCenter is not updated
    S32 unk_274;                    // set to 0 by the setup, never read, as the next one
    S32 unk_278;
    Vec3f obbCenter;                // 0x27C, box.center
    Vec3f obbCenterLocal;           // 0x288
    Vec3f obbCenterUnscaled;        // 0x294
    Vec3f angles;                   // 0x2A0
    Vec3f targetAngles;             // 0x2AC
    Vec3f rotateDelay;              // 0x2B8, seconds until each axis starts
    Vec3f scale;                    // 0x2C4, includes sourceScale
    Vec3f sourceScale;              // 0x2D0
    Vec3f targetScale;              // 0x2DC
    Vec3f scaleRate;                // 0x2E8
    Vec3f scaleDelay;               // 0x2F4
    F32 targetAlpha;                // 0x300
    F32 alphaRate;                  // 0x304
    Vec3f modelOffset;              // 0x308
    // Values from the start of the time step.
    Mtx33 oldRot;                   // 0x314
    Vec3f oldAngles;                // 0x338
    Vec3f oldRotateDelay;           // 0x344
    Vec3f oldScale;                 // 0x350
    Vec3f oldScaleDelay;            // 0x35C
    F32 oldAlpha;                   // 0x368
    GP(CActor) protagonistOn;       // 0x36C, Simple__GetProtagonistOn
    S32 eventLabel;                 // 0x370, entry point of the AI script for events, negative for none
    GP(ActorInterface) ignoreInterface; // 0x374, of ignoredActor
    GP(CActor) ignoredActor;        // 0x378, Simple__IgnoreActorForCollision
    Flags collisionLayers;          // 0x37C, for CSimple__UpdateCollisionMask
    Vec3f targetPos;                // 0x380
    F32 targetYVel;                 // 0x38C, level setting target_yvel
    F32 targetPeakHeight;           // 0x390, level setting target_peak_height
    Vec3f obbHalfSize;              // 0x394, before scaling
    F32 boundingRadius;             // 0x3A0
    GP(CActor) support;             // 0x3A4, what it stood on at the start of the step
    Vec3f posOnSupport;             // 0x3A8, local to support
    F32 supportYaw;                 // 0x3B4, or its turning speed when support is no CSimple
    GP(CActor) carrier;             // 0x3B8, the actor it is attached to
    U8 carrierBone;                 // 0x3BC, 0xFF for none
    F32 carrierBoneBlend;           // 0x3C0, 0 for one end of the bone, 1 for the other
    Vec3f carrierDelta;             // 0x3C4
    F32 carrierYaw;                 // 0x3D0, yaw relative to the carrier
    F32 alignToCarrier;             // 0x3D4, seconds until carrierYaw is zero
    S32 carrierOrientToBone;        // 0x3D8
    Vec3f carrierBoneAngles;        // 0x3DC
    F32 fadeOutTime;                // 0x3E8
    S32 currentLOD;                 // 0x3EC
    S32 activeLOD;                  // 0x3F0, asleep when currentLOD is higher
    GP(GroundShadow) shadow;               // 0x3F4
    S32 phaseEnabled[3];            // 0x3F8, level settings phase1_enable to phase3_enable
    GP(Instance) sourceInstance;    // 0x404, instance of the level that it replaces
    S32 visibilitySet;              // 0x408, -2 for the one named by the level

    CSimple();                                                              // 0x80201C88
    CSimple(const TypeId& id);                                              // 0x80201DFC
    virtual const char* GetTypeName();                                      // slot 4, 0x8020B694
    virtual void AppendInstanceName(char* text);                               // slot 5, 0x8020B6A0
    virtual ~CSimple();                                                     // slot 6, 0x80201F68
    virtual int CanRemove();                                                // slot 8, 0x802096DC
    virtual void UpdateModel();                                               // slot 12, 0x8020A470
    virtual void PreUpdate();                                               // slot 14, 0x8020973C
    virtual void PostUpdate();                                               // slot 16, 0x80209BA4
    virtual void AdjustInstanceMatrix();                                               // slot 21, 0x80209328
    virtual int GetSaveSize();                                                // slot 22, 0x8020B700
    virtual int SaveRestore(void* record, int save);                          // slot 23, 0x8020B73C
    virtual void BeginStep();                                   // slot 25, 0x802098AC
    virtual void Move(F32 dt);                                   // slot 26, 0x80209A9C
    virtual void EndStep(F32 dt);                                   // slot 27, 0x80209B8C
    virtual void OnTouched(CActor* other, Contact* contact);          // slot 33, 0x8020B0E4
    virtual int HitByWeapon(CActor* by, Weapon* weapon, Vec3f* point, Vec3f* normal, F32 damage, F32 force, char* vel, S32* result,
        int contact);                                                       // slot 35, 0x80207C04
    virtual int Setup();                                               // slot 45, 0x80202138: setup, 0 if it fails
    virtual void PostSetup();                                              // slot 46, 0x80204874: second part, after all others exist
    // Original name, from a debug string of CTeeter.
    virtual void ProtagonistOn(CActor* who);                                // slot 47, 0x80207ACC: who got onto it
    virtual void ProtagonistOnWithMass(CActor* who, F32 mass) { ProtagonistOn(who); }           // slot 48, 0x8020BE88
    virtual void ProtagonistOff(CActor* who);                               // slot 49, 0x80207B1C (original name too)
    virtual void UpdateEnvActive();                                         // slot 50, 0x80207B68: may wake up because of its support
    virtual int IsRotationDriven() { return 0; }                            // slot 51, 0x8020BEBC: rot is given by something else
    // Moves the box with the actor, also if obbInWorldLocked is set.
    virtual void OnMoved() { obbCenter = obbCenterLocal * rot + pos; }      // slot 17, 0x8020BEC4
    virtual void UpdateInstanceMatrix() { CProtagonist::UpdateInstanceMatrix(); }               // slot 20, 0x8020BF80
    virtual CActor* GetActor() { return this; }                             // 0x8020BFA0
    virtual void* GetBox() { return &box; }                                 // 0x8020BFA4
    virtual CollisionVolumeSet* GetVolumes() { return GetActiveVolumes(); } // 0x8020BFAC
    // The volumes need GetCollisionInterface, a single box does not.
    virtual void SetUseVolumes(int use)                                     // slot 37, 0x8020BFE0
    {
        useVolumes = use;
        if (use) selectShape = 1;
        else selectShape = 0;
    }
    virtual ActorInterface* GetIgnoredInterface() { return ignoreInterface; }                   // 0x8020C000
    virtual void EmptyHook1() {}                                            // slot 52, 0x8020C008
    virtual void EmptyHook2() {}                                            // slot 53, 0x8020C00C
    virtual int IsStationary() { return 1; }                                // slot 54, 0x8020C010: does not move by itself
    int HasTarget() { return hasTarget; }                                   // 0x8020C018
    void SetFadeOutBeforeRemoval(int fade) { fadeOutBeforeRemoval = fade; } // 0x8020C020
    virtual Vec3f WorldToLocalPoint(const Vec3f& point) { return ObbShape::Rows(point - pos, rot); }    // 0x8020C028
    virtual Vec3f LocalToWorldPoint(const Vec3f& point) { return pos + point * rot; }           // 0x8020C0D0
    virtual Vec3f WorldToLocalDir(const Vec3f& dir) { return ObbShape::Rows(dir, rot); }        // 0x8020C178
    virtual Vec3f LocalToWorldDir(const Vec3f& dir) { return dir * rot; }   // 0x8020C1E4
    // angVel is in the frame of the actor.
    virtual Vec3f GetPointVelocity(const Vec3f& point) { return vel + Cross(pos - point, angVel * rot); }       // 0x8020C250
    virtual int GetSurfaceType(const Vec3f&, const Vec3f&, int) { return surfaceType; }         // 0x8020C374
    virtual int GetCollisionUse();                                          // slot 55, 0x8020B414: kUseCollisionLayers and so on
    virtual void HandleEvent(int id, void* data, CActor* sender);           // 0x8020B464
    // Members that nothing calls: the linker dropped them, only their constants are left. What they do is a guess.
    int HasTargetYVel() const { return targetYVel != 3.39e38f; }
    int IsFading() const { return alphaRate != 0.0f; }
    int IsAligning() const { return alignToCarrier > 0.0f; }

    // Whether a value that moves from `from` to `now` has reached or passed `goal`, in either direction.
    int HasReached(F32 goal, F32 from, F32 now);                            // 0x8020C650

    // Moves the box with the actor.
    void UpdateObbCenter() { if (!obbInWorldLocked) obbCenter = obbCenterLocal * rot + pos; }
};
SIZE_CHECK(CSimple, 0x40C);
OFFSET_CHECK(CSimple, readerArg0, 0x1B4);
OFFSET_CHECK(CSimple, modelName, 0x1D8);
OFFSET_CHECK(CSimple, actorType, 0x1FC);
OFFSET_CHECK(CSimple, rotatingToX, 0x20C);
OFFSET_CHECK(CSimple, dieAtTargetAlpha, 0x238);
OFFSET_CHECK(CSimple, envActive, 0x250);
OFFSET_CHECK(CSimple, obbInWorldLocked, 0x270);
OFFSET_CHECK(CSimple, obbCenter, 0x27C);
OFFSET_CHECK(CSimple, angles, 0x2A0);
OFFSET_CHECK(CSimple, scale, 0x2C4);
OFFSET_CHECK(CSimple, targetAlpha, 0x300);
OFFSET_CHECK(CSimple, oldRot, 0x314);
OFFSET_CHECK(CSimple, protagonistOn, 0x36C);
OFFSET_CHECK(CSimple, collisionLayers, 0x37C);
OFFSET_CHECK(CSimple, obbHalfSize, 0x394);
OFFSET_CHECK(CSimple, support, 0x3A4);
OFFSET_CHECK(CSimple, carrier, 0x3B8);
OFFSET_CHECK(CSimple, carrierDelta, 0x3C4);
OFFSET_CHECK(CSimple, alignToCarrier, 0x3D4);
OFFSET_CHECK(CSimple, currentLOD, 0x3EC);
OFFSET_CHECK(CSimple, sourceInstance, 0x404);

// Events of the actors, ids with their groups. The start of the world sets them, until then they are 0 and nothing is sent.
extern "C" {
extern S32 gEventRanIntoWall;        // 0x2002D: a mover ran straight into a wall, sent to itself
extern S32 gEventDestroyed;        // 0xFFFF0054: a CSimple is destroyed, sent to itself
extern S32 gEventWeaponHit;        // 0x2000F: hit by a weapon, sent to itself
extern S32 gEventHitLanded;        // 0x30037: hit by a weapon, sent to the attacker
extern S32 gEventTouched;        // 0x20027: touched another actor, sent to itself
extern S32 gEventTouchedBy;        // 0x20061: the same, sent to the other actor
extern S32 gEventProtagonistOn;        // 0x200BE: the sender got onto the receiver
extern S32 gEventProtagonistOff;        // 0x200BF: the sender left the receiver
extern S32 gIgnoredActorEvents;        // EVENT_TO_ACTORS: added to CActor::deathEvents of an actor that another one points to
extern S32 gEventNumberMask;        // 0xFFFF: mask of the number in an id
extern char gModelPath[0x64];           // directory of the models, set by CSimple__SetModelPath, may be empty
}

#endif
