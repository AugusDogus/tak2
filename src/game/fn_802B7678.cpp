#include "port/types.h"
extern "C" void memset(void*, int, int);
struct Mgr {
    S32 count;                           // +0x00
    U16 n4;                   // +0x04
    char pad[0xb8 - 6];
    S32 wb8;                             // +0xb8
    GP(char) records;                       // +0xbc count x 0x4c bytes
    char free[0xc];                      // +0xc0 free list
    char used[0xc];                      // +0xcc
    char other[0xc];                     // +0xd8
    char pad2[0xf0 - 0xe4];
};
extern "C" {
extern Mgr lbl_803DAE68;
char* MemAlloc(int, int);             // aligned heap allocation
void fn_801BBAB8(char*, int);            // list ctor
void SList__LinkArray(char*, char*, int, int);   // chain array elements into list
void TexBind__InitTable(void);
void fn_802B7720(void);
}
// Init the manager with n records (0x4c bytes each) on its free list.
extern "C" int fn_802B7678(int n)
{
    memset(&lbl_803DAE68, 0, 0xf0);
    lbl_803DAE68.n4 = 0;
    lbl_803DAE68.wb8 = 0;
    lbl_803DAE68.count = n;
    lbl_803DAE68.records = MemAlloc(n * 0x4c, 8);
    fn_801BBAB8(lbl_803DAE68.free, 0);
    SList__LinkArray(lbl_803DAE68.free, lbl_803DAE68.records, lbl_803DAE68.count, 0x4c);
    fn_801BBAB8(lbl_803DAE68.used, 0);
    fn_801BBAB8(lbl_803DAE68.other, 0);
    TexBind__InitTable();
    fn_802B7720();
    return 1;
}
