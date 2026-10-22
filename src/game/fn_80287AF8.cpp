#include "port/types.h"
extern "C" void memset(void*, int, int);
struct Rec { unsigned char kind, b1; U16 h2; S32 w4; char rest[0x88 - 8]; };
struct List { GP(Rec) head; GP(Rec) tail; S32 count; };
struct Mgr { List free; List used; GP(Rec) records; S32 pad1c; S32 count; S32 w24; S16 h28; GP(GP(Rec)) order; char pad[0x38 - 0x30]; };
extern "C" {
extern Mgr lbl_803D6EAC;
char* fn_801BA0CC(int, int);             // aligned heap allocation
void fn_801BBAB8(List*, int);            // list ctor (link offset)
void fn_801BBACC(List*, Rec*, int, int); // chain array elements into list
}
// Init: n records (0x88 bytes, link at +0x84) on the free list, an order array, kind 2.
extern "C" int fn_80287AF8(int n)
{
    Mgr* m = &lbl_803D6EAC;
    memset(m, 0, 0x38);
    m->h28 = -0x7000;
    m->w24 = 0;
    if (!n) return 1;
    m->count = n;
    m->records = (Rec*)fn_801BA0CC(n * 0x88, 8);
    fn_801BBAB8(&m->free, 0x84);
    fn_801BBACC(&m->free, m->records, m->count, 0x88);
    fn_801BBAB8(&m->used, 0x84);
    m->order = (GP(Rec)*)fn_801BA0CC(m->count << 2, 8);
    Rec* r = m->records;
    for (int i = 0; i < m->count; i++) {
        r->kind = 2;
        r->b1 = 0;
        r->h2 = 0;
        r->w4 = 0;
        r++;
    }
    return 1;
}
