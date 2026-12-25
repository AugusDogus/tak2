#include "port/types.h"
extern "C" void memset(void*, int, int);
struct Rec { unsigned char kind, b1; U16 h2; char rest[0x2c - 4]; };
struct List { GP(Rec) head; GP(Rec) tail; S32 count; };
struct Mgr { List free; List used; GP(Rec) records; GP(GP(Rec)) order; char pad[0x24 - 0x20]; };
extern "C" {
extern Mgr lbl_803D6E88;
char* MemAlloc(int, int);             // aligned heap allocation
void fn_801BBAB8(List*, int);            // list ctor (link offset)
void SList__LinkArray(List*, Rec*, int, int); // chain array elements into list
}
// Init: n records (0x2c bytes, link at +0x28) on the free list, an order array, kind 8.
extern "C" int OscillatorPool__Initialize(int n)
{
    memset(&lbl_803D6E88, 0, 0x24);
    if (!n) return 1;
    Mgr* m = &lbl_803D6E88;
    m->records = (Rec*)MemAlloc(n * 0x2c, 8);
    fn_801BBAB8(&m->free, 0x28);
    SList__LinkArray(&m->free, m->records, n, 0x2c);
    fn_801BBAB8(&m->used, 0x28);
    m->order = (GP(Rec)*)MemAlloc(n << 2, 8);
    Rec* r = m->records;
    for (int i = 0; i < n; i++, r++) {
        r->kind = 8;
        r->b1 = 0;
        r->h2 = 0;
    }
    return 1;
}
