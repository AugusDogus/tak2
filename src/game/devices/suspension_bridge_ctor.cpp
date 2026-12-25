// CSuspensionBridge: construction, destruction and the table of model data that all bridges share.
#include "game/functions.h"
#include "game/chain.h"
#include "game/devices.h"
#include "game/entity.h"

enum { kBridgeModels = 2 };     // bridges with 10 and with 15 boards

S32 gBridgeCount = 0;
GP(BridgeModelInfo) gBridgeModelInfo = 0;

CSuspensionBridge::CSuspensionBridge() : CSimple(kClass_SuspensionBridge[0])
{
    CSuspensionBridge__OnConstructed();
    for (int i = 0; i < 2; i++) rails[i] = 0;
    if (!gBridgeCount) {
        gBridgeModelInfo = (BridgeModelInfo*)MemAlloc(kBridgeModels * sizeof(BridgeModelInfo), 8);
        for (int i = 0; i < kBridgeModels; i++) gBridgeModelInfo[i].ready = 0;
    }
    gBridgeCount++;
}

CSuspensionBridge::~CSuspensionBridge()
{
    CSuspensionBridge__OnDestroyed();
    for (int i = 0; i < 2; i++) {
        if (rails[i]) {
            delete rails[i];
            rails[i] = 0;
        }
    }
    if (--gBridgeCount == 0) {
        MemFree(gBridgeModelInfo);
        gBridgeModelInfo = 0;
    }
}

// Does nothing: called by the constructor.
void CSuspensionBridge__OnConstructed() {}

// Does nothing: called by the destructor.
void CSuspensionBridge__OnDestroyed() {}
