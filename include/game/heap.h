#ifndef GAME_HEAP_H
#define GAME_HEAP_H
#include "port/types.h"
#include "game/check.h"
// The game's memory manager. g++ 2.95 lowers new / new[] / delete / delete[] to __builtin_new, __builtin_vec_new,
// __builtin_delete and __builtin_vec_delete; the linker script makes these Heap_New, Heap_NewArray, Heap_Delete and
// Heap_DeleteArray, so plain new and delete expressions are used in the source.

// Header word of a heap block: bits 0-26 payload size (signed), bits 27-31 log2 of the alignment. The next and prev
// links exist in free blocks only; in a used block the payload follows the header, after filler words of -1.
struct MemBlock {
    U32 hdr;
    GP(MemBlock) next;
    GP(MemBlock) prev;

    // As a macro too: a second, unused read of the size decides the register allocation of several functions.
#define MEMBLOCK_GET_SIZE(s, b) s = (b)->hdr & 0x7ffffff; if ((b)->hdr & 0x4000000) s |= 0xf8000000
    int Size() const
    {
        int s;
        MEMBLOCK_GET_SIZE(s, this);
        return s;
    }
    void SetSize(int n) { hdr = (hdr & 0xf8000000) | (n & 0x7ffffff); }
    static unsigned Log2(unsigned a)
    {
        unsigned e = 0;
#ifdef TAK2_HOST
        while (a != ((e & 32) ? 0u : 1u << (e & 31))) e++;   // slw: shifts of 32..63 give 0
#else
        while (a != 1u << e) e++;
#endif
        return e;
    }
};
SIZE_CHECK(MemBlock, 0xC);

// One memory region with its address-ordered list of free blocks (descriptive name). There are four headers.
struct MemHeap {
    typedef MemBlock* (*FindFunc)(MemHeap*, int size, int align);
    typedef MemBlock* (*TakeFunc)(MemHeap*, MemBlock*, int size, int align);
    GP(MemBlock) freeList;
    S32 unk_04;
    GP(MemHeap) next;      // 0x08
    U32 flags;             // 0x0C, bit 0: keep lowWater up to date
    U32 base;              // 0x10
    U32 size;              // 0x14
    GP(const char) name;   // 0x18, "MAIN" or "VIRTUAL"
#ifdef TAK2_HOST
    GFN(MemBlock*, find, (MemHeap*, int, int));
    GFN(MemBlock*, take, (MemHeap*, MemBlock*, int, int));
#else
    FindFunc find;         // 0x1C, chooses a free block
    TakeFunc take;         // 0x20, cuts the allocation out of it
#endif
    S32 lowWater;          // 0x24, fewest free bytes so far, 0x7FFFFFFF when not tracked
};
SIZE_CHECK(MemHeap, 0x28);
OFFSET_CHECK(MemHeap, size, 0x14);
OFFSET_CHECK(MemHeap, lowWater, 0x24);

// Settings (written by CEngine::Init before the start) and state of the runtime (descriptive name).
struct RuntimeInfo {
    U32 heapSize;                   // 0x00, 40 MB by default, then all of the free main memory
    S32 heapHandles;                // 0x04, only printed
    GP(void) heapBase;              // 0x08
    GP(MemHeap) mainHeap;           // 0x0C
    S32 heapReady;                  // 0x10
    GP(const void) mainHeapPools;   // 0x14, EngineConfig::mainHeapPools, for MemPool__Create, which ignores it
    GP(MemHeap) virtualHeap;        // 0x18
    GP(const void) virtualHeapPools;    // 0x1C, the same for the virtual heap
    U8 messageBufferValue;          // 0x20, for Debug__InitializeMessageBuffer
    S32 unk_024;                    // for fn_801B8620
    S32 openFiles;                  // 0x28, size of the pools of streams and of handles
    S32 archives;                   // 0x2C
    S32 tasks;                      // 0x30
    S32 profilerSections;           // 0x34
    S32 state;                      // 0x38, RuntimeState
};
SIZE_CHECK(RuntimeInfo, 0x3C);
OFFSET_CHECK(RuntimeInfo, openFiles, 0x28);

enum RuntimeState {
    kRuntimeRunning = 0x87654321,
    kRuntimeStopped = 0x12345678
};

#ifndef TAK2_HOST
extern "C" {
extern RuntimeInfo gHeapInfo;
extern char gHeapMutex[];           // OSMutex
extern GP(MemHeap) gCurMemPool;     // MemAlloc takes memory from this heap
extern GP(MemHeap) gFreeMemPools;   // unused headers
extern GP(MemHeap) gMemPoolList;    // heaps in use
extern S32 gNewAlign;               // alignment of the next new, then 8 again
}
#endif
#endif
