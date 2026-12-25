#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_VRET=1 PPC_FEWVALS=2
// ppcdiff-run: PPC_RET=fn_801BA0CC=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2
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
extern char lbl_803D49A0[]; extern GP(Heap) lbl_80405F34;
void fn_8019DD60(void*); void fn_8019DE3C(void*);
int fn_801BA314(unsigned); Heap* fn_801BA238(Heap*, void*); int fn_801BA334(Block*, unsigned);
char* fn_801BA7E4(Block*, int); unsigned fn_801BD3EC(Block*); int fn_801BD324(Block*); int fn_801BD370(Block*);
Block* fn_801BA2E8(Heap*, void*); void fn_801BA2A0(Heap*, Block*); void fn_801BA550(Heap*, void*, void*);
char* fn_801BA0CC(int, int); int fn_801BA58C(Heap*, Block*, int, int);
void* CopyBytes(void*, const void*, unsigned) asm("memcpy");
}
static inline char* End(Block* b) { return (char*)b + (fn_801BD324(b) + 4) + fn_801BD370(b); }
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
    fn_8019DD60(lbl_803D49A0);
    while (b->hdr == 0xffffffff) b = (Block*)((char*)b - 4);
    align = fn_801BA314(align);
    int size;
    GET_SIZE(size, b);
    int diff = newSize - size;
    Heap* h = fn_801BA238(lbl_80405F34, p);
    GET_SIZE(size, b);   // unused, but it decides the schedule (as in fn_801BAC74)
    char* r;
    if (fn_801BA334(b, align) && h) {
        if (diff == 0) {
            fn_8019DE3C(lbl_803D49A0);
            return p;
        }
        if (diff < 0) {
            r = fn_801BA7E4(b, -diff);
            fn_8019DE3C(lbl_803D49A0);
            return r;
        }
        Block* nb = fn_801BA2E8(h, End(b));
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
                fn_8019DE3C(lbl_803D49A0);
                return d;
            }
        }
    }
    r = fn_801BA0CC(newSize, align);
    if (!r) {
        fn_801BA58C(h, b, 1, 1);
        fn_8019DE3C(lbl_803D49A0);
        return 0;
    }
    CopyBytes(r, p, b->Size());
    fn_801BA58C(h, b, 1, 1);
    fn_8019DE3C(lbl_803D49A0);
    return r;
}
