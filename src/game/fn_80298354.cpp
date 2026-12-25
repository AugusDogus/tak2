#include "port/types.h"
extern "C" void memset(void*, int, int);
struct Node { GP(Node) next; char body[0xa0 - 4]; S32 inUse; };
struct List { GP(Node) head; GP(Node) tail; S32 count; };
struct Mgr { GP(Node) records; List free; List used; int pad[(0x20 - 0x1c) / 4]; S32 count; char rest[0x2c - 0x24]; };
extern "C" {
extern Mgr lbl_803D6F58;
extern S32 lbl_803D6F7C[];                           // ready flag
char* MemAlloc(int, int);             // aligned heap allocation
void fn_801BBAB8(List*, int);            // list ctor
void SList__LinkArray(List*, Node*, int, int);   // chain array elements into list
}
// Init the manager with n records (0xa4 bytes) on its free list, each marked unused.
extern "C" void fn_80298354(int n)
{
    memset(&lbl_803D6F58, 0, 0x2c);
    lbl_803D6F58.count = n;
    lbl_803D6F58.records = (Node*)MemAlloc(n * 0xa4, 8);
    fn_801BBAB8(&lbl_803D6F58.free, 0);
    SList__LinkArray(&lbl_803D6F58.free, lbl_803D6F58.records, lbl_803D6F58.count, 0xa4);
    fn_801BBAB8(&lbl_803D6F58.used, 0);
    for (Node* p = lbl_803D6F58.free.head; p; p = p->next) p->inUse = 0;
    lbl_803D6F7C[0] = 1;
}
