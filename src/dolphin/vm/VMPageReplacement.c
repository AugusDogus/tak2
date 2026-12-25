// Adapted from mitsevox/mvp2005 (CC0); names from dbalatoni13/nfsmw (CC0)
#include <dolphin.h>
#include <dolphin/os.h>

#include "VMPrivate.h"

#define VM_PAGE_REPLACEMENT_LRU 0
#define VM_PAGE_REPLACEMENT_RANDOM 1

static BOOL firstSweep = TRUE; // fill every page once before any is replaced
static int policy = VM_PAGE_REPLACEMENT_RANDOM;
static u32 currentPage = 0;

u32 __VMGetPageToReplace(void) {
    if (policy == VM_PAGE_REPLACEMENT_LRU) {
        return __VMPageReplacementLRU();
    }
    if (policy == VM_PAGE_REPLACEMENT_RANDOM) {
        return __VMPageReplacementRandom();
    }
    return __VMPageReplacementFIFO();
}

u32 __VMPageReplacementLRU(void) {
    u32 startPage = currentPage;
    u32 page = 0;
    s32 unreferencedDirty = -1;
    s32 referencedClean = -1;
    s32 referencedDirty = -1;
    u32 virtualAddr;
    BOOL referenced;
    BOOL dirty;

    if (firstSweep == FALSE) {
        while (TRUE) {
            virtualAddr = VMBASEGetVirtualAddrFromPageInMRAM(currentPage);
            if (virtualAddr != 0 && VMBASEIsPageValid(virtualAddr) != FALSE) {
                referenced = VMBASEIsPageReferenced(virtualAddr);
                dirty = VMBASEIsPageDirty(virtualAddr);
                if (referenced == FALSE && dirty == FALSE && VMBASEIsPageLocked(currentPage) == FALSE) {
                    page = currentPage;
                    break;
                }
                if (referenced == FALSE && dirty != FALSE) {
                    if (unreferencedDirty < 0 && VMBASEIsPageLocked(currentPage) == FALSE) {
                        unreferencedDirty = currentPage;
                    }
                } else if (referenced != FALSE && dirty == FALSE) {
                    if (referencedClean < 0 && VMBASEIsPageLocked(currentPage) == FALSE) {
                        referencedClean = currentPage;
                    }
                } else {
                    if (referencedDirty < 0 && VMBASEIsPageLocked(currentPage) == FALSE) {
                        referencedDirty = currentPage;
                    }
                }
                if (referenced != FALSE) {
                    VMBASESetPageReferenced(virtualAddr, FALSE);
                }
                if (startPage == currentPage) {
                    if (unreferencedDirty >= 0) {
                        page = unreferencedDirty;
                    } else if (referencedClean >= 0) {
                        page = referencedClean;
                    } else if (referencedDirty >= 0) {
                        page = referencedDirty;
                    }
                    break;
                }
                currentPage++;
                if (currentPage >= __VMGetNumPagesInMRAM()) {
                    currentPage = 0;
                }
            } else {
                page = currentPage;
                break;
            }
        }
    } else {
        page = startPage;
    }
    currentPage++;
    if (currentPage >= __VMGetNumPagesInMRAM()) {
        firstSweep = FALSE;
        currentPage = 0;
    }
    return page;
}

u32 __VMPageReplacementRandom(void) {
    u32 page;

    do {
        if (firstSweep != FALSE) {
            page = currentPage++;
            if (currentPage >= __VMGetNumPagesInMRAM()) {
                firstSweep = FALSE;
                currentPage = 0;
            }
        } else {
            page = OSGetTick() % __VMGetNumPagesInMRAM();
        }
    } while (VMBASEIsPageLocked(page) != FALSE);
    return page;
}

u32 __VMPageReplacementFIFO(void) {
    u32 page;

    do {
        page = currentPage++;
        if (currentPage >= __VMGetNumPagesInMRAM()) {
            firstSweep = FALSE;
            currentPage = 0;
        }
    } while (VMBASEIsPageLocked(page) != FALSE);
    return page;
}
