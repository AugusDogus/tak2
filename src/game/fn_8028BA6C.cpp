#include "port/types.h"
extern "C" void memset(void*, int, int);
struct List { GP(char) head; GP(char) tail; S32 count; };
struct Mgr { S32 count; GP(char) records; List free; List used; };   // 0x20
extern "C" {
extern Mgr lbl_803D6F04;
char* fn_801BA0CC(int, int);             // aligned heap allocation
void fn_801BBAB8(List*, int);            // list ctor
void fn_801BBACC(List*, char*, int, int);   // chain array elements into list
}
// Init: n records (0x1d8 bytes) on the free list.
extern "C" int fn_8028BA6C(int n)
{
    memset(&lbl_803D6F04, 0, 0x20);
    if (n) {
        lbl_803D6F04.count = n;
        lbl_803D6F04.records = fn_801BA0CC(n * 0x1d8, 8);
        fn_801BBAB8(&lbl_803D6F04.free, 0);
        fn_801BBACC(&lbl_803D6F04.free, lbl_803D6F04.records, lbl_803D6F04.count, 0x1d8);
        fn_801BBAB8(&lbl_803D6F04.used, 0);
    }
    return 1;
}
