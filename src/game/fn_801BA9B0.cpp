#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_VRET=1 PPC_FEWVALS=2
// ppcdiff-run: PPC_RET=fn_801BA0CC=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2
extern "C" {
extern char lbl_803D49A0[]; extern S32 lbl_80405F34;
void fn_8019DD60(void*); void fn_8019DE3C(void*);
unsigned fn_801BA314(unsigned); void* fn_801BA238(int, void*); int fn_801BA334(void*, unsigned);
char* fn_801BA7E4(void*, int); unsigned fn_801BD3EC(void*); int fn_801BD324(void*); int fn_801BD370(void*);
U32* fn_801BA2E8(void*, void*); void fn_801BA2A0(void*, void*); void fn_801BA550(void*, void*, void*);
char* fn_801BA0CC(int, int); void fn_801BA58C(void*, void*, int, int);
void* memcpy(void*, const void*, unsigned);
}
static inline int Size(unsigned h) { unsigned s = h & 0x7ffffff; if (h & 0x4000000) s |= 0xf8000000; return s; }
static inline char* End(void* b) { return (char*)b + fn_801BD324(b) + 4 + fn_801BD370(b); }
static inline char* Ceil(char* p, unsigned mask) { while ((unsigned)p & mask) p += 4; return p; }
static inline void SetSize(U32* b, int n) { *b = (*b & 0xf8000000) | (n & 0x7ffffff); }
// Grow or resize the allocation p to newSize (alignment align): in place when possible,
// otherwise allocate, copy and release the old block.
extern "C" char* fn_801BA9B0(char* p, int newSize, unsigned align) {
    U32* q = (U32*)(p - 4);
    fn_8019DD60(lbl_803D49A0);
    if (*(S32*)(p - 4) == -1) {
        do { q--; } while ((int)*q == -1);
    }
    align = fn_801BA314(align);
    int cur = Size(*q);
    void* h = fn_801BA238(lbl_80405F34, p);
    int diff = newSize - cur;
    char* r;
    if (fn_801BA334(q, align) && h) {
        if (diff == 0) {
            fn_8019DE3C(lbl_803D49A0);
            return p;
        }
        if (diff < 0) {
            r = fn_801BA7E4(q, -diff);
            goto done;
        }
        {
            U32* nb = fn_801BA2E8(h, End(q));
            if (nb) {
                if (diff & 3) diff = (diff & ~3) + 4;
                int left = Size(*nb) - (diff - 4);
                if (left >= 0) {
                    fn_801BA2A0(h, nb);
                    if ((unsigned)left <= 0x3f) {
                        SetSize(q, Size(*q) + Size(*nb) + 4);
                    } else {
                        SetSize(q, Size(*q) + diff);
                        fn_801BA550(h, End(q), End(nb));
                    }
                    char* np = Ceil((char*)q + 4, fn_801BD3EC(q));
                    fn_8019DE3C(lbl_803D49A0);
                    return np;
                }
            }
        }
    }
    r = fn_801BA0CC(newSize, align);
    if (!r) {
        fn_801BA58C(h, q, 1, 1);
        fn_8019DE3C(lbl_803D49A0);
        return 0;
    }
    memcpy(r, p, Size(*q));
    fn_801BA58C(h, q, 1, 1);
done:
    fn_8019DE3C(lbl_803D49A0);
    return r;
}
