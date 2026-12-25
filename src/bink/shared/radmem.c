/* Adapted from the n100f decompilation (github.com/mitsevox/n100f, CC0 1.0). */
#include "radmem.h"

/* dolphin/os.h, which this compiler does not accept */
typedef int OSHeapHandle;
extern volatile OSHeapHandle __OSCurrHeap;
void* OSAllocFromHeap(int heap, unsigned long size);
void OSFreeToHeap(int heap, void* ptr);

static RADMEMALLOC usermalloc = 0;
static RADMEMFREE userfree = 0;

void RADSetMemory(RADMEMALLOC a, RADMEMFREE f)
{
    usermalloc = a;
    userfree = f;
}

void* radmalloc(U32 size)
{
    U32 request;
    U8* p;
    U8 kind;
    U8 off;

    if (size == 0 || size == 0xFFFFFFFF)
        return 0;

    request = size + 64;

    if (usermalloc && (p = usermalloc(request)) != 0)
    {
        if (p == (U8*)-1)
            return 0;
        kind = 3;
    }
    else
    {
        p = OSAllocFromHeap(__OSCurrHeap, request);
        if (p == 0)
            return 0;
        kind = 0;
    }

    off = 64 - ((U32)p & 31);
    p += off;
    p[-1] = off;
    p[-2] = kind;
    if (kind == 3)
        ((RADMEMFREE*)p)[-2] = userfree;
    return p;
}

void radfree(void* ptr)
{
    U8* p = ptr;

    if (p)
    {
        if (p[-2] == 3)
            ((RADMEMFREE*)p)[-2](p - p[-1]);
        else
            OSFreeToHeap(__OSCurrHeap, p - p[-1]);
    }
}
