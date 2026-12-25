#include "port/types.h"
struct Heap;
extern "C" {
extern char gHeapMutex[]; extern GP(Heap) gMemPoolList;
void OSLockMutex(void*); void OSUnlockMutex(void*);
Heap* MemHeap__FindRegion(Heap*, void*); U32* fn_801BA58C(Heap*, U32*, int, int);
}
// Heap block header word: bits 0-26 signed payload size, bits 27-31 log2 alignment.
static inline int Size(U32* b) { unsigned h = *b; unsigned s = h & 0x7ffffff; if (h & 0x4000000) s |= 0xf8000000; return s; }
// Free the allocation p: skip the alignment filler words back to the header, return the block to its heap.
extern "C" int MemFree(char* p) {
    OSLockMutex(gHeapMutex);
    if (!p) { asm volatile (".long 1"); asm volatile (".long 1"); }
    int size;
    Heap* list = gMemPoolList;
    U32* q = (U32*)p - 1;
    while ((size = *q) == -1) q--;
    if (!q) { asm volatile (".long 1"); asm volatile (".long 1"); }
    Heap* h = MemHeap__FindRegion(list, p);
    size = Size(q);   // both sizes are unused, but they decide the register allocation
    if (!h) return 0;
    U32* b = fn_801BA58C(h, q, 1, 1);
    OSUnlockMutex(gHeapMutex);
    size = Size(q);
    return b != 0;
}
