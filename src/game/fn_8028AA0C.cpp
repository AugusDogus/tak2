#include "port/types.h"
extern "C" void memset(void*, int, int);
struct Node { GP(Node) next; char body[0x34]; S32 inUse; char rest[0x5c - 0x3c]; };
struct List { GP(Node) head; GP(Node) tail; S32 count; };
struct Mgr {
    S32 count;                           // +0x00
    GP(Node) records;                       // +0x04
    List free;                           // +0x08
    List used;                           // +0x14
    List done;                           // +0x20
    char pad2c[4];
    F32 f30, f34, f38;
    char pad3c[0x48 - 0x3c];
    F32 f48;
    S32 w4c;
    char rest[0x90 - 0x50];
};
extern "C" {
extern Mgr lbl_803D6224;
extern const F32 lbl_80383A7C[];       // 0.2
extern const F32 lbl_80383A80[];       // 1.0
char* MemAlloc(int, int);             // aligned heap allocation
void fn_801BBAB8(List*, int);            // list ctor
void SList__LinkArray(List*, Node*, int, int);   // chain array elements into list
}
// Init: n records (0x5c bytes) on the free list, three lists, default parameters.
extern "C" void SceneLights__Initialize(int n)
{
    memset(&lbl_803D6224, 0, 0x90);
    lbl_803D6224.count = n;
    lbl_803D6224.records = (Node*)MemAlloc(n * 0x5c, 8);
    fn_801BBAB8(&lbl_803D6224.free, 0);
    SList__LinkArray(&lbl_803D6224.free, lbl_803D6224.records, lbl_803D6224.count, 0x5c);
    fn_801BBAB8(&lbl_803D6224.used, 0);
    fn_801BBAB8(&lbl_803D6224.done, 0);
    for (Node* p = lbl_803D6224.free.head; p; p = p->next) p->inUse = 0;
    Mgr* m = &lbl_803D6224;
    float z = lbl_80383A7C[0];
    m->w4c = 0;
    m->f48 = lbl_80383A80[0];
    m->f30 = z;
    m->f34 = z;
    m->f38 = z;
}
