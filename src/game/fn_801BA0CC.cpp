#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
typedef void* (*AllocFn)(char*, int, int);
typedef char* (*InitFn)(char*, void*, int, int);
extern "C" {
extern char lbl_803D49A0[]; extern GP(char) lbl_80405F2C;
void fn_8019DD60(void*); void fn_8019DE3C(void*);
int fn_801BA314(int); void fn_801BB860(void*); int fn_801BA05C(void*); unsigned fn_801BD3EC(void*);
}
// Heap allocate size bytes with the given alignment through the current heap's callbacks.
extern "C" char* fn_801BA0CC(int size, int align) {
    fn_8019DD60(lbl_803D49A0);
    if (size == -1) asm volatile (".long 1");
    if (size == 0) asm volatile (".long 1");
    if ((unsigned)size <= 0x3b) size = 0x3c;
    if (size & 3) size = size + 4 - (size & 3);
    int a = fn_801BA314(align);
    void* blk = (*F(AllocFn, lbl_80405F2C, 0x1c))(lbl_80405F2C, size, a);
    if (!blk) fn_801BB860(lbl_80405F2C);
    if (!blk) {
        fn_8019DE3C(lbl_803D49A0);
        return 0;
    }
    char* h = (*F(InitFn, lbl_80405F2C, 0x20))(lbl_80405F2C, blk, size, a);
    if (F(int, lbl_80405F2C, 0xc) & 1) {
        int used = fn_801BA05C(lbl_80405F2C);
        if (used < F(int, lbl_80405F2C, 0x24)) F(int, lbl_80405F2C, 0x24) = used;
    }
    char* p = h + 4;
    unsigned mask = fn_801BD3EC(h);
    while ((unsigned)p & mask) { *(S32*)p = -1; p += 4; }
    if (!h) asm volatile (".long 1");
    if (!p) asm volatile (".long 1");
    fn_8019DE3C(lbl_803D49A0);
    return p;
}
