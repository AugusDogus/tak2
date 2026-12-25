// Written for this project (GPL-3.0) from the retail code; mitsevox/mvp2005 (CC0) has an equivalent. Names from dbalatoni13/nfsmw (CC0)
#include <dolphin.h>
#include <dolphin/os.h>

#include "VMBase.h"

#define VM_PAGE_SIZE 0x1000
#define PAGE_TABLE_SIZE 0x10000
// Enough for 16 MB of main memory
#define LOCKED_PAGE_TABLE_SIZE 0x1000
#define REVERSE_PAGE_TABLE_SIZE 0x4000

#define PTE_VALID 0x80000000
#define PTE_REFERENCED 0x100

#define EXCEPTION_VECTOR_DSI 0x300
#define EXCEPTION_VECTOR_ISI 0x400
#define BRANCH_INSTRUCTION 0x48000000

static u32 pageTable = 0;
static u32 reversePageTable = 0; // virtual address of each main memory page
static u8* lockedPageTable = NULL; // a byte for each main memory page
static VMBASESwapPageCallback swapPageCallback = NULL;
static BOOL initialized = FALSE;
static u32 originalSR7 = 0;
static u32 originalSDR1 = 0;

void __VMBASEClearPageFromTLB(u32 virtualAddr);
void __VMBASESetVirtualAddressForPageInMRAM(u32 pageInMRAM, u32 virtualAddr);
void __VMBASESetSwapPageCallback(VMBASESwapPageCallback callback);
void __VMBASEInitPageTable(void);
void __VMBASEInitLockedPageTable(void);
void __VMBASEInitReversePageTable(void);
void __VMBASEInvalidatePageTable(void);
void __VMBASEInvalidateLockedPageTable(void);
void __VMBASEInvalidateReversePageTable(void);
u32* __VMBASEVirtualAddrToPageTableAddr(u32 virtualAddr);
void __VMBASEInvalidateEntireTLB(void);
void __VMBASESetupVMRegisters(void);
static void __VMBASESetupSDR1(u32 msr, u32 sdr1, u32 unused);
void __VMBASESetupVMRegisters_SetSDR1(void);
void __VMBASESetupVMRegisters_End(void);
void __VMBASESetupExceptionHandlers(void);
static void __VMBASEDSIExceptionHandler(void);
void __VMBASEDSIExceptionHandler_SetOriginalInstruction(void);
void __VMBASEDSIExceptionHandler_SetBranchBack(void);
void __VMBASEDSIServiceExceptionPrep(void);
void __VMBASEDSIServiceException(OSContext* context, u32 dar);
static void __VMBASEISIExceptionHandler(void);
void __VMBASEISIExceptionHandler_SetOriginalInstruction(void);
void __VMBASEISIExceptionHandler_SetBranchBack(void);
void __VMBASEISIServiceExceptionPrep(void);
void __VMBASEISIServiceException(OSContext* context);

void VMBASEInit(VMBASESwapPageCallback callback) {
    BOOL enabled;
    u32 gap;

    if (initialized == FALSE) {
        enabled = OSDisableInterrupts();
        initialized = TRUE;
        __VMBASESetSwapPageCallback(callback);
        // The page table is aligned to its size: put what fits into the gap before it.
        gap = PAGE_TABLE_SIZE - ((u32)OSGetArenaLo() & (PAGE_TABLE_SIZE - 1));
        if (gap >= 0x5000) {
            __VMBASEInitLockedPageTable();
            __VMBASEInitReversePageTable();
            __VMBASEInitPageTable();
        } else if (gap >= 0x4000) {
            __VMBASEInitReversePageTable();
            __VMBASEInitPageTable();
            __VMBASEInitLockedPageTable();
        } else if (gap >= 0x1000) {
            __VMBASEInitLockedPageTable();
            __VMBASEInitPageTable();
            __VMBASEInitReversePageTable();
        } else {
            __VMBASEInitPageTable();
            __VMBASEInitLockedPageTable();
            __VMBASEInitReversePageTable();
        }
        __VMBASESetupExceptionHandlers();
        __VMBASESetupVMRegisters();
        __VMBASEInvalidateEntireTLB();
        OSRestoreInterrupts(enabled);
    }
}

