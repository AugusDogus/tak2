// The heaps behind MemAlloc, MemFree and the operators new and delete: up to four regions of memory, each with a list of
// free blocks in address order. Block sizes are multiples of 4 and at least 0x3C.
#include "game/functions.h"
#include "game/heap.h"

enum {
    kMinPayload = 0x3C,
    kMinRemainder = 0x40,           // a smaller rest is not split off
    kMaxRegion = 0x4000000,         // 64 MB, limit of the signed 27-bit size
    kRegionGap = 0x100,             // left out between two such parts
    kFlagTrackLowWater = 1,
    kNotTracked = 0x7FFFFFFF,
    kFiller = -1                    // word between the header and an aligned payload
};

extern "C" {
void* OSGetArenaLo();
void OSSetArenaLo(void* start);
}

// Stops the program. The word is not a valid instruction.
#define TRAP() asm volatile (".long 1")
// The do { } while (0) blocks here and below come from macros; without them the code differs.
#define ASSERT(c) do { if (!(c)) TRAP(); } while (0)

// Bytes to skip behind the header to reach the first aligned address.
static inline unsigned Padding(MemBlock* block) {
    unsigned padding = 0;
    unsigned unit = MemBlock__GetAlignment(block);
    unsigned payload = (unsigned)PORT_ADDR(block) + 4;
    unsigned rest = payload % unit;
    if (rest) padding = unit - rest;
    return padding;
}

// First aligned address behind the header.
static inline char* Payload(MemBlock* block) {
    unsigned mask = MemBlock__GetAlignMask(block);
    char* p = (char*)block + 4;
    while ((unsigned)PORT_ADDR(p) & mask) p += 4;
    return p;
}

static inline char* End(MemBlock* block) {
    return (char*)block + (MemBlock__AlignmentPadding(block) + 4) + MemBlock__GetSize(block);
}

// Changes the alignment and corrects the size so that the end of the block stays in place. Needs an int `size`.
#define SET_ALIGN(block, align) { \
        unsigned padding = Padding(block); \
        (block)->hdr = ((block)->hdr & 0x7ffffff) | (MemBlock::Log2(align) << 27); \
        MEMBLOCK_GET_SIZE(size, block); \
        unsigned newPadding = Padding(block); \
        int newSize = size - newPadding; \
        newSize = newSize + padding; \
        (block)->SetSize(newSize); \
    }

