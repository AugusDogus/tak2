#include "port/types.h"
// Heap block header word: bits 0-26 signed payload size, bits 27-31 log2 alignment.
#define GET_SIZE(s, b) s = (b)->hdr & 0x7ffffff; if ((b)->hdr & 0x4000000) s |= 0xf8000000
struct Block {
    U32 hdr;
    GP(Block) next;
    GP(Block) prev;
    int Size() const
    {
        int s;
        GET_SIZE(s, this);
        return s;
    }
    void SetSize(int n) { hdr = (hdr & 0xf8000000) | (n & 0x7ffffff); }
};
struct Heap;
extern "C" {
extern char gHeapMutex[]; extern GP(Heap) gMemPoolList;
void OSLockMutex(void*); void OSUnlockMutex(void*);
int fn_801BA314(unsigned); Heap* MemHeap__FindRegion(Heap*, void*); int fn_801BA334(Block*, unsigned);
char* fn_801BA7E4(Block*, int); unsigned fn_801BD3EC(Block*); int MemBlock__AlignmentPadding(Block*); int fn_801BD370(Block*);
Block* MemHeap__FindFreeBlock(Heap*, void*); void fn_801BA2A0(Heap*, Block*); void fn_801BA550(Heap*, void*, void*);
char* MemAlloc(int, int); int fn_801BA58C(Heap*, Block*, int, int);
void* CopyBytes(void*, const void*, unsigned) asm("memcpy");
}
static inline char* End(Block* b) { return (char*)b + (MemBlock__AlignmentPadding(b) + 4) + fn_801BD370(b); }
static inline char* Data(Block* b)
{
    unsigned mask = fn_801BD3EC(b);
    char* p = (char*)b + 4;
    while ((unsigned)PORT_ADDR(p) & mask) p += 4;
    return p;
}
// Grow or resize the allocation p to newSize (alignment align): in place when possible,
// otherwise allocate, copy and release the old block.
extern "C" char* fn_801BA9B0(char* p, int newSize, unsigned align) {
    Block* b = (Block*)(p - 4);
    OSLockMutex(gHeapMutex);
    while (b->hdr == 0xffffffff) b = (Block*)((char*)b - 4);
    align = fn_801BA314(align);
    int size;
    GET_SIZE(size, b);
    int diff = newSize - size;
    Heap* h = MemHeap__FindRegion(gMemPoolList, p);
    GET_SIZE(size, b);   // unused, but it decides the schedule (as in MemFree)
    char* r;
    if (fn_801BA334(b, align) && h) {
        if (diff == 0) {
            OSUnlockMutex(gHeapMutex);
            return p;
        }
        if (diff < 0) {
            r = fn_801BA7E4(b, -diff);
            OSUnlockMutex(gHeapMutex);
            return r;
        }
        Block* nb = MemHeap__FindFreeBlock(h, End(b));
        if (nb) {
            if (diff & 3) diff = (diff & ~3) + 4;
            size = nb->Size();
            int more = diff - 4;
            int left = size - more;
            if (left >= 0) {
                fn_801BA2A0(h, nb);
                if ((unsigned)left <= 0x3f) {
                    b->SetSize(b->Size() + nb->Size() + 4);
                } else {
                    b->SetSize(b->Size() + diff);
                    fn_801BA550(h, End(b), End(nb));
                }
                char* d = Data(b);
                OSUnlockMutex(gHeapMutex);
                return d;
            }
        }
    }
    r = MemAlloc(newSize, align);
    if (!r) {
        fn_801BA58C(h, b, 1, 1);
        OSUnlockMutex(gHeapMutex);
        return 0;
    }
    CopyBytes(r, p, b->Size());
    fn_801BA58C(h, b, 1, 1);
    OSUnlockMutex(gHeapMutex);
    return r;
}
