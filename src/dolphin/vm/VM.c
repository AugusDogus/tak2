// Adapted from mitsevox/mvp2005 (CC0); names from dbalatoni13/nfsmw (CC0)
#include <dolphin.h>
#include <dolphin/ar.h>
#include <dolphin/os.h>

#include "VMPrivate.h"

static u32 sizeOfMRAM = 0;
static u32 baseOfMRAM = 0;
static u32 baseOfARAM = 0x4000;
static u32 sizeOfARAM = 0;
static u32 numPagesInMRAM = 0;
static VMLogStatsCallback logStatsCallback = NULL;
static BOOL initialized = FALSE;
u32 __VMUnused = 0; // the name is unknown: retail has room for one more variable, which nothing refers to (FORCEACTIVE in ldscript.lcf)

void VMInit(u32 sizeVMMainMemory, u32 baseVMARAM, u32 sizeVMARAM) {
    BOOL enabled;

    if (initialized == FALSE) {
        enabled = OSDisableInterrupts();
        initialized = TRUE;
        baseOfARAM = baseVMARAM;
        sizeOfARAM = sizeVMARAM;
        sizeOfMRAM = sizeVMMainMemory;
        numPagesInMRAM = sizeVMMainMemory >> VM_PAGE_SHIFT;
        VMBASEInit(__VMSwapPageIn);
        __VMAllocVirtualToARAMLUT();
        __VMAllocARAMToVirtualLUT();
        __VMAllocMRAMSwapSpace();
        OSRestoreInterrupts(enabled);
    }
}

void VMSetLogStatsCallback(VMLogStatsCallback callback) {
    logStatsCallback = callback;
}

u32 __VMGetNumPagesInMRAM(void) {
    return numPagesInMRAM;
}

u32 VMGetARAMSize(void) {
    return sizeOfARAM;
}

u32 VMGetARAMBase(void) {
    return baseOfARAM;
}

void __VMAllocMRAMSwapSpace(void) {
    baseOfMRAM = (u32)OSGetArenaLo();
    OSSetArenaLo((void*)(baseOfMRAM + sizeOfMRAM));
}

// Page fault handler
void __VMSwapPageIn(u32 virtualAddr) {
    u32 startTime;
    u32 physicalAddr;
    BOOL swappedOut;
    u32 pageInMRAM;
    u32 virtualPage;
    int interruptStatus;
    BOOL enabled;
    u32 oldVirtualPage;

    startTime = OSTicksToMicroseconds(OSGetTime());
    virtualPage = virtualAddr & 0xFFFFF000;
    swappedOut = FALSE;
    pageInMRAM = __VMGetPageToReplace();
    physicalAddr = baseOfMRAM + (pageInMRAM << VM_PAGE_SHIFT);
    oldVirtualPage = VMBASEGetVirtualAddrFromPageInMRAM(pageInMRAM);
    enabled = OSDisableInterrupts();
    while (ARGetDMAStatus() != 0) {
    }
    interruptStatus = __ARGetInterruptStatus();
    if (oldVirtualPage != 0) {
        if (VMBASEIsPageDirty(oldVirtualPage) != FALSE) {
            __VMSetARAMPageAsDirty(oldVirtualPage);
            swappedOut = TRUE;
            DCFlushRange((void*)physicalAddr, VM_PAGE_SIZE);
            ARStartDMA(ARAM_DIR_MRAM_TO_ARAM, physicalAddr, __VMTranslateVMPageToARAMPage(oldVirtualPage), VM_PAGE_SIZE);
            while (ARGetDMAStatus() != 0) {
            }
        }
        VMBASEClearPageTableEntry(oldVirtualPage, pageInMRAM);
    }
    if (__VMIsARAMPageDirty(virtualPage) != FALSE) {
        ARStartDMA(ARAM_DIR_ARAM_TO_MRAM, physicalAddr, __VMTranslateVMPageToARAMPage(virtualPage), VM_PAGE_SIZE);
        while (ARGetDMAStatus() != 0) {
        }
        DCInvalidateRange((void*)physicalAddr, VM_PAGE_SIZE);
        ICInvalidateRange((void*)physicalAddr, VM_PAGE_SIZE);
    } else if (__VMDoesMappingExist(virtualPage) == FALSE) {
        __VMMappingErrorAlert(virtualPage);
    }
    if (interruptStatus == 0) {
        __ARClearInterrupt();
    }
    VMBASESetPageTableEntry(virtualPage, physicalAddr, pageInMRAM);
    OSRestoreInterrupts(enabled);
    if (logStatsCallback != NULL) {
        logStatsCallback(virtualAddr, physicalAddr, pageInMRAM, (u32)OSTicksToMicroseconds(OSGetTime()) - startTime, swappedOut);
    }
}
