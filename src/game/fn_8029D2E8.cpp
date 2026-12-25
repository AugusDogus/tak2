#include "port/types.h"
extern "C" void memset(void*, int, int);
struct Node { GP(Node) next; char body[0x90 - 4]; S32 inUse; };
struct List { GP(Node) head; GP(Node) tail; S32 count; };
struct Mgr { GP(Node) records; List free; List used; int pad[(0x20 - 0x1c) / 4]; S32 count; char rest[0x3c - 0x24]; };
extern "C" {
extern Mgr lbl_803D6D1C;
extern S32 lbl_803D6D40[];                           // ready flag
char* MemAlloc(int, int);             // aligned heap allocation
void fn_801BBAB8(List*, int);            // list ctor
void SList__LinkArray(List*, Node*, int, int);   // chain array elements into list
}
// Init the manager with n records (0x98 bytes) on its free list, each marked unused.
extern "C" void fn_8029D2E8(int n)
{
    memset(&lbl_803D6D1C, 0, 0x3c);
    lbl_803D6D1C.count = n;
    lbl_803D6D1C.records = (Node*)MemAlloc(n * 0x98, 8);
    fn_801BBAB8(&lbl_803D6D1C.free, 0);
    SList__LinkArray(&lbl_803D6D1C.free, lbl_803D6D1C.records, lbl_803D6D1C.count, 0x98);
    fn_801BBAB8(&lbl_803D6D1C.used, 0);
    for (Node* p = lbl_803D6D1C.free.head; p; p = p->next) p->inUse = 0;
    lbl_803D6D40[0] = 1;
}
