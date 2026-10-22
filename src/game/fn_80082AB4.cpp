#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void* memset(void*, int, unsigned int);
void* memcpy(void*, const void*, ...);
void* memmove(void*, const void*, unsigned int);
extern char lbl_80368778[];
extern char lbl_803D5340[];
extern char lbl_803D53E4[];
extern char lbl_80354D1C[];
extern char lbl_80354D34[];
extern char lbl_80354D3C[];
extern GP(char) lbl_80405788;
extern GP(char) lbl_80404F80;
extern GP(char)* lbl_80404F84;
extern GP(char) lbl_80404F90;
extern GP(char) lbl_80404F94;
void fn_801CA3F4(char*);
void fn_801CA53C(char*, char*, int);
S32* fn_801CB364(char*, char*, int, int);
int fn_8025C378(char*, char*, int, int);
int fn_8025D1F4(char*, char*, char*);
char* fn_802640DC(int);
}
struct Blocks {
    GP(GP(char)) data; S32 count; S32 cap; S32 grow; S32 clearOnFree; S32 f14;
    // Append; 0 when the grown storage could not be allocated.
    int Add(char* v) {
        int i = count;
        if (count == cap) {
            int oldSize = count * 4;
            int newSize = (count + grow) * 4;
            GP(char)* nd = (GP(char)*)new char[newSize];
            if (!nd) return 0;
            if (data) {
                memcpy(nd, data, oldSize);
                if (data) delete data;
            }
            data = nd;
            cap = cap + grow;
            if (clearOnFree) memset((char*)nd + oldSize, 0, newSize - oldSize);
        }
        GP(char)* at = data + i;
        int tail = count - i;
        if (tail) memmove(at + 1, at, tail * 4);
        data[i] = v;
        count++;
        return 1;
    }
};
struct Pool { GP(char) free; S32 per; GP(Blocks) blocks; S32 fc; };
// Constructor of the napalm-blob manager: base, vtable, empty list, a pool of 16-entry blocks
// (0x1c8 bytes each, chained onto the free list), message registration, the "replace\\napalmblob.dbl"
// model entry and the "Napalm" sound bank (owns its literal).
extern "C" char* fn_80082AB4(char* o)
{
    Pool* pool = &F(Pool, o, 0x2c);
    fn_801CA3F4(o);
    F(char*, o, 0x18) = lbl_80368778;
    F(int, o, 0x20) = 0;
    F(int, o, 0x1c) = 0;
    F(int, o, 0x28) = 0;
    F(int, o, 0x24) = 0;
    pool->per = 0x10;
    pool->free = 0;
    pool->fc = 0;
    Blocks* b;
    if (pool->per == 0) {
        b = (Blocks*)::operator new(0x18);
        b->data = (GP(char)*)new char[4];
        b->cap = 1;
        b->f14 = 0;
        b->count = 0;
        b->grow = 0;
    } else {
        b = (Blocks*)::operator new(0x18);
        b->data = (GP(char)*)new char[0x20];
        b->cap = 8;
        b->grow = 4;
        b->f14 = 0;
        b->count = 0;
    }
    b->clearOnFree = 0;
    pool->blocks = b;
    char* blk = new char[0x1c80];
    if (blk && pool->blocks->Add(blk)) {
        char* first;
        char* last;
        char* e = blk;
        for (int i = 0; i < 16; i++) {
            if (i == 0) first = e;
            if (i == 15) last = e;
            *(GP(char)*)e = e + 0x1c8;
            e += 0x1c8;
        }
        *(GP(char)*)last = pool->free;
        pool->free = first;
    }
    fn_801CA53C(lbl_803D5340, o, 0xa0000);
    F(int, o, 0x40) = 0;
    S32* r = fn_801CB364(lbl_803D53E4, lbl_80354D1C, 0, 0);
    if (r) {
        lbl_80404F80 = (char*)r[0];
        lbl_80404F84 = (GP(char)*)r[1];
        char* base = lbl_80404F80;
        if (!base) base = *lbl_80404F84;
        lbl_80404F94 = base + 4;
        lbl_80404F90 = base + 0x14;
        F(int, o, 0x40) = 1;
    }
    fn_8025C378(lbl_80405788, lbl_80354D34, 8, 3);
    int h = fn_8025D1F4(lbl_80405788, lbl_80354D3C, lbl_80354D34);
    F(int, o, 0x3c) = h;
    F(float, fn_802640DC(h), 8) = 20.0f;
    return o;
}
// ppcdiff-run: PPC_RET=fn_801CB364=0x92600000 PPC_POKE=0x92600000=0x92610000,0x92600004=0x92620000
// ppcdiff-run: PPC_RET=fn_801CB364=0x92600000 PPC_POKE=0x92600000=0,0x92600004=0x92620000,0x92620000=0x92630000
// ppcdiff-run: PPC_RET=fn_801CB364=0
// ppcdiff-run: PPC_RETSEQ=fn_801BB95C=0x92700000/0 PPC_RET=fn_801CB364=0
