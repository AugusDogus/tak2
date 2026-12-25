// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
typedef struct WNode {
    char pad[2];
    U16 flags;
    char pad2[128];
    GP(struct WNode) next;
} WNode;
typedef struct {
    char pad0[12];
    GP(WNode) head;
    char pad1[28];
    GP(WNode)*arr;
    S32 cnt;
} WSt2;
extern WSt2 lbl_803D6EAC;
}
extern "C" int WindMgr__CollectActive(void *mgr, unsigned int mask) {
    WNode *n;
    lbl_803D6EAC.cnt = 0;
    n = lbl_803D6EAC.head;
    if (n != 0) {
        do {
            WNode *cur;
            unsigned short f;
            cur = n;
            n = n->next;
            f = cur->flags;
            if ((f & 512) && (f & mask)) {
                lbl_803D6EAC.arr[lbl_803D6EAC.cnt++] = cur;
            }
        } while (n != 0);
    }
    return lbl_803D6EAC.cnt;
}
