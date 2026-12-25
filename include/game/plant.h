#ifndef GAME_PLANT_H
#define GAME_PLANT_H
// Plants whose leaves swing.
#include "port/types.h"
#include "game/check.h"
#include "math/vec.h"
#include "math/mtx.h"
#include "game/chain.h"
#include "game/simple.h"

class CAvatar;

// Tuning values with a second copy behind each: PlantParams__ApplyParameters compares the two to find a change.
struct PlantFloat {
    F32 value;
    F32 last;
};
struct PlantInt {
    S32 value;
    S32 last;
};
struct PlantVec {
    Vec3f value;
    Vec3f last;
};

class CPlant;
struct PlantUser {
    GP(CPlant) plant;
    GP(PlantUser) prev;             // 0x04, never set
    GP(PlantUser) next;             // 0x08
};
SIZE_CHECK(PlantUser, 0xC);

// How the plants of one model swing. Member names from the settings file.
struct PlantParams {
    GP(PlantParams) prev;           // never set
    GP(PlantParams) next;           // 0x04
    GP(PlantUser) users;            // 0x08
    char name[12];                  // 0x0C, from the model name
    S32 userCount;                  // 0x18
    PlantFloat iterationRate;       // 0x1C
    PlantFloat globalDamping;       // 0x24
    PlantInt freeSwinging;          // 0x2C
    PlantFloat baseMass;            // 0x34, the values of the first and of the last link of a chain
    PlantFloat tipMass;             // 0x3C
    PlantFloat baseNatFreq;         // 0x44
    PlantFloat tipNatFreq;          // 0x4C
    PlantFloat baseDampFact;        // 0x54
    PlantFloat tipDampFact;         // 0x5C
    PlantFloat baseDragCoeff;       // 0x64
    PlantFloat tipDragCoeff;        // 0x6C
    PlantInt boxActive;             // 0x74
    PlantInt boxDisplay;            // 0x7C
    PlantVec boxLocation;           // 0x84
    PlantVec boxRotation;           // 0x9C
    PlantVec boxExtent;             // 0xB4
    PlantFloat obbInflateTime;      // 0xCC
    PlantFloat constraintScale;     // 0xD4
    char touchedSound[16];          // 0xDC
};
SIZE_CHECK(PlantParams, 0xEC);
OFFSET_CHECK(PlantParams, boxLocation, 0x84);
OFFSET_CHECK(PlantParams, touchedSound, 0xDC);

// A plant whose leaves swing when something passes. Name from the debug print of the class sizes.
class CPlant : public CSimple {
public:
    GP(PlantParams) params;         // 0x40C
    Mtx33 trunkRotation;            // 0x410
    GP(Bone) trunk;                 // 0x434, the bone "Trunk", or the root of the first chain
    S32 hidden;                     // 0x438
    F32 plantScale;                 // 0x43C
    S32 outOfSight;                 // 0x440, the box inflates again when it is back
    F32 inflateTimeLeft;            // 0x444
    GP(CActor) toucher;             // 0x448
    F32 soundDelay;                 // 0x44C
    S32 showTrunkBox;               // 0x450, debug display
    S32 feathersDone;               // 0x454, for the present touch
    S32 settling;                   // 0x458, first update after the setup

    CPlant();                                                           // 0x8009C584
    virtual void DebugDraw(Contact* contact);                     // slot 3, 0x8009F958
    virtual const char* GetTypeName();                                  // slot 4, 0x8009FB94
    virtual void AppendInstanceName(char* text);                           // slot 5, 0x8009FBA0
    virtual ~CPlant();                                                  // slot 6, 0x8009C5F0
    virtual void UpdateModel();                                           // slot 12, 0x8009DD10
    virtual void Step(F32 dt);                                     // slot 15, 0x8018329C
    virtual void SetupChains();                                           // slot 18, 0x8009DC48
    virtual void AdjustInstanceMatrix();                                           // slot 21, 0x8009F374
    virtual int Setup();                                           // slot 45, 0x8009C65C
    virtual int GetCollisionUse();                                           // slot 55, 0x8009DCE8
};
SIZE_CHECK(CPlant, 0x45C);
OFFSET_CHECK(CPlant, trunk, 0x434);
OFFSET_CHECK(CPlant, toucher, 0x448);
#ifdef UNIT_COPIES       // see game/unit.h
inline void CPlant::Step(F32 dt) {}
#endif

extern "C" {
extern F32 gPlantFeatherDelay;                  // seconds until a plant may drop feathers again
extern GP(PlantParams) gPlantParams;            // list of all plant parameters
}

#endif
