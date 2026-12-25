#include "port/types.h"
extern "C" void* memset(void*, int, unsigned);
struct Node { GP(Node) next; S32 inUse; char body[0x3a8 - 8]; };
struct List { GP(Node) head; GP(Node) tail; S32 count; };
struct Item { char b[0x18]; };
struct Mgr {
    GP(Node) records;                       // +0x00
    List free;                           // +0x04
    List used;                           // +0x10
    S32 pad1c;
    S32 count;                           // +0x20
    GP(Item) items;                         // +0x24
    S32 nItems;                          // +0x28
    S32 ready2c, ready30;                // +0x2c
    char rest[0xac - 0x34];
};
extern "C" {
extern Mgr lbl_803D6A08;
char* MemAlloc(int, int);             // aligned heap allocation
void fn_801BBAB8(List*, int);            // list ctor
void SList__LinkArray(List*, Node*, int, int);   // chain array elements into list
void fn_80281F58(Item*);                 // item ctor
}
// Init the manager: n records (0x3a8 bytes) on its free list, m items (0x18 bytes) constructed.
extern "C" void fn_8029A404(int n, int m)
{
    memset(&lbl_803D6A08, 0, 0xac);
    lbl_803D6A08.count = n;
    lbl_803D6A08.records = (Node*)MemAlloc(n * 0x3a8, 8);
    fn_801BBAB8(&lbl_803D6A08.free, 0);
    SList__LinkArray(&lbl_803D6A08.free, lbl_803D6A08.records, lbl_803D6A08.count, 0x3a8);
    fn_801BBAB8(&lbl_803D6A08.used, 0);
    for (Node* p = lbl_803D6A08.free.head; p; p = p->next) p->inUse = 0;
    Mgr* h = &lbl_803D6A08;
    h->nItems = m;
    h->items = (Item*)MemAlloc(m * 0x18, 8);
    for (int i = 0; i < lbl_803D6A08.nItems; i++) fn_80281F58(&lbl_803D6A08.items[i]);
    lbl_803D6A08.ready2c = 1;
    lbl_803D6A08.ready30 = 1;
}
