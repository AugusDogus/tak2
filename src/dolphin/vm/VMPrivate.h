// Internal declarations of the VM library. Adapted from mitsevox/mvp2005 (CC0); names from dbalatoni13/nfsmw (CC0).
#ifndef _DOLPHIN_VM_VMPRIVATE_H_
#define _DOLPHIN_VM_VMPRIVATE_H_

#include <dolphin.h>

#include "VMBase.h"

#define VM_PAGE_SIZE 0x1000
#define VM_PAGE_SHIFT 12
#define VM_PAGE_MASK 0x1FFF // index of a page within the virtual address space

typedef void (*VMLogStatsCallback)(u32 virtualAddr, u32 physicalAddr, u32 pageNumber, u32 pageMissLatency, BOOL pageSwappedOut);

// VM.c
void VMInit(u32 sizeVMMainMemory, u32 baseVMARAM, u32 sizeVMARAM);
void VMSetLogStatsCallback(VMLogStatsCallback callback);
u32 __VMGetNumPagesInMRAM(void);
u32 VMGetARAMSize(void);
u32 VMGetARAMBase(void);
void __VMAllocMRAMSwapSpace(void);
void __VMSwapPageIn(u32 virtualAddr);

// VMPageReplacement.c
u32 __VMGetPageToReplace(void);
u32 __VMPageReplacementLRU(void);
u32 __VMPageReplacementRandom(void);
u32 __VMPageReplacementFIFO(void);

// VMMapping.c
BOOL VMAlloc(u32 virtualAddr, u32 size);
u32 __VMTranslateVMPageToARAMPage(u32 virtualAddr);
BOOL __VMDoesMappingExist(u32 virtualAddr);
void __VMMappingErrorAlert(u32 virtualAddr);
void __VMSetARAMPageAsDirty(u32 virtualAddr);
BOOL __VMIsARAMPageDirty(u32 virtualAddr);
void __VMAllocVirtualToARAMLUT(void);
void __VMAllocARAMToVirtualLUT(void);

// ar.c
u16 __ARGetInterruptStatus(void);
void __ARClearInterrupt(void);

#endif