void VMBASESetPageTableEntry(u32 virtualAddr, u32 physicalAddr, u32 pageInMRAM) {
    u32* entry = __VMBASEVirtualAddrToPageTableAddr(virtualAddr);
    BOOL enabled = OSDisableInterrupts();

    entry[0] = PTE_VALID | ((virtualAddr >> 22) & 0x3F);
    entry[1] = physicalAddr & 0x0FFFF000;
    DCStoreRange(entry, 8);
    __VMBASEClearPageFromTLB(virtualAddr);
    __VMBASESetVirtualAddressForPageInMRAM(pageInMRAM, virtualAddr);
    OSRestoreInterrupts(enabled);
}

void VMBASEClearPageTableEntry(u32 virtualAddr, u32 pageInMRAM) {
    BOOL enabled = OSDisableInterrupts();
    u32* entry = __VMBASEVirtualAddrToPageTableAddr(virtualAddr);

    entry[0] = 0;
    entry[1] = 0;
    DCStoreRange(entry, 8);
    __VMBASEClearPageFromTLB(virtualAddr);
    __VMBASESetVirtualAddressForPageInMRAM(pageInMRAM, 0);
    VMBASESetPageLocked(pageInMRAM, FALSE);
    OSRestoreInterrupts(enabled);
}

BOOL VMBASEIsPageValid(u32 virtualAddr) {
    return __VMBASEVirtualAddrToPageTableAddr(virtualAddr)[0] >> 31;
}

BOOL VMBASEIsPageReferenced(u32 virtualAddr) {
    return (__VMBASEVirtualAddrToPageTableAddr(virtualAddr)[1] >> 8) & 1;
}

BOOL VMBASEIsPageDirty(u32 virtualAddr) {
    return (__VMBASEVirtualAddrToPageTableAddr(virtualAddr)[1] >> 7) & 1;
}

void VMBASESetPageReferenced(u32 virtualAddr, BOOL referenced) {
    BOOL enabled = OSDisableInterrupts();
    u32* entry = __VMBASEVirtualAddrToPageTableAddr(virtualAddr);

    if (referenced) {
        entry[1] |= PTE_REFERENCED;
    } else {
        entry[1] &= ~PTE_REFERENCED;
    }
    DCStoreRange(&entry[1], 4);
    __VMBASEClearPageFromTLB(virtualAddr);
    OSRestoreInterrupts(enabled);
}

void __VMBASEClearPageFromTLB(register u32 virtualAddr) {
    register u32 page = virtualAddr & 0x3F000;

    asm {
        tlbsync
        tlbie page
    }
}

u32 VMBASEGetVirtualAddrFromPageInMRAM(u32 pageInMRAM) {
    return ((u32*)reversePageTable)[pageInMRAM];
}

void __VMBASESetVirtualAddressForPageInMRAM(u32 pageInMRAM, u32 virtualAddr) {
    ((u32*)reversePageTable)[pageInMRAM] = virtualAddr;
}

BOOL VMBASEIsPageLocked(u32 pageInMRAM) {
    return lockedPageTable[pageInMRAM];
}

void VMBASESetPageLocked(u32 pageInMRAM, BOOL locked) {
    if (locked) {
        lockedPageTable[pageInMRAM] = TRUE;
    } else {
        lockedPageTable[pageInMRAM] = FALSE;
    }
}

void __VMBASESetSwapPageCallback(VMBASESwapPageCallback callback) {
    swapPageCallback = callback;
}

void __VMBASEInitPageTable(void) {
    u32 arenaLo = (u32)OSGetArenaLo();

    pageTable = arenaLo + PAGE_TABLE_SIZE - (arenaLo & (PAGE_TABLE_SIZE - 1));
    OSSetArenaLo((void*)(pageTable + PAGE_TABLE_SIZE));
    __VMBASEInvalidatePageTable();
}

