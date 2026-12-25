// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
struct WindEntry { S8 kind; S8 b1; S16 h2; S32 w4; char pad[0x7c]; GP(WindEntry) next; };
struct WindList { S32 link; GP(WindEntry) head; GP(WindEntry) tail; };
struct WindMgr {
    WindList free;
    WindList active;
    GP(WindEntry) entries;
    S32 f1c;
    S32 count;
    S32 f24;
    S16 f28;
    GP(GP(WindEntry)) order;
    char pad[8];
};
void fn_801BBAB8(void*, int);
void SList__LinkArray(void*, void*, int, int);
void* MemAlloc(unsigned int, int);
void* memset(void*, int, U32);
extern WindMgr lbl_803D6EAC;
}
// Init: n records (0x88 bytes, link at +0x84) on the free list, an order array, kind 2.
extern "C" int WindMgr__Initialize(int count)
{
    memset(&lbl_803D6EAC, 0, sizeof(WindMgr));
    lbl_803D6EAC.f28 = 0x9000;
    lbl_803D6EAC.f24 = 0;
    if (count == 0)
        return 1;
    lbl_803D6EAC.count = count;
    lbl_803D6EAC.entries = (WindEntry*)MemAlloc(count * 0x88, 8);
    fn_801BBAB8(&lbl_803D6EAC.free, 0x84);
    SList__LinkArray(&lbl_803D6EAC.free, lbl_803D6EAC.entries, lbl_803D6EAC.count, 0x88);
    fn_801BBAB8(&lbl_803D6EAC.active, 0x84);
    lbl_803D6EAC.order = (GP(WindEntry)*)MemAlloc(lbl_803D6EAC.count * 4, 8);
    WindEntry* e = lbl_803D6EAC.entries;
    for (int i = 0; i < lbl_803D6EAC.count; i++, e++) {
        e->kind = 2;
        e->b1 = 0;
        e->h2 = 0;
        e->w4 = 0;
    }
    return 1;
}