extern "C" {
// Makes a heap of the memory at `base`. The number of handles, `isVirtual` and the table of block pools are ignored.
MemHeap* MemPool__Create(unsigned base, unsigned size, unsigned flags, const char* name, int handles, int isVirtual, const void* pools) {
    MemHeap* heap = gFreeMemPools;
    if (!heap) TRAP();
    gFreeMemPools = heap->next;
    if (gMemPoolList) {
        MemHeap* last = gMemPoolList;
        while (last->next) last = last->next;
        last->next = heap;
    } else {
        gMemPoolList = heap;
    }
    heap->next = 0;
    heap->flags = flags;
    heap->name = name;
    heap->base = base;
    heap->size = size;
    unsigned start = base;
    unsigned rest = size;
    if (rest) do {
        unsigned part = rest;
        if (rest > kMaxRegion) part = kMaxRegion;
        MemHeap__AddRegion(heap, (void*)start, part);
        rest -= part;
        if (rest == 0) break;
        start += part;
        start += kRegionGap;
        if (rest >= kRegionGap) {
            rest -= kRegionGap;
            if (rest < kMinPayload) rest = 0;
        } else {
            rest = 0;
        }
    } while (rest);
    heap->take = kHeapTakeFunctions[1];
    heap->find = kHeapFindFunctions[1];
    if (!gCurMemPool) gCurMemPool = heap;
    MemHeap__SetLowWaterTracking(heap, 0);
    return heap;
}

// Selects the heap for MemAlloc and returns the previous one. An unknown heap is ignored.
MemHeap* MemPool__SetCurrent(MemHeap* heap) {
    MemHeap* previous = gCurMemPool;
    if (!heap || MemHeap__IsRegistered(heap)) gCurMemPool = heap;
    return previous;
}

// Free bytes of a heap, without the headers of the free blocks; 0 if it is not a heap in use.
int MemHeap__GetFreeBytes(MemHeap* heap) {
    int size;
    if (!MemHeap__IsRegistered(heap)) return 0;
    MemBlock* block = heap->freeList;
    int sum = 0;
    while (block) {
        MEMBLOCK_GET_SIZE(size, block);
        sum += size;
        block = block->next;
        if ((unsigned)sum + size + 4 > (unsigned)sum) size = 0;     // no effect, but it decides the registers
    }
    return sum;
}

static inline MemBlock* FindBlock(int size, int align) {
    MemBlock* block = gCurMemPool->find(gCurMemPool, size, align);
    if (!block) MemHeap__PrintFreeBlocks(gCurMemPool);
    do { } while (0);
    return block;
}

// Allocates from the current heap. If no block is large enough, prints the free blocks and returns 0.
void* MemAlloc(int size, int align) {
    int error = 0;
    do { OSLockMutex(gHeapMutex); } while (0);
    ASSERT(!error);
    ASSERT(size != -1);
    ASSERT(size != 0);
    if ((unsigned)size < kMinPayload) size = kMinPayload;
    if (size & 3) size += 4 - (size & 3);
    align = MemHeap__RoundUpAlignment(align);
    MemBlock* found = FindBlock(size, align);
    if (!found) {
        do { OSUnlockMutex(gHeapMutex); } while (0);
        return 0;
    }
    MemBlock* block = gCurMemPool->take(gCurMemPool, found, size, align);
    if (gCurMemPool->flags & kFlagTrackLowWater) {
        int freeBytes = MemHeap__GetFreeBytes(gCurMemPool);
        if (freeBytes < gCurMemPool->lowWater) gCurMemPool->lowWater = freeBytes;
    }
    U32* memory;
    do {
        memory = &block->hdr + 1;
        unsigned mask = MemBlock__GetAlignMask(block);
        while ((unsigned)PORT_ADDR(memory) & mask) *memory++ = kFiller;
    } while (0);
    ASSERT(block);
    ASSERT(block);
    if (!memory) {
        TRAP();
        TRAP();
    }
    do { OSUnlockMutex(gHeapMutex); } while (0);
    return memory;
}

// The heap of the list from `heap` on that contains the address, or 0.
MemHeap* MemHeap__FindRegion(MemHeap* heap, void* address) {
    for (; heap; heap = heap->next) {
        if ((unsigned)PORT_ADDR(address) >= heap->base && (unsigned)PORT_ADDR(address) < heap->base + heap->size) return heap;
    }
    return 0;
}

int MemHeap__IsRegistered(MemHeap* heap) {
    for (MemHeap* h = gMemPoolList; h; h = h->next) {
        if (heap == h) return 1;
    }
    return 0;
}

// Takes a block out of the free list.
void MemHeap__UnlinkFreeBlock(MemHeap* heap, MemBlock* block) {
    if (block->prev) block->prev->next = block->next;
    else heap->freeList = block->next;
    if (block->next) {
        block->next->prev = block->prev;
        block->next = 0;
    }
    block->prev = 0;
}

// Returns the block if it is in the free list, else 0.
MemBlock* MemHeap__FindFreeBlock(MemHeap* heap, MemBlock* block) {
    MemBlock* b = heap->freeList;
    while (b != 0 && b != block) b = b->next;
    return b;
}

// Rounds an alignment up to a power of two, at least 8.
int MemHeap__RoundUpAlignment(unsigned align) {
    unsigned power = 8;
    while (power < align) power = power << 1;
    return power;
}

// Whether the payload would begin at the same address with another alignment. The block is left as it was.
int MemBlock__KeepsAddressAtAlignment(MemBlock* block, int align) {
    int size;
    unsigned padding;
    int oldAlign = 1 << (block->hdr >> 27);
    char* payload = Payload(block);
    padding = Padding(block);
    block->hdr = (block->hdr & 0x7ffffff) | (MemBlock::Log2(align) << 27);
    MEMBLOCK_GET_SIZE(size, block);
    unsigned newPadding = Padding(block);
    block->SetSize(size - newPadding + padding);
    int same = Payload(block) == payload;
    padding = Padding(block);
    block->hdr = (block->hdr & 0x7ffffff) | (MemBlock::Log2(oldAlign) << 27);
    MEMBLOCK_GET_SIZE(size, block);
    unsigned oldPadding = Padding(block);
    block->SetSize(size - oldPadding + padding);
    return same;
}

// Gives `size` bytes of memory to the heap as a free block.
void MemHeap__AddRegion(MemHeap* heap, void* start, unsigned size) {
    MemBlock* block = (MemBlock*)start;
    block->hdr = (size - 4) & 0x7ffffff;
    MemHeap__InsertFreeBlock(heap, block, 0, 0);
}

// The same for the memory from `start` to `end`.
void MemHeap__AddRange(MemHeap* heap, char* start, char* end) { MemHeap__AddRegion(heap, start, end - start); }

// Writes the header of a block without alignment that reaches from `start` to `end`.
MemBlock* MemBlock__Init(void* start, void* end) {
    MemBlock* block = (MemBlock*)start;
    block->hdr = ((unsigned)PORT_ADDR(end) - (unsigned)PORT_ADDR(start) - 4) & 0x7ffffff;
    return block;
}

// Puts a block into the free list, joined with the free blocks that touch it. Returns the block that contains it.
// The last two arguments (1, 1 when memory is freed, otherwise 0, 0) are ignored.
MemBlock* MemHeap__InsertFreeBlock(MemHeap* heap, MemBlock* block, int, int) {
    int merged = 0;
    MemBlock* b;
    do { b = block; } while (0);
    unsigned padding = Padding(b);
    b->hdr = b->hdr & 0x7ffffff;
    int size = b->Size();
    unsigned newPadding = Padding(b);
    do { b->SetSize(size - newPadding + padding); } while (0);
    MemBlock* next = heap->freeList;
    MemBlock* prev = 0;
    while (next && block > next) {
        prev = next;
        next = next->next;
    }
    merged = 0;
    do {
        if (prev) {
            do { if (!gHeapAlwaysZero) gHeapAlwaysZero = 0; } while (0);
        }
    } while (0);
    MemBlock* after = 0;                // not used, but its test decides where `next` is compared
    if (next) after = next->next;
    do {
        MemBlock* before = prev;
        if (before) {
            MemBlock* end = (MemBlock*)End(before);
            if (end == block) {
                before->SetSize(before->Size() + end->Size() + 4);
                b = before;
                merged = 1;
                prev = before->prev;
            }
        }
    } while (0);
    if (next) {
        MemBlock* end = (MemBlock*)End(b);
        if (end == next) {
            MemHeap__UnlinkFreeBlock(heap, next);
            b->SetSize(end->Size() + b->Size() + 4);
        }
    }
    if (!merged) {
        if (!prev) {
            b->next = heap->freeList;
            b->prev = 0;
            if (heap->freeList) heap->freeList->prev = b;
            heap->freeList = b;
        } else {
            b->prev = prev;
            b->next = prev->next;
            if (prev->next) prev->next->prev = b;
            prev->next = b;
        }
    }
    return b;
}

// Shortens a used block by `cut` bytes, but not below the smallest size, and frees the rest if it is worth a block.
// Returns the payload.
char* MemBlock__Shrink(MemBlock* block, unsigned cut) {
    if (cut & 3) cut -= cut & 3;
    int size = block->Size() - cut;
    if (size < kMinPayload) {
        cut -= kMinPayload - size;
        size = kMinPayload;
    }
    if (cut >= kMinRemainder) {
        MemHeap* heap = MemHeap__FindRegion(gMemPoolList, block);
        int unknown = heap == 0;
        if (unknown) return Payload(block);
        char* oldEnd = End(block);
        block->SetSize(size);
        size = block->Size();           // not used, but it decides the registers
        MemHeap__AddRange(heap, End(block), oldEnd);
    }
    return Payload(block);
}

// Resizes an allocation and keeps its alignment. Returns the new address, or 0 if there was no memory to grow; the old
// allocation is lost then.
char* MemResize(char* memory, int newSize) {
    int size;
    int cut;
    OSLockMutex(gHeapMutex);
    MemBlock* block = (MemBlock*)(memory - 4);
    while (block->hdr == (U32)kFiller) block = (MemBlock*)((char*)block - 4);
    MEMBLOCK_GET_SIZE(size, block);
    do { cut = size - newSize; } while (0);
    do {
        do { if (newSize & 3) size = 0; } while (0);    // no effect from here on, but it decides the registers
        if (cut > 0) {
            memory = MemBlock__Shrink(block, cut);
        } else {
            char* moved = MemResizeAligned(memory, newSize, 1u << (block->hdr >> 27));
            if (moved == memory) size = 0;
            memory = moved;
        }
    } while (0);
    OSUnlockMutex(gHeapMutex);
    return memory;
}

// Resizes an allocation and gives it another alignment: in place if the address fits and the memory behind it is free,
// otherwise by a copy. If there is no memory for the copy, returns 0 and still frees the old block.
char* MemResizeAligned(char* memory, int newSize, unsigned align) {
    MemBlock* block = (MemBlock*)(memory - 4);
    OSLockMutex(gHeapMutex);
    while (block->hdr == (U32)kFiller) block = (MemBlock*)((char*)block - 4);
    align = MemHeap__RoundUpAlignment(align);
    int size;
    MEMBLOCK_GET_SIZE(size, block);
    int growth = newSize - size;
    MemHeap* heap = MemHeap__FindRegion(gMemPoolList, memory);
    MEMBLOCK_GET_SIZE(size, block);     // not used, but it decides the order of the code
    char* result;
    if (MemBlock__KeepsAddressAtAlignment(block, align) && heap) {
        if (growth == 0) {
            OSUnlockMutex(gHeapMutex);
            return memory;
        }
        if (growth < 0) {
            result = MemBlock__Shrink(block, -growth);
            OSUnlockMutex(gHeapMutex);
            return result;
        }
        MemBlock* behind = MemHeap__FindFreeBlock(heap, (MemBlock*)End(block));
        if (behind) {
            if (growth & 3) growth = (growth & ~3) + 4;
            size = behind->Size();
            int needed = growth - 4;    // the header of the free block is gained
            int left = size - needed;
            if (left >= 0) {
                MemHeap__UnlinkFreeBlock(heap, behind);
                if ((unsigned)left < kMinRemainder) {
                    block->SetSize(block->Size() + behind->Size() + 4);
                } else {
                    block->SetSize(block->Size() + growth);
                    MemHeap__AddRange(heap, End(block), End(behind));
                }
                char* payload = Payload(block);
                OSUnlockMutex(gHeapMutex);
                return payload;
            }
        }
    }
    result = (char*)MemAlloc(newSize, align);
    if (!result) {
        MemHeap__InsertFreeBlock(heap, block, 1, 1);
        OSUnlockMutex(gHeapMutex);
        return 0;
    }
    CopyBytes(result, memory, block->Size());
    MemHeap__InsertFreeBlock(heap, block, 1, 1);
    OSUnlockMutex(gHeapMutex);
    return result;
}

// Frees an allocation. Returns 0 if it belongs to no heap; the mutex stays locked in this case.
int MemFree(void* memory) {
    OSLockMutex(gHeapMutex);
    if (!memory) {
        TRAP();
        TRAP();
    }
    int size;
    MemHeap* heaps = gMemPoolList;
    U32* word = (U32*)memory - 1;
    while ((size = *word) == kFiller) word--;
    MemBlock* block = (MemBlock*)word;
    if (!block) {
        TRAP();
        TRAP();
    }
    MemHeap* heap = MemHeap__FindRegion(heaps, memory);
    size = block->Size();               // both sizes are not used, but they decide the registers
    if (!heap) return 0;
    MemBlock* freed = MemHeap__InsertFreeBlock(heap, block, 1, 1);
    OSUnlockMutex(gHeapMutex);
    size = block->Size();
    return freed != 0;
}

void MemHeap__SetLowWaterTracking(MemHeap* heap, int on) {
    if (on) heap->flags |= kFlagTrackLowWater;
    else heap->flags &= ~kFlagTrackLowWater;
    MemHeap__ResetLowWaterMark(heap);
}

// Whether the heap keeps its low-water mark up to date.
int MemHeap__IsLowWaterTracked(MemHeap* heap) { return heap->flags & kFlagTrackLowWater; }

// Forgets the low-water mark.
void MemHeap__ResetLowWaterMark(MemHeap* heap) { heap->lowWater = kNotTracked; }

// Fewest free bytes and most used bytes so far, both 0 when there is no mark. Either result may be 0.
int MemHeap__GetLowWaterMark(MemHeap* heap, S32* leastFree, S32* mostUsed) {
    if (heap->lowWater != kNotTracked) {
        if (leastFree) *leastFree = heap->lowWater;
        if (mostUsed) *mostUsed = heap->size - heap->lowWater;
    } else {
        if (leastFree) *leastFree = 0;
        if (mostUsed) *mostUsed = 0;
    }
}

// Called for each heap by App__CheckMemoryHeaps; empty.
void MemHeap__Check(MemHeap*) {}

// Called with many pointers to allocated memory; empty.
void MemDebugStub(void*) {}

// Whether a heap is usable; always 1.
int MemHeap__IsValid(MemHeap*) { return 1; }

// First fit: the first free block that holds more than `size` bytes with this alignment.
MemBlock* MemHeap__FindFirstFit(MemHeap* heap, int wanted, unsigned align) {
    for (MemBlock* block = heap->freeList; block; block = block->next) {
        int size;
        SET_ALIGN(block, align);
        int available = block->Size();
        SET_ALIGN(block, 1);
        if (available > wanted) return block;
    }
    return 0;
}

// Best fit: the smallest such block. All heaps use this one.
MemBlock* MemHeap__FindBestFit(MemHeap* heap, int wanted, unsigned align) {
    MemBlock* best = 0;
    do { if (!gHeapAlwaysZero) gHeapAlwaysZero = 0; } while (0);
    int bestSize = 0x7fffffff;
    MemBlock* block = heap->freeList;
    do { if (!gHeapAlwaysZero) gHeapAlwaysZero = 0; } while (0);
    for (; block; block = block->next) {
        int size;
        SET_ALIGN(block, align);
        int available = block->Size();
        SET_ALIGN(block, 1);
        if (available > wanted && available < bestSize) {
            bestSize = available;
            best = block;
        }
    }
    return best;
}

// Last fit: the last such block.
MemBlock* MemHeap__FindLastFit(MemHeap* heap, int wanted, unsigned align) {
    MemBlock* last = 0;
    for (MemBlock* block = heap->freeList; block; block = block->next) {
        int size;
        SET_ALIGN(block, align);
        int available = block->Size();
        SET_ALIGN(block, 1);
        if (available > wanted) last = block;
    }
    return last;
}

// Another first fit and another last fit for the table of search functions. They lack a return statement.
MemBlock* MemHeap__FindFirstFitAlt(MemHeap* heap, int size, unsigned align) { MemHeap__FindFirstFit(heap, size, align); }

MemBlock* MemHeap__FindLastFitAlt(MemHeap* heap, int size, unsigned align) { MemHeap__FindLastFit(heap, size, align); }

// Cuts an allocation out of the front of a free block. What is left before (because of the alignment) and behind it
// becomes a free block again if it is large enough. A new heap uses this one,
// and MemHeap__SetAllocFromFront(1) selects it.
MemBlock* MemHeap__TakeFromFront(MemHeap* heap, MemBlock* block, int wanted, unsigned align) {
    int size;
    MemHeap__UnlinkFreeBlock(heap, block);
    SET_ALIGN(block, align);
    unsigned gap = Padding(block);
    if (gap > kMinRemainder) {
        char* end = End(block);
        SET_ALIGN(block, 1);
        block->SetSize(gap - 4);
        MemHeap__InsertFreeBlock(heap, block, 0, 0);
        block = MemBlock__Init(End(block), end);
        SET_ALIGN(block, align);
    }
    unsigned rest = block->Size() - wanted;
    rest &= ~3;
    if (rest > kMinRemainder) {
        block->SetSize(wanted);
        MemHeap__AddRegion(heap, End(block), rest);
    }
    return block;
}

// The same as SET_ALIGN.
// The first and the last size are not used, but they decide the order of the code.
static inline void SetAlign(MemBlock* block, unsigned align) {
    int size;
    MEMBLOCK_GET_SIZE(size, block);
    unsigned padding = Padding(block);
    block->hdr = (block->hdr & 0x7ffffff) | (MemBlock::Log2(align) << 27);
    MEMBLOCK_GET_SIZE(size, block);
    block->SetSize(size - Padding(block) + padding);
    MEMBLOCK_GET_SIZE(size, block);
}

// Cuts an allocation out of the back of a free block. MemHeap__SetAllocFromFront(0) selects this one.
MemBlock* MemHeap__TakeFromBack(MemHeap* heap, MemBlock* block, int wanted, unsigned align) {
    MemHeap__UnlinkFreeBlock(heap, block);
    unsigned rest = block->Size() - wanted;
    char* end = End(block);
    char* start = end;
    unsigned gap = 0;
    unsigned excess = (unsigned)(end - wanted) % align;
    if (excess) gap = excess;
    rest -= gap;
    rest &= ~3;
    if (rest > kMinRemainder) {
        rest -= 4;
        block->SetSize(rest);
        MemHeap__InsertFreeBlock(heap, block, 0, 0);
        if (gap > kMinRemainder) {
            start -= gap;
            MemHeap__AddRange(heap, start, end);
        }
        MemBlock* taken = MemBlock__Init(End(block), start);
        SetAlign(taken, align);
        block = taken;
    } else {
        SetAlign(block, align);
    }
    return block;
}

// Prints the free blocks.
void MemHeap__PrintFreeBlocks(MemHeap* heap) {
    for (MemBlock* block = heap->freeList; block; block = block->next) {
        char* prev = MemHeap__FormatAddress(block->prev);
        char* next = MemHeap__FormatAddress(block->next);
        MemHeap__PrintBlock(6, block, "\x1b[32m", "FreeBlock (p:%s, n:%s)", prev, next);
    }
}

// Prints a used block and the place of its allocation. Dropped by the linker of the original, which kept the strings: the code is a guess.
void MemHeap__Dropped1(MemBlock* block, const char* name, const char* place) {
    MemHeap__PrintBlock(6, block, "\x1b[34m", "%s (%s)", name, place);
}

S32 gNewAlign = 8;                  // alignment of the next new, then 8 again

static inline int HasMainHeap() {
    int has = 1;
    if (!gRuntimeInfo.mainHeap) has = 0;
    return has;
}

// The operator new. Before the main heap exists the memory comes from the start of the OS arena, in units of 32 bytes.
void* Heap_New(unsigned size) {
    char* memory;
    if (HasMainHeap()) {
        memory = (char*)MemAlloc(size, gNewAlign);
        gNewAlign = 8;
    } else {
        memory = (char*)(((unsigned)OSGetArenaLo() + 31) & ~31);
        size = (size + 31) & ~31;
        OSSetArenaLo(memory + size);
    }
    return memory;
}

// The operator new[].
void* Heap_NewArray(unsigned size) {
    char* memory;
    if (HasMainHeap()) {
        memory = (char*)MemAlloc(size, gNewAlign);
        gNewAlign = 8;
    } else {
        memory = (char*)(((unsigned)OSGetArenaLo() + 31) & ~31);
        size = (size + 31) & ~31;
        OSSetArenaLo(memory + size);
    }
    return memory;
}

// The operator delete. Memory that is not from a heap (also 0) is ignored.
void Heap_Delete(void* memory) {
    if (HasMainHeap()) {
        if (MemHeap__FindRegion(gMemPoolList, memory)) MemFree(memory);
    }
}

// The operator delete[].
void Heap_DeleteArray(void* memory) {
    if (HasMainHeap()) {
        if (MemHeap__FindRegion(gMemPoolList, memory)) MemFree(memory);
    }
}

// Sets the alignment of the next new or new[] only; the default is 8.
void Heap__SetNextAlign(unsigned align) {
    if (align > 8) gNewAlign = align;
}

// Bytes to skip after the header until the payload is aligned.
inline unsigned MemBlock__AlignmentPadding(const MemBlock* block) {
    unsigned padding = 0;
    unsigned align = MemBlock__GetAlignment(block);
    unsigned rest = ((unsigned)block + sizeof(block->hdr)) % align;
    if (rest) padding = align - rest;
    return padding;
}

// Size of the payload.
inline int MemBlock__GetSize(const MemBlock* block) {
    return block->Size();
}

inline int MemBlock__GetSizePlusPadding(const MemBlock* block) {
    int size = block->Size();
    unsigned padding = 0;
    unsigned align = MemBlock__GetAlignment(block);
    unsigned rest = ((unsigned)block + sizeof(block->hdr)) % align;
    if (rest) padding = align - rest;
    return size + padding;
}

// Alignment - 1.
inline unsigned MemBlock__GetAlignMask(const MemBlock* block) {
    return ~(~0u << (block->hdr >> 27));
}

// Alignment of the payload in bytes.
inline unsigned MemBlock__GetAlignment(const MemBlock* block) {
    return 1u << (block->hdr >> 27);
}
}