void __VMBASEInitLockedPageTable(void) {
    lockedPageTable = (u8*)OSGetArenaLo();
    OSSetArenaLo(lockedPageTable + LOCKED_PAGE_TABLE_SIZE);
    __VMBASEInvalidateLockedPageTable();
}

void __VMBASEInitReversePageTable(void) {
    reversePageTable = (u32)OSGetArenaLo();
    OSSetArenaLo((void*)(reversePageTable + REVERSE_PAGE_TABLE_SIZE));
    __VMBASEInvalidateReversePageTable();
}

void __VMBASEInvalidatePageTable(void) {
    BOOL enabled = OSDisableInterrupts();
    u32 size = PAGE_TABLE_SIZE;
    u32 i;

    for (i = 0; i < size; i += 8) {
        *(u32*)(pageTable + i) = 0;
        *(u32*)(pageTable + i + 4) = 0;
    }
    DCStoreRange((void*)pageTable, PAGE_TABLE_SIZE);
    __VMBASEInvalidateEntireTLB();
    OSRestoreInterrupts(enabled);
}

void __VMBASEInvalidateLockedPageTable(void) {
    u32 i;

    for (i = 0; i < LOCKED_PAGE_TABLE_SIZE; i++) {
        *(u8*)((u32)lockedPageTable + i) = FALSE;
    }
}

void __VMBASEInvalidateReversePageTable(void) {
    u32 i;

    for (i = 0; i < REVERSE_PAGE_TABLE_SIZE; i += 4) {
        *(u32*)(reversePageTable + i) = 0;
    }
}

u32* __VMBASEVirtualAddrToPageTableAddr(u32 virtualAddr) {
    u32 group = (virtualAddr >> 12) & 0x3FF;
    u32 index = (virtualAddr >> 22) & 7;

    return (u32*)(pageTable | (group << 6) | (index << 3));
}

void __VMBASEInvalidateEntireTLB(void) {
    register u32 page = 0;
    u32 i;

    asm { tlbsync }
    for (i = 0; i < 64; i++) {
        asm { tlbie page }
        page += VM_PAGE_SIZE;
    }
}

void __VMBASESetupVMRegisters(void) {
    register u32 sr7;
    register u32 zero = 0;
    register u32 msr;
    register u32 sdr1;

    asm {
        mfsr sr7, 7
        mtsr 7, zero
    }
    originalSR7 = sr7;
    asm {
        mfmsr msr
        mfsdr1 sdr1
    }
    originalSDR1 = sdr1;
    sdr1 = (sdr1 & 0xFFFF) + (pageTable & 0x7FFF0000);
    __VMBASESetupSDR1(msr & ~0x30, sdr1, 0);
}

// Turns address translation off while it changes SDR1.
// clang-format off
static asm void __VMBASESetupSDR1(register u32 msr, register u32 sdr1, register u32 unused) {
    nofralloc
    mtsrr1 msr
    lis r5, __VMBASESetupVMRegisters_SetSDR1@ha
    addi r5, r5, __VMBASESetupVMRegisters_SetSDR1@l
    clrlwi r5, r5, 1
    mtsrr0 r5
    rfi
entry __VMBASESetupVMRegisters_SetSDR1
    sync
    mtsdr1 sdr1
    sync
    mfmsr r3
    ori r3, r3, 0x30
    mtsrr1 r3
    lis r5, __VMBASESetupVMRegisters_End@ha
    addi r5, r5, __VMBASESetupVMRegisters_End@l
    mtsrr0 r5
    rfi
entry __VMBASESetupVMRegisters_End
    nop
    blr
}
// clang-format on

static inline void InvalidateICacheBlock(register void* address, register u32 offset) {
    asm {
        isync
        icbi address, offset
    }
}

#define INVALIDATE_INSTRUCTION(address)      \
    DCFlushRangeNoSync((void*)(address), 4); \
    __sync();                                \
    InvalidateICacheBlock((void*)(address), 0)

