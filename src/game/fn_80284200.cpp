#include "port/types.h"
extern "C" void memset(void*, int, int);
struct Rec { S32 w0; char pad[0x34]; U16 h38; char rest[0x50 - 0x3a]; };
struct List { GP(Rec) head; GP(Rec) tail; S32 count; };
struct Mgr { List free; List used; GP(Rec) records; S32 pad1c; S32 count; char rest[0x3c - 0x24]; };
extern "C" {
extern Mgr lbl_803D61E8;
char* MemAlloc(int, int);             // aligned heap allocation
void fn_801BBAB8(List*, int);            // list ctor (link offset)
void SList__LinkArray(List*, Rec*, int, int); // chain array elements into list
}
// Init: n records (0x50 bytes, link at +4) on the free list, cleared.
static inline void Inline1(GP(Rec)* p, Rec* v) { *p = v; }
extern "C" int fn_80284200(int n)
{
    memset(&lbl_803D61E8, 0, 0x3c);
    if (!n) return 1;
    Mgr* m = &lbl_803D61E8;
    m->count = n;
    Inline1(&(&lbl_803D61E8)->records, (Rec*)MemAlloc(n * 0x50, 8));
    fn_801BBAB8(&m->free, 4);
    SList__LinkArray(&m->free, m->records, m->count, 0x50);
    fn_801BBAB8(&m->used, 4);
    Rec* r = (&lbl_803D61E8)->records;
    for (int i = 0; i < (&lbl_803D61E8)->count; i++) {
        r->w0 = 0;
        r->h38 = 0;
        r++;
    }
    return 1;
}
