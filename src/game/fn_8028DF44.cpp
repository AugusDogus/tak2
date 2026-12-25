// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
typedef struct Emitter {
    char pad[4];
    U32 flags;
    char pad2[180 - 8];
    GP(Emitter) next;
} Emitter;
extern char lbl_803D62B4[];
void fn_80293840(Emitter *);
void fn_8028DF44(void) {
    char *m = lbl_803D62B4;
    char *m2;
    Emitter *e;
    Emitter *cur;
    e = PORT_F(GP(Emitter), m, 1088);
    if (PORT_F(GP(Emitter), m, 1088) == 0) {
        return;
    }
    do {
        m2 = lbl_803D62B4;
        cur = e;
        e = e->next;
        if (PORT_F(S32, m2, 1328) == 0 || (cur->flags & 0x20000) != 0) {
            if ((cur->flags & 64) != 0) {
                fn_80293840(cur);
            }
        }
    } while (e != 0);
}
}