void __VMBASESetupExceptionHandlers(void) {
    u32* address;
    u32 original;
    u32 offset;
    u32 backOffset;

    original = *(u32*)OSPhysicalToCached(EXCEPTION_VECTOR_DSI);
    offset = OSCachedToPhysical(__VMBASEDSIExceptionHandler);
    offset -= EXCEPTION_VECTOR_DSI;
    *(u32*)OSPhysicalToCached(EXCEPTION_VECTOR_DSI) = BRANCH_INSTRUCTION | offset;
    INVALIDATE_INSTRUCTION(OSPhysicalToCached(EXCEPTION_VECTOR_DSI));
    address = (u32*)__VMBASEDSIExceptionHandler_SetOriginalInstruction;
    *address = original;
    INVALIDATE_INSTRUCTION(address);
    address = (u32*)__VMBASEDSIExceptionHandler_SetBranchBack;
    backOffset = OSCachedToPhysical(address);
    backOffset -= EXCEPTION_VECTOR_DSI + 4;
    *address = BRANCH_INSTRUCTION | (-backOffset & 0x03FFFFFF);
    INVALIDATE_INSTRUCTION(address);

    original = *(u32*)OSPhysicalToCached(EXCEPTION_VECTOR_ISI);
    offset = OSCachedToPhysical(__VMBASEISIExceptionHandler);
    offset -= EXCEPTION_VECTOR_ISI;
    *(u32*)OSPhysicalToCached(EXCEPTION_VECTOR_ISI) = BRANCH_INSTRUCTION | offset;
    INVALIDATE_INSTRUCTION(OSPhysicalToCached(EXCEPTION_VECTOR_ISI));
    address = (u32*)__VMBASEISIExceptionHandler_SetOriginalInstruction;
    *address = original;
    INVALIDATE_INSTRUCTION(address);
    address = (u32*)__VMBASEISIExceptionHandler_SetBranchBack;
    backOffset = OSCachedToPhysical(address);
    backOffset -= EXCEPTION_VECTOR_ISI + 4;
    *address = BRANCH_INSTRUCTION | (-backOffset & 0x03FFFFFF);
    INVALIDATE_INSTRUCTION(address);
}

// The handlers run in place of the first instruction of the DSI and ISI vectors, with translation off. A page fault
// in 0x7E000000 to 0x7FFFFFFF is served here, anything else continues with the original vector.
// clang-format off
#define EXCEPTION_HANDLER(mfaddress, mfstatus, prep, setOriginalInstruction, setBranchBack) \
    nofralloc;                                                                              \
    mtsprg 0, r4;                                                                           \
    mtsprg 1, r5;                                                                           \
    mtsprg 2, r6;                                                                           \
    mfcr r4;                                                                                \
    mtsprg 3, r4;                                                                           \
    mfaddress r5;                                                                           \
    li r6, 0x7E;                                                                            \
    slwi r6, r6, 24;                                                                        \
    cmplw r5, r6;                                                                           \
    blt notHandled;                                                                         \
    mfaddress r5;                                                                           \
    li r6, 0x80;                                                                            \
    slwi r6, r6, 24;                                                                        \
    cmplw r5, r6;                                                                           \
    bge notHandled;                                                                         \
    mfstatus r5;                                                                            \
    rlwinm r6, r5, 0, 1, 1;                                                                 \
    cmplwi r6, 0;                                                                           \
    beq notHandled;                                                                         \
    mfsprg r4, 3;                                                                           \
    mtcrf 0xFF, r4;                                                                         \
    mfsprg r4, 0;                                                                           \
    mfsprg r5, 1;                                                                           \
    mfsprg r6, 2;                                                                           \
    mtsprg 0, r4;                                                                           \
    lwz r4, 0xC0(r0);                                                                       \
    stw r3, OSContext.gpr[3](r4);                                                           \
    mfsprg r3, 0;                                                                           \
    stw r3, OSContext.gpr[4](r4);                                                           \
    stw r5, OSContext.gpr[5](r4);                                                           \
    lhz r3, OSContext.state(r4);                                                            \
    ori r3, r3, OS_CONTEXT_STATE_EXC;                                                       \
    sth r3, OSContext.state(r4);                                                            \
    mfcr r3;                                                                                \
    stw r3, OSContext.cr(r4);                                                               \
    mflr r3;                                                                                \
    stw r3, OSContext.lr(r4);                                                               \
    mfctr r3;                                                                               \
    stw r3, OSContext.ctr(r4);                                                              \
    mfxer r3;                                                                               \
    stw r3, OSContext.xer(r4);                                                              \
    mfsrr0 r3;                                                                              \
    stw r3, OSContext.srr0(r4);                                                             \
    mfsrr1 r3;                                                                              \
    stw r3, OSContext.srr1(r4);                                                             \
    mr r5, r3;                                                                              \
    mfmsr r3;                                                                               \
    ori r3, r3, 0x30;                                                                       \
    mtsrr1 r3;                                                                              \
    lwz r3, 0xD4(r0);                                                                       \
    lis r5, prep@ha;                                                                        \
    addi r5, r5, prep@l;                                                                    \
    mtsrr0 r5;                                                                              \
    rfi;                                                                                    \
