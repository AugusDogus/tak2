// Adapted from mitsevox/mvp2005 (CC0); names from dbalatoni13/nfsmw (CC0)
#include <dolphin.h>
#include <dolphin/os.h>
#include <stdio.h>

#include "VMPrivate.h"

#define VIRTUAL_TO_ARAM_LUT_SIZE 0x8000
#define ARAM_TO_VIRTUAL_LUT_SIZE 0x4000
#define ARAM_PAGE_DIRTY 0x80000000

static u32* aramToVirtualLUT = NULL; // virtual address of each ARAM page
static u32* virtualToARAMLUT = NULL; // ARAM address of each virtual page, and its dirty bit
static u32 sizeAllocated = 0;
static u32 lastARAMPage = 0;

BOOL VMAlloc(u32 virtualAddr, u32 size) {
    u32 firstPage;
    u32 endPage;
    u32 offset;
    u32 pageAddr;

    firstPage = VMGetARAMBase() >> VM_PAGE_SHIFT;
    endPage = firstPage + (VMGetARAMSize() >> VM_PAGE_SHIFT);
    if (lastARAMPage < firstPage) {
        lastARAMPage = firstPage;
    }
    if (sizeAllocated + size > VMGetARAMSize()) {
        return FALSE;
    }
    for (offset = 0; offset < size; offset += VM_PAGE_SIZE) {
        pageAddr = virtualAddr + offset;
        do {
            lastARAMPage++;
            if (lastARAMPage >= endPage) {
                lastARAMPage = firstPage;
            }
        } while (aramToVirtualLUT[lastARAMPage] != 0);
        aramToVirtualLUT[lastARAMPage] = pageAddr;
        virtualToARAMLUT[(pageAddr >> VM_PAGE_SHIFT) & VM_PAGE_MASK] = lastARAMPage << VM_PAGE_SHIFT;
        sizeAllocated += VM_PAGE_SIZE;
    }
    return TRUE;
}

u32 __VMTranslateVMPageToARAMPage(u32 virtualAddr) {
    u32 aramAddr = virtualToARAMLUT[(virtualAddr >> VM_PAGE_SHIFT) & VM_PAGE_MASK] & ~ARAM_PAGE_DIRTY;

    if (aramAddr != 0) {
        return aramAddr;
    }
    __VMMappingErrorAlert(virtualAddr);
    return 0;
}

BOOL __VMDoesMappingExist(u32 virtualAddr) {
    return (virtualToARAMLUT[(virtualAddr >> VM_PAGE_SHIFT) & VM_PAGE_MASK] & ~ARAM_PAGE_DIRTY) != 0;
}

void __VMMappingErrorAlert(u32 virtualAddr) {
    char message[1024];

    sprintf(message, "Virtual address (%x) has not been allocated. Call VMAlloc on virtual address ranges before using them.", virtualAddr);
    PPCHalt();
}

void __VMSetARAMPageAsDirty(u32 virtualAddr) {
    virtualToARAMLUT[(virtualAddr >> VM_PAGE_SHIFT) & VM_PAGE_MASK] |= ARAM_PAGE_DIRTY;
}

BOOL __VMIsARAMPageDirty(u32 virtualAddr) {
    return virtualToARAMLUT[(virtualAddr >> VM_PAGE_SHIFT) & VM_PAGE_MASK] >> 31;
}

// The copy of the result keeps the pointer in r4, as in retail.
static inline void* GetArenaLo(void) {
    return OSGetArenaLo();
}

void __VMAllocVirtualToARAMLUT(void) {
    u32 i;
    u32* base;

    base = (u32*)GetArenaLo();
    virtualToARAMLUT = base;
    OSSetArenaLo(base + VIRTUAL_TO_ARAM_LUT_SIZE / sizeof(u32));
    for (i = 0; i < VIRTUAL_TO_ARAM_LUT_SIZE; i += sizeof(u32)) {
        *(u32*)((u8*)virtualToARAMLUT + i) = 0;
    }
}

void __VMAllocARAMToVirtualLUT(void) {
    u32 i;

    aramToVirtualLUT = (u32*)OSGetArenaLo();
    OSSetArenaLo((void*)((u32)aramToVirtualLUT + ARAM_TO_VIRTUAL_LUT_SIZE));
    for (i = 0; i < ARAM_TO_VIRTUAL_LUT_SIZE; i += sizeof(u32)) {
        *(u32*)((u8*)aramToVirtualLUT + i) = 0;
    }
}
