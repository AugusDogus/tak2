#include "port/types.h"
struct Ent { S32 a; U16 h4; U16 pad; S32 b; U16 hc; char pad2[0xa]; };
struct Pools { GP(Ent) ptr[3]; S32 cnt[3]; };
extern "C" {
extern Pools lbl_803DAF08;
void fn_802BF038(int, int);
void fn_801BAC74(void*);
}
extern "C" void fn_802B88F4(void)
{
    for (int i = 0; i < 3; i++) {
        if (lbl_803DAF08.ptr[i]) {
            for (int k = 0; k < lbl_803DAF08.cnt[i]; k++) {
                if (lbl_803DAF08.ptr[i][k].h4) fn_802BF038(lbl_803DAF08.ptr[i][k].h4, 0);
                if (lbl_803DAF08.ptr[i][k].hc) fn_802BF038(lbl_803DAF08.ptr[i][k].hc, 0);
            }
            fn_801BAC74(lbl_803DAF08.ptr[i]);
            lbl_803DAF08.ptr[i] = 0;
            lbl_803DAF08.cnt[i] = 0;
        }
    }
}