notHandled:                                                                                 \
    mfsprg r4, 3;                                                                           \
    mtcrf 0xFF, r4;                                                                         \
    mfsprg r4, 0;                                                                           \
    mfsprg r5, 1;                                                                           \
    mfsprg r6, 2;                                                                           \
    entry setOriginalInstruction;                                                           \
    nop;                                                                                    \
    entry setBranchBack;                                                                    \
    nop;

#define SAVE_CONTEXT(context)             \
    stw r0, OSContext.gpr[0](context);    \
    stw r1, OSContext.gpr[1](context);    \
    stw r2, OSContext.gpr[2](context);    \
    stmw r6, OSContext.gpr[6](context);   \
    mfspr r0, GQR1;                       \
    stw r0, OSContext.gqr[1](context);    \
    mfspr r0, GQR2;                       \
    stw r0, OSContext.gqr[2](context);    \
    mfspr r0, GQR3;                       \
    stw r0, OSContext.gqr[3](context);    \
    mfspr r0, GQR4;                       \
    stw r0, OSContext.gqr[4](context);    \
    mfspr r0, GQR5;                       \
    stw r0, OSContext.gqr[5](context);    \
    mfspr r0, GQR6;                       \
    stw r0, OSContext.gqr[6](context);    \
    mfspr r0, GQR7;                       \
    stw r0, OSContext.gqr[7](context);

static asm void __VMBASEDSIExceptionHandler(void) {
    EXCEPTION_HANDLER(mfdar, mfdsisr, __VMBASEDSIServiceExceptionPrep,
                      __VMBASEDSIExceptionHandler_SetOriginalInstruction, __VMBASEDSIExceptionHandler_SetBranchBack)
}

asm void __VMBASEDSIServiceExceptionPrep(void) {
    nofralloc
    SAVE_CONTEXT(r3)
    mfdar r4
    b __VMBASEDSIServiceException
}
// clang-format on

void __VMBASEDSIServiceException(OSContext* context, u32 dar) {
    OSContext exceptionContext;

    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);
    swapPageCallback(dar);
    OSSetCurrentContext(context);
    OSLoadContext(context);
}

// clang-format off
static asm void __VMBASEISIExceptionHandler(void) {
    EXCEPTION_HANDLER(mfsrr0, mfsrr1, __VMBASEISIServiceExceptionPrep,
                      __VMBASEISIExceptionHandler_SetOriginalInstruction, __VMBASEISIExceptionHandler_SetBranchBack)
}

asm void __VMBASEISIServiceExceptionPrep(void) {
    nofralloc
    SAVE_CONTEXT(r3)
    b __VMBASEISIServiceException
}
// clang-format on

void __VMBASEISIServiceException(OSContext* context) {
    OSContext exceptionContext;

    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);
    swapPageCallback(context->srr0);
    OSSetCurrentContext(context);
    OSLoadContext(context);
}
