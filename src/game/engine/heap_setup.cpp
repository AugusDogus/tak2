// Memory manager, first part: printing of blocks, the pool of heap headers, and statistics.
#define OWNS_801B8D10
#include "game/functions.h"
#include "game/heap.h"
#include "newlib/stdarg.h"

enum {
    kHeapCount = 4,
    kHexTextCount = 4,
    kMaxIndent = 10
};

extern "C" {
extern char gHeapMutex[];
extern MemHeap lbl_803D4900[kHeapCount];            // the heap headers
extern MemHeap::TakeFunc lbl_80405638[2];           // MemHeap__TakeFromBack (from the back of a free block), MemHeap__TakeFromFront (from the front)
extern S32 lbl_80405640;                            // next of the texts of MemHeap__FormatHex
extern char lbl_803A6AF8[kHexTextCount][9];
char* __builtin_saveregs();                         // with this type va_start copies in place, without a call of memcpy
char* MemHeap__FormatAddress(void* address);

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
    char* p = lbl_803A6AF8[lbl_80405640];
    while (mask) {
        *p = (value & mask) >> shift;
        value &= ~mask;
        if (*p > 9) *p = *p + ('A' - 10);
        else *p = *p + '0';
        p++;
        shift -= 4;
        mask >>= 4;
    }
    p = lbl_803A6AF8[lbl_80405640++];
    if (lbl_80405640 > kHexTextCount - 1) lbl_80405640 = 0;
    return p;
}

char* MemHeap__FormatAddress(void* address) { return MemHeap__FormatHex((unsigned)address); }

void MemHeap__InitializeSystem() {
    OSInitMutex(gHeapMutex);
    for (int i = 0; i < kHeapCount; i++) {
        lbl_803D4900[i].flags = 0;
        lbl_803D4900[i].name = 0;
        lbl_803D4900[i].freeList = 0;
        lbl_803D4900[i].unk_04 = 0;
        if (i == kHeapCount - 1) {
            lbl_803D4900[i].next = 0;
        } else {
            lbl_803D4900[i].next = &lbl_803D4900[i + 1];
        }
    }
    gMemPoolList = 0;
    gFreeMemPools = lbl_803D4900;
    gCurMemPool = 0;
}

// Where the current heap cuts new blocks out of a free block. 0: from its back, 1: from its front.
void MemHeap__SetAllocFromFront(int fromFront) {
    if (fromFront > 1) return;
    gCurMemPool->take = lbl_80405638[fromFront];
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
