// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
void fn_80281F58(void *);

typedef struct {
    char pad[0x24];
    S32 nodeBase;
    S32 nodeCount;
} SceneGlobals;

extern SceneGlobals lbl_803D6A08[];

void *fn_8029BA24(void) {
    int i = 0;
    int off;

    if (i < lbl_803D6A08[0].nodeCount) {
        off = 0;
        do {
            if (PORT_F(S32, PORT_PTR(char, off + lbl_803D6A08[0].nodeBase), 0x14) < 0) {
                goto next;
            }
            fn_80281F58(PORT_PTR(char, off + lbl_803D6A08[0].nodeBase));
            PORT_F(S32, PORT_PTR(char, off + lbl_803D6A08[0].nodeBase), 0x14) |= 0x80000000;
            return PORT_PTR(char, lbl_803D6A08[0].nodeBase + off);
        next:
            i += 1;
            off += 0x18;
        } while (i < lbl_803D6A08[0].nodeCount);
    }
    return 0;
}
}
