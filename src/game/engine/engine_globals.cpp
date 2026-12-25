// Construction of the event system, the load context and the shared random generator before main, and some small inline
// functions of the classes in this part of the engine.
#define OWNS_801CDDE0
#include "game/functions.h"
#include "game/collision.h"
#include "game/events.h"
#include "game/files.h"
#include "game/variables.h"

// Class that only fn_801CA374 deletes; the game never creates one. Vtable 0x8037B9A0, descriptive name.
class UnusedOwnedObject {
public:
    char unk_00[0x24];
    // vtable pointer at 0x24

    virtual ~UnusedOwnedObject();
};

enum { kDefaultInitPriority = 0xFFFF };

extern "C" {
extern S32 lbl_80405F88;            // seed of the shared random generator
S32* Rand__Construct(S32* seed, int value);

// The function g++ makes for the globals of a file: constructors if `construct` is set, else destructors.
void EngineGlobals__ConstructOrDestroyStatics(int construct, int priority) {
    if (priority != kDefaultInitPriority) return;
    if (construct) {
        EventNameRegistry__Construct((char*)&lbl_803D5328);
        CEventDispatcher__Construct(&gEvents);
        LoadContext__Construct(&gDataPath);
        Rand__Construct(&lbl_80405F88, -1);
    } else {
        LoadContext__Destroy((char*)&gDataPath, 2);
        CEventDispatcher__Destroy(&gEvents, 2);
    }
}
}

UnusedOwnedObject::~UnusedOwnedObject() {}

// NameTable::FormatHeader: there is no header.
extern "C" int NameTable__FormatHeader(NameTable* table, char* buf, int size) { return 0; }

const char* NameTable::FormatRow(int i, char* buf, int size) { return GetEntryName(i); }

void TuningTable::Register() {}

extern "C" {
// Called before main and at the end of the program.
void EngineGlobals__ConstructStatics() { EngineGlobals__ConstructOrDestroyStatics(1, kDefaultInitPriority); }
void EngineGlobals__DestroyStatics() { EngineGlobals__ConstructOrDestroyStatics(0, kDefaultInitPriority); }
}
