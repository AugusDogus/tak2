#include "port/types.h"
// Heap block header word: bits 0-26 signed payload size, bits 27-31 log2 alignment.
#define GET_SIZE(s, b) s = (b)->hdr & 0x7ffffff; if ((b)->hdr & 0x4000000) s |= 0xf8000000
struct Block { U32 hdr; };
extern "C" {
extern char lbl_803D49A0[];
void fn_8019DD60(void*); void fn_8019DE3C(void*);
char* fn_801BA7E4(Block*, int); char* fn_801BA9B0(char*, int, unsigned);
}
// Resize the allocation p to `want` bytes, keeping its alignment: shrink in place or let
// fn_801BA9B0 grow it. The do/while(0) blocks are statement macros of the original (as in
// fn_801BA58C); size is not read after `cut`, but its tests decide the register allocation.
extern "C" char* fn_801BA914(char* p, int want) {
    int size;
    int cut;
    fn_8019DD60(lbl_803D49A0);
    Block* b = (Block*)(p - 4);
    while (b->hdr == 0xffffffff) b = (Block*)((char*)b - 4);   // skip the alignment filler
    GET_SIZE(size, b);
    do { cut = size - want; } while (0);
    do {
        do { if (want & 3) size = 0; } while (0);
        if (cut > 0) {
            p = fn_801BA7E4(b, cut);
        } else {
            char* q = fn_801BA9B0(p, want, 1u << (b->hdr >> 27));
            if (q == p) size = 0;
            p = q;
        }
    } while (0);
    fn_8019DE3C(lbl_803D49A0);
    return p;
}
