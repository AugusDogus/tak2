// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
typedef struct SMDrawVT {
    char pad[16];
    S16 adjust;
    S16 pad2;
    GFN(void, draw, (void *, void *, void *, void *, F32));
} SMDrawVT;

typedef struct SMDrawItem {
    char pad[24];
    GP(SMDrawVT) vt;
} SMDrawItem;

extern U8 lbl_803D5FB8[];

void SecondaryModel__Draw(void *self, void *a, void *b, float f) {
    unsigned int i = 0;
    unsigned int baseAddr;
    SMDrawItem *it;
    SMDrawVT *vt;

    if (i < *(U16 *)((char *)*(GP(void) *)((char *)self + 4) + 50)) {
        do {
            baseAddr = *(U32 *)((char *)self + 24);
            it = PORT_PTR(SMDrawItem, (i * 28) + baseAddr);
            vt = it->vt;
            vt->draw((char *)it + vt->adjust, a, b, lbl_803D5FB8, f);
            i++;
        } while (i < *(U16 *)((char *)*(GP(void) *)((char *)self + 4) + 50));
    }
}
}
