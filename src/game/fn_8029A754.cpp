// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
typedef struct {
    char pad[0x40];
    U32 base;
    U32 total;
    U32 start[5];
    U32 count[5];
} Buckets;
extern Buckets lbl_803D6A08;
}
extern "C" void SceneMgr__LayoutBuckets(void)
{
    lbl_803D6A08.total = 0;
    for (int i = 0; i < 5; i++) {
        lbl_803D6A08.start[i] = lbl_803D6A08.base + (lbl_803D6A08.total << 2);
        lbl_803D6A08.total += lbl_803D6A08.count[i];
    }
}
