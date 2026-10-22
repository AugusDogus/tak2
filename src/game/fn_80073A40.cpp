#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Track { char pad[0xc]; S32 size; char pad10[0x40 - 0x10]; S32 slot; char pad44[0x54 - 0x44]; S32 used; S32 pad58; U32 zoff; char rest[0xa0 - 0x60]; };
extern "C" {
int fn_80071190(char*, int);
void* memcpy(void*, const void*, ...);
}
// Remove a level's compressed data from the data area, moving the later blocks down.
extern "C" void fn_80073A40(char* o, int level)
{
    Track* tr = F(Track*, o, 0x30);
    if (level == 99) return;
    int t = fn_80071190(o, level);
    Track* p = &tr[t];
    if (!p->used) return;
    int s = p->size;
    unsigned off = p->zoff;
    int asz = s + (((s ^ 0xf) + 1) & 0xf);
    unsigned end = off + asz;
    Track* q = tr;
    for (int i = 0; i < 3; q++, i++) {
        if (i != t && q->slot != 99 && q->used && q->zoff >= end) q->zoff -= asz;
    }
    unsigned n = F(unsigned, o, 8) -= asz;
    if (n > off) {
        char* d = F(char*, o, 0x34) + off;
        memcpy(d, d + asz, n - off);
    }
}
