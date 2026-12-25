// CSuspensionBridge: construction, destruction and the table of model data that all bridges share.
#define OWNS_800A0A1C
#include "game/functions.h"
#include "game/chain.h"
#include "game/devices.h"
#include "game/entity.h"
#include "game/offset.h"

enum { kBridgeModels = 2 };     // bridges with 10 and with 15 boards

extern "C" {
extern S32 lbl_80405078;        // number of bridges, the last one frees the table
extern const char CSuspensionBridge__vtable[];
extern const char lbl_803674A0[];   // its vtable as an ActorInterface
extern const char lbl_80367480[];   // its vtable as an EventHandler

CSuspensionBridge* CSuspensionBridge__ctor(CSuspensionBridge* self);
void fn_800A1EA8();
void fn_800A1EAC();
}

// Not a constructor: BridgeCable::points, an array, would add a loop that the original does not have.
CSuspensionBridge* CSuspensionBridge__ctor(CSuspensionBridge* self)
{
    CSimple__ctor_TypeId((char*)self, (char*)kClass_SuspensionBridge);
    OFF(const char*, self, 0x190) = lbl_803674A0;
    OFF(const char*, self, 0x1AC) = lbl_80367480;
    OFF(const char*, self, 0x30) = CSuspensionBridge__vtable;
    int left = 1;
    do {} while (left-- != 0);      // the empty constructors of the two cables
    fn_800A1EA8();
    for (int i = 0; i < 2; i++) self->rails[i] = 0;
    if (!lbl_80405078) {
        lbl_8040507C = (BridgeModelInfo*)MemAlloc(kBridgeModels * sizeof(BridgeModelInfo), 8);
        for (int i = 0; i < kBridgeModels; i++) lbl_8040507C[i].ready = 0;
    }
    lbl_80405078++;
    return self;
}

CSuspensionBridge::~CSuspensionBridge()
{
    fn_800A1EAC();
    for (int i = 0; i < 2; i++) {
        if (rails[i]) {
            delete rails[i];
            rails[i] = 0;
        }
    }
    if (--lbl_80405078 == 0) {
        MemFree(lbl_8040507C);
        lbl_8040507C = 0;
    }
}

// Does nothing: called by the constructor.
void fn_800A1EA8() {}

// Does nothing: called by the destructor.
void fn_800A1EAC() {}
