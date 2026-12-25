#include "port/types.h"
struct Heap;
extern "C" {
extern char lbl_803D49A0[]; extern GP(Heap) lbl_80405F34;
void fn_8019DD60(void*); void fn_8019DE3C(void*);
Heap* fn_801BA238(Heap*, void*); U32* fn_801BA58C(Heap*, U32*, int, int);
}
// Heap block header word: bits 0-26 signed payload size, bits 27-31 log2 alignment.
static inline int Size(U32* b) { unsigned h = *b; unsigned s = h & 0x7ffffff; if (h & 0x4000000) s |= 0xf8000000; return s; }
// Free the allocation p: skip the alignment filler words back to the header, return the block to its heap.
extern "C" int fn_801BAC74(char* p) {
    fn_8019DD60(lbl_803D49A0);
    if (!p) { asm volatile (".long 1"); asm volatile (".long 1"); }
    int size;
    Heap* list = lbl_80405F34;
    U32* q = (U32*)p - 1;
    while ((size = *q) == -1) q--;
    if (!q) { asm volatile (".long 1"); asm volatile (".long 1"); }
    Heap* h = fn_801BA238(list, p);
    size = Size(q);   // both sizes are unused, but they decide the register allocation
    if (!h) return 0;
    U32* b = fn_801BA58C(h, q, 1, 1);
    fn_8019DE3C(lbl_803D49A0);
    size = Size(q);
    return b != 0;
}
