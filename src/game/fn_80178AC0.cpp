#include "port/types.h"
struct Key { S32 id; S32 state; };
struct Combo { char pad[0x14]; S32 kind; S32 n18; Key keys[8]; };
struct Trail { char pad[0x5c]; GP(Combo) combo; };
extern "C" int fn_80119BE8(char*, int);
extern "C" int fn_80178AC0(Trail* p, char* pad) {
    int ok = 1;
    for (int i = 0; i <= 7; i++) {
        int k = p->combo->keys[i].state;
        if (k == 0) break;
        if (k == 3 && !fn_80119BE8(pad, p->combo->keys[i].id)) {
            ok = 0;
            break;
        }
    }
    return ok;
}
