#include "port/types.h"
extern "C" void memset(void*, int, int);
struct Node { GP(Node) next; char body[0x14]; S32 inUse; char rest[0x94 - 0x1c]; };
struct IList { GP(Node) head; GP(Node) tail; S32 count; S32 link; };
struct Mgr {
    S32 count;                           // +0x00
    GP(Node) records;                       // +0x04
    IList free;                          // +0x08
    IList used;                          // +0x18
    S32 pad28;
    S32 w2c;                             // +0x2c
    S32 pad30;
    GP(char) a60;                           // +0x34 count x 0x60
    GP(char) a40;                           // +0x38 count x 0x40
    GP(char) a20;                           // +0x3c count x 0x20
    S32 pad40[4];
    S32 slots[40];                       // +0x50
};
extern "C" {
extern Mgr lbl_803D6F84;
extern S32 lbl_803D7074[];
char* MemAlloc(int, int);             // aligned heap allocation
void fn_801B7878(IList*, int, int);      // intrusive list ctor
void fn_801B7890(IList*, Node*, int, int);   // chain array elements into list
}
// Init: n records (0x94 bytes) on the free list, three per-record arrays, cleared slots.
extern "C" void EffectHandle__InitializeSystem(int n)
{
    memset(&lbl_803D6F84, 0, 0xf4);
    lbl_803D6F84.w2c = 0;
    lbl_803D6F84.count = n;
    lbl_803D6F84.records = (Node*)MemAlloc(n * 0x94, 8);
    fn_801B7878(&lbl_803D6F84.free, 0, 4);
    fn_801B7890(&lbl_803D6F84.free, lbl_803D6F84.records, lbl_803D6F84.count, 0x94);
    fn_801B7878(&lbl_803D6F84.used, 0, 4);
    for (Node* p = lbl_803D6F84.free.head; p; p = p->next) p->inUse = 0;
    lbl_803D6F84.a60 = MemAlloc(lbl_803D6F84.count * 0x60, 8);
    lbl_803D6F84.a40 = MemAlloc(lbl_803D6F84.count << 6, 8);
    lbl_803D6F84.a20 = MemAlloc(lbl_803D6F84.count << 5, 8);
    for (int i = 39; i >= 0; i--) lbl_803D6F84.slots[i] = 0;
    lbl_803D7074[0] = 0;
}
