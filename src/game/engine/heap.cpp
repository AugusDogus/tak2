// The heaps behind MemAlloc, MemFree and the operators new and delete: up to four regions of memory, each with a list of
// free blocks in address order. Block sizes are multiples of 4 and at least 0x3C.
#define OWNS_801B9F00
#include "game/functions.h"
#include "game/heap.h"

// The start of the runtime settings (RuntimeInfo in runtime.cpp).
struct RuntimeHeapInfo {
    U32 heapSize;
    S32 heapHandles;
    GP(void) heapBase;
    GP(MemHeap) mainHeap;
};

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
extern RuntimeHeapInfo gHeapInfo;
extern char gHeapMutex[];           // OSMutex
extern S32 lbl_80405634;            // always 0
extern MemHeap::TakeFunc lbl_8040563C;      // fn_801BB2FC
extern MemHeap::FindFunc lbl_803A6AD4[];    // fn_801BAF7C, fn_801BB134, fn_801BB2BC, fn_801BB2DC
void* OSGetArenaLo();
void OSSetArenaLo(void* start);
void* CopyBytes(void* to, const void* from, unsigned size) asm("memcpy");

U32* MemAlloc(int size, int align);
int MemHeap__IsRegistered(MemHeap* heap);
MemHeap* MemHeap__FindRegion(MemHeap* heap, void* address);
int fn_801BA314(unsigned align);
void fn_801BA518(MemHeap* heap, void* start, unsigned size);
MemBlock* fn_801BA58C(MemHeap* heap, MemBlock* block, int, int);
char* fn_801BA9B0(char* memory, int newSize, unsigned align);
void MemHeap__SetLowWaterTracking(MemHeap* heap, int on);
void fn_801BAD74(MemHeap* heap);
MemBlock* fn_801BADF4(MemHeap* heap, int size, unsigned align);
MemBlock* fn_801BB134(MemHeap* heap, int size, unsigned align);
void fn_801BB860(MemHeap* heap);
}

// Stops the program. The word is not a valid instruction.
#define TRAP() asm volatile (".long 1")
// The do { } while (0) blocks here and below stand for macros of the original; without them the registers differ.
#define ASSERT(c) do { if (!(c)) TRAP(); } while (0)

// Bytes to skip behind the header to reach the first aligned address.
static inline unsigned Padding(MemBlock* block) {
    unsigned padding = 0;
    unsigned unit = fn_801BD404(block);
    unsigned payload = (unsigned)PORT_ADDR(block) + 4;
    unsigned rest = payload % unit;
    if (rest) padding = unit - rest;
    return padding;
}

// First aligned address behind the header.
static inline char* Payload(MemBlock* block) {
    unsigned mask = fn_801BD3EC(block);
    char* p = (char*)block + 4;
    while ((unsigned)PORT_ADDR(p) & mask) p += 4;
    return p;
}

