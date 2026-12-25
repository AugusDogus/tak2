#include "port/types.h"
extern "C" void memset(void*, int, int);
struct Rec { unsigned char kind, b1; char rest[0x4c - 2]; };
struct List { GP(Rec) head; GP(Rec) tail; S32 count; };
struct Mgr { S32 count; GP(Rec) records; List free; List used; };   // 0x20
extern "C" {
extern Mgr lbl_803D6EE4;
char* MemAlloc(int, int);             // aligned heap allocation
void fn_801BBAB8(List*, int);            // list ctor (link offset)
void SList__LinkArray(List*, Rec*, int, int); // chain array elements into list
}
// Init: n records (0x4c bytes, link at +4) on the free list, kind 7.
extern "C" int MatrixPool__Initialize(int n)
{
    memset(&lbl_803D6EE4, 0, 0x20);
    if (!n) return 1;
    lbl_803D6EE4.count = n;
    lbl_803D6EE4.records = (Rec*)MemAlloc(n * 0x4c, 8);
    fn_801BBAB8(&lbl_803D6EE4.free, 4);
    SList__LinkArray(&lbl_803D6EE4.free, lbl_803D6EE4.records, lbl_803D6EE4.count, 0x4c);
    fn_801BBAB8(&lbl_803D6EE4.used, 4);
    Rec* r = lbl_803D6EE4.records;
    for (int i = 0; i < lbl_803D6EE4.count; i++) {
        r->kind = 7;
        r->b1 = 0;
        r++;
    }
    return 1;
}
