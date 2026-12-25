#ifndef GAME_IMPACT_H
#define GAME_IMPACT_H
// Listeners for the impacts of rigid bodies, and the particles that an impact makes.
#include "port/types.h"
#include "math/vec.h"
#include "game/check.h"
#include "game/ring.h"
#include "game/surface_pairs.h"

class CActor;

// Something that is told about impacts. Name descriptive. vtable 0x8038B748
class ImpactListener {
public:
    virtual ~ImpactListener() {}                                // slot 0, 0x803090E4
    virtual void UnusedCallback1() = 0;                         // slots 1 and 2, no code calls them
    virtual void UnusedCallback2() = 0;
    // Speed along the normal and across it; 0 for an actor stands for the world.
    virtual void OnImpact(const Vec3f* pos, const Vec3f* normal, CActor* a, CActor* b, U8 surfaceA, U8 surfaceB,
        float speed, float slide) = 0;                          // slot 3
};

// Passes everything on to its listeners, which it owns. Name descriptive. vtable 0x8038B3C8
class ImpactListeners : public ImpactListener {
public:
    RingRef<ImpactListener> listeners;      // 0x04

    ImpactListeners();                                          // 0x802E7664
    // slot 0, the destructor that the compiler makes: 0x80307564
    static int Dropped1(float speed) { return speed > -0.001f && speed < 0.001f; }      // not in the game, only its constants are
    virtual void UnusedCallback1();                          // slot 1, 0x802E76E8
    virtual void UnusedCallback2();                          // slot 2, 0x802E7788
    virtual void OnImpact(const Vec3f* pos, const Vec3f* normal, CActor* a, CActor* b, U8 surfaceA, U8 surfaceB,
        float speed, float slide);                              // slot 3, 0x802E7828
};
SIZE_CHECK(ImpactListeners, 0xC);

// Particles of an impact, as the editor side of the table holds them (field name original).
struct CollPart {
    S32 effectID;
};

// Vtables 0x8038B2D8 and, for the table side, 0x8038B258. tables\SurfSurf.tbd, record type "CollPart".
// The cells of the table side have the type of the ids, but its edits have a CollPart.
class CollPartRecord : public SurfaceRecord, public RecordTable<U16> {
public:
    GP(U16) effectIDs;                      // 0x2C, one for every pair, 0xFFFF for none

    CollPartRecord();
    virtual ~CollPartRecord();
    virtual void AllocateCells(int count);
    virtual int ReadProperty(const char* name, int pair);
    virtual void WriteProperties(int pair);
    virtual void FreeCells();
    virtual void GetCellOf(int row, int column, U16* out);
    virtual void SetCellOf(int row, int column, const U16* v);
    virtual int Save(const char* name);
    virtual int AddName(const char* name, int isRow);
    virtual const char* GetTypeName();                          // 0x80307DEC, "CollPart"
    virtual int GetVersion();                                   // 0x80307DF8
    virtual void OnFirstChange();
};
SIZE_CHECK(CollPartRecord, 0x30);

extern "C" {
extern ImpactListeners gImpactListeners;        // the only one
extern CollPartRecord gCollPartRecord;             // its CollPart record
}

#endif