static inline char* End(MemBlock* block) {
    return (char*)block + (MemBlock__AlignmentPadding(block) + 4) + fn_801BD370(block);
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
// Makes a heap of the memory at `base`. The last three arguments of the callers are ignored.
MemHeap* MemPool_Create(unsigned base, unsigned size, unsigned flags, const char* name, int, int, int) {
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
        fn_801BA518(heap, (void*)start, part);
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
    heap->take = lbl_8040563C;
    heap->find = lbl_803A6AD4[0];
    if (!gCurMemPool) gCurMemPool = heap;
    MemHeap__SetLowWaterTracking(heap, 0);
    return heap;
}

// Selects the heap for MemAlloc and returns the previous one. An unknown heap is ignored.
MemHeap* MemPool_SetCurrent(MemHeap* heap) {
    MemHeap* previous = gCurMemPool;
    if (!heap || MemHeap__IsRegistered(heap)) gCurMemPool = heap;
    return previous;
}

// Free bytes of a heap, without the headers of the free blocks; 0 if it is not a heap in use.
int fn_801BA05C(MemHeap* heap) {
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
    if (!block) fn_801BB860(gCurMemPool);
    do { } while (0);
    return block;
}

// Allocates from the current heap. If no block is large enough, prints the free blocks and returns 0.
U32* MemAlloc(int size, int align) {
    int error = 0;
    do { OSLockMutex(gHeapMutex); } while (0);
    ASSERT(!error);
    ASSERT(size != -1);
    ASSERT(size != 0);
    if ((unsigned)size < kMinPayload) size = kMinPayload;
    if (size & 3) size += 4 - (size & 3);
    align = fn_801BA314(align);
    MemBlock* found = FindBlock(size, align);
    if (!found) {
        do { OSUnlockMutex(gHeapMutex); } while (0);
        return 0;
    }
    MemBlock* block = gCurMemPool->take(gCurMemPool, found, size, align);
    if (gCurMemPool->flags & kFlagTrackLowWater) {
        int freeBytes = fn_801BA05C(gCurMemPool);
        if (freeBytes < gCurMemPool->lowWater) gCurMemPool->lowWater = freeBytes;
    }
    U32* memory;
    do {
        memory = &block->hdr + 1;
        unsigned mask = fn_801BD3EC(block);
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
void fn_801BA2A0(MemHeap* heap, MemBlock* block) {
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
int fn_801BA314(unsigned align) {
    unsigned power = 8;
    while (power < align) power = power << 1;
    return power;
}

// Whether the payload would begin at the same address with another alignment. The block is left as it was.
int fn_801BA334(MemBlock* block, int align) {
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
void fn_801BA518(MemHeap* heap, void* start, unsigned size) {
    MemBlock* block = (MemBlock*)start;
    block->hdr = (size - 4) & 0x7ffffff;
    fn_801BA58C(heap, block, 0, 0);
}

// The same for the memory from `start` to `end`.
void fn_801BA550(MemHeap* heap, char* start, char* end) { fn_801BA518(heap, start, end - start); }

// Writes the header of a block without alignment that reaches from `start` to `end`.
MemBlock* fn_801BA574(void* start, void* end) {
    MemBlock* block = (MemBlock*)start;
    block->hdr = ((unsigned)PORT_ADDR(end) - (unsigned)PORT_ADDR(start) - 4) & 0x7ffffff;
    return block;
}

// Puts a block into the free list, joined with the free blocks that touch it. Returns the block that contains it.
// The last two arguments (1, 1 when memory is freed, otherwise 0, 0) are ignored.
MemBlock* fn_801BA58C(MemHeap* heap, MemBlock* block, int, int) {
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
            do { if (!lbl_80405634) lbl_80405634 = 0; } while (0);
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
            fn_801BA2A0(heap, next);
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
char* fn_801BA7E4(MemBlock* block, unsigned cut) {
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
        fn_801BA550(heap, End(block), oldEnd);
    }
    return Payload(block);
}

// Resizes an allocation and keeps its alignment. Returns the new address, or 0 if there was no memory to grow; the old
// allocation is lost then.
char* fn_801BA914(char* memory, int newSize) {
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
            memory = fn_801BA7E4(block, cut);
        } else {
            char* moved = fn_801BA9B0(memory, newSize, 1u << (block->hdr >> 27));
            if (moved == memory) size = 0;
            memory = moved;
        }
    } while (0);
    OSUnlockMutex(gHeapMutex);
    return memory;
}

// Resizes an allocation and gives it another alignment: in place if the address fits and the memory behind it is free,
// otherwise by a copy. If there is no memory for the copy, returns 0 and still frees the old block.
char* fn_801BA9B0(char* memory, int newSize, unsigned align) {
    MemBlock* block = (MemBlock*)(memory - 4);
    OSLockMutex(gHeapMutex);
    while (block->hdr == (U32)kFiller) block = (MemBlock*)((char*)block - 4);
    align = fn_801BA314(align);
    int size;
    MEMBLOCK_GET_SIZE(size, block);
    int growth = newSize - size;
    MemHeap* heap = MemHeap__FindRegion(gMemPoolList, memory);
    MEMBLOCK_GET_SIZE(size, block);     // not used, but it decides the order of the code
    char* result;
    if (fn_801BA334(block, align) && heap) {
        if (growth == 0) {
            OSUnlockMutex(gHeapMutex);
            return memory;
        }
        if (growth < 0) {
            result = fn_801BA7E4(block, -growth);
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
                fn_801BA2A0(heap, behind);
                if ((unsigned)left < kMinRemainder) {
                    block->SetSize(block->Size() + behind->Size() + 4);
                } else {
                    block->SetSize(block->Size() + growth);
                    fn_801BA550(heap, End(block), End(behind));
                }
                char* payload = Payload(block);
                OSUnlockMutex(gHeapMutex);
                return payload;
            }
        }
    }
    result = (char*)MemAlloc(newSize, align);
    if (!result) {
        fn_801BA58C(heap, block, 1, 1);
        OSUnlockMutex(gHeapMutex);
        return 0;
    }
    CopyBytes(result, memory, block->Size());
    fn_801BA58C(heap, block, 1, 1);
    OSUnlockMutex(gHeapMutex);
    return result;
}

// Frees an allocation. Returns 0 if it belongs to no heap; the mutex stays locked in this case.
int MemFree(char* memory) {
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
    MemBlock* freed = fn_801BA58C(heap, block, 1, 1);
    OSUnlockMutex(gHeapMutex);
    size = block->Size();
    return freed != 0;
}

void MemHeap__SetLowWaterTracking(MemHeap* heap, int on) {
    if (on) heap->flags |= kFlagTrackLowWater;
    else heap->flags &= ~kFlagTrackLowWater;
    fn_801BAD74(heap);
}

// Whether the heap keeps its low-water mark up to date.
int fn_801BAD68(MemHeap* heap) { return heap->flags & kFlagTrackLowWater; }

// Forgets the low-water mark.
void fn_801BAD74(MemHeap* heap) { heap->lowWater = kNotTracked; }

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

// Called for each heap by fn_801B88C8; empty.
void fn_801BADE4(MemHeap*) {}

// Called with many pointers to allocated memory; empty.
void MemDebugStub(void*) {}

// Whether a heap is usable; always 1.
int fn_801BADEC(MemHeap*) { return 1; }

// First fit: the first free block that holds more than `size` bytes with this alignment.
MemBlock* fn_801BADF4(MemHeap* heap, int wanted, unsigned align) {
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
MemBlock* fn_801BAF7C(MemHeap* heap, int wanted, unsigned align) {
    MemBlock* best = 0;
    do { if (!lbl_80405634) lbl_80405634 = 0; } while (0);
    int bestSize = 0x7fffffff;
    MemBlock* block = heap->freeList;
    do { if (!lbl_80405634) lbl_80405634 = 0; } while (0);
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
MemBlock* fn_801BB134(MemHeap* heap, int wanted, unsigned align) {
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
void fn_801BB2BC(MemHeap* heap, int size, int align) { fn_801BADF4(heap, size, align); }

void fn_801BB2DC(MemHeap* heap, int size, int align) { fn_801BB134(heap, size, align); }

// Cuts an allocation out of the front of a free block. What is left before (because of the alignment) and behind it
// becomes a free block again if it is large enough. A new heap uses this one,
// and fn_801B9E58(1) selects it.
MemBlock* fn_801BB2FC(MemHeap* heap, MemBlock* block, int wanted, unsigned align) {
    int size;
    fn_801BA2A0(heap, block);
    SET_ALIGN(block, align);
    unsigned gap = Padding(block);
    if (gap > kMinRemainder) {
        char* end = End(block);
        SET_ALIGN(block, 1);
        block->SetSize(gap - 4);
        fn_801BA58C(heap, block, 0, 0);
        block = fn_801BA574(End(block), end);
        SET_ALIGN(block, align);
    }
    unsigned rest = block->Size() - wanted;
    rest &= ~3;
    if (rest > kMinRemainder) {
        block->SetSize(wanted);
        fn_801BA518(heap, End(block), rest);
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

// Cuts an allocation out of the back of a free block. fn_801B9E58(0) selects this one.
MemBlock* fn_801BB5F4(MemHeap* heap, MemBlock* block, int wanted, unsigned align) {
    fn_801BA2A0(heap, block);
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
        fn_801BA58C(heap, block, 0, 0);
        if (gap > kMinRemainder) {
            start -= gap;
            fn_801BA550(heap, start, end);
        }
        MemBlock* taken = fn_801BA574(End(block), start);
        SetAlign(taken, align);
        block = taken;
    } else {
        SetAlign(block, align);
    }
    return block;
}

// Prints the free blocks.
void fn_801BB860(MemHeap* heap) {
    for (MemBlock* block = heap->freeList; block; block = block->next) {
        int prev = fn_801B9D98(block->prev);
        int next = fn_801B9D98(block->next);
        MemHeap__PrintBlock(6, block, (int)"\x1b[32m", "FreeBlock (p:%s, n:%s)", prev, next);
    }
}

static inline int HasMainHeap() {
    int has = 1;
    if (!gHeapInfo.mainHeap) has = 0;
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
        if (MemHeap__FindRegion(gMemPoolList, memory)) MemFree((char*)memory);
    }
}

// The operator delete[].
void Heap_DeleteArray(void* memory) {
    if (HasMainHeap()) {
        if (MemHeap__FindRegion(gMemPoolList, memory)) MemFree((char*)memory);
    }
}

// Sets the alignment of the next new or new[] only; the default is 8.
void fn_801BBAA8(unsigned align) {
    if (align > 8) gNewAlign = align;
}
}
