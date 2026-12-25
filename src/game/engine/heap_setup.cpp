// Memory manager, first part: printing of blocks, the pool of heap headers, and statistics.
#include "game/functions.h"
#include "game/heap.h"
#include "newlib/stdarg.h"

enum {
    kHeapCount = 4,
    kHexTextCount = 4,
    kMaxIndent = 10
};

S32 gHeapAlwaysZero = 0;                               // always 0
MemHeap::TakeFunc kHeapTakeFunctions[2] = {
    MemHeap__TakeFromBack,                          // from the back of a free block
    MemHeap__TakeFromFront
};
MemHeap::FindFunc kHeapFindFunctions[5] = {
    MemHeap__FindFirstFit,
    MemHeap__FindBestFit,
    MemHeap__FindLastFit,
    MemHeap__FindFirstFitAlt,
    MemHeap__FindLastFitAlt
};
S32 gHeapFindFlags[5] = { 0, 0, 0, 0, 1 };          // one per search function, not used
MemHeap* gCurMemPool;                               // MemAlloc takes memory from this heap
MemHeap* gFreeMemPools;                             // unused headers
MemHeap* gMemPoolList;                              // heaps in use
MemHeap gHeapHeaders[kHeapCount];                   // the heap headers
char gHeapMutex[0x18];                              // OSMutex
char gHexTexts[kHexTextCount][9] = { "00000000", "00000000", "00000000", "00000000" };
S32 gNextHexText = 0;                               // next of the texts of MemHeap__FormatHex

extern "C" {
char* __builtin_saveregs();                         // with this type va_start copies in place, without a call of memcpy

// Prints one line about a block: a text in the given color (an escape sequence), address, size and alignment. indent: 0 to 10.
void MemHeap__PrintBlock(int indent, MemBlock* block, const char* color, const char* format, ...) {
    char text[1000];
    char spaces[kMaxIndent + 1] = "          ";
    va_list args;
    va_start(args, format);
    vsprintf(text, format, args);
    spaces[indent] = 0;
    DebugPrintf("%s%s%s [0x%s (%d:%d)]\x1b[0m\n", spaces, color, text, MemHeap__FormatAddress(block), MemBlock__GetSizePlusPadding(block),
                MemBlock__GetAlignment(block));
}

// Eight hex digits of a number. The text is valid until the fourth call after this one.
char* MemHeap__FormatHex(unsigned value) {
    unsigned mask = 0xF0000000;
    int shift = 28;
    char* p = gHexTexts[gNextHexText];
    while (mask) {
        *p = (value & mask) >> shift;
        value &= ~mask;
        if (*p > 9) *p = *p + ('A' - 10);
        else *p = *p + '0';
        p++;
        shift -= 4;
        mask >>= 4;
    }
    p = gHexTexts[gNextHexText++];
    if (gNextHexText > kHexTextCount - 1) gNextHexText = 0;
    return p;
}

char* MemHeap__FormatAddress(void* address) { return MemHeap__FormatHex((unsigned)address); }

void MemHeap__InitializeSystem() {
    OSInitMutex(gHeapMutex);
    for (int i = 0; i < kHeapCount; i++) {
        gHeapHeaders[i].flags = 0;
        gHeapHeaders[i].name = 0;
        gHeapHeaders[i].freeList = 0;
        gHeapHeaders[i].unk_04 = 0;
        if (i == kHeapCount - 1) {
            gHeapHeaders[i].next = 0;
        } else {
            gHeapHeaders[i].next = &gHeapHeaders[i + 1];
        }
    }
    gMemPoolList = 0;
    gFreeMemPools = gHeapHeaders;
    gCurMemPool = 0;
}

// Where the current heap cuts new blocks out of a free block. 0: from its back, 1: from its front.
void MemHeap__SetAllocFromFront(int fromFront) {
    if (fromFront > 1) return;
    gCurMemPool->take = kHeapTakeFunctions[fromFront];
}

int MemHeap__GetSize(MemHeap* heap) { return heap->size; }

// Sizes in bytes. The used blocks are not counted: *outUsedBlocks is always 0.
int MemHeap__GetStats(MemHeap* heap, S32* outFreeBytes, S32* outFreeBlocks, S32* outUsedBytes, S32* outUsedBlocks) {
    int count = 0;
    for (MemBlock* block = heap->freeList; block; block = block->next) count++;
    *outFreeBlocks = count;
    *outFreeBytes = MemHeap__GetFreeBytes(heap);
    *outUsedBlocks = 0;
    *outUsedBytes = MemHeap__GetSize(heap) - *outFreeBytes;
}
}
