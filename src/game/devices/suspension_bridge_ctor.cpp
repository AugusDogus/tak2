// CSuspensionBridge: construction, destruction and the table of model data that all bridges share.
#include "game/functions.h"
#include "game/chain.h"
#include "game/devices.h"
#include "game/entity.h"

enum { kBridgeModels = 2 };     // bridges with 10 and with 15 boards

CSuspensionBridge::CSuspensionBridge() : CSimple(kClass_SuspensionBridge[0])
{
    fn_800A1EA8();
    for (int i = 0; i < 2; i++) rails[i] = 0;
    if (!lbl_80405078) {
        lbl_8040507C = (BridgeModelInfo*)MemAlloc(kBridgeModels * sizeof(BridgeModelInfo), 8);
        for (int i = 0; i < kBridgeModels; i++) lbl_8040507C[i].ready = 0;
    }
    lbl_80405078++;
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
