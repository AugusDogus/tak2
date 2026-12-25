#include "port/types.h"
extern "C" { int strcasecmp(char* a, char* b); int fn_801CEB2C(int h, char* buf, int n); int sscanf(char* s, char* f, ...); extern char lbl_8038A12C[]; extern char lbl_8038A138[]; }
struct O { S32 h; char pad[0x28]; GP(S16) p2c; };
extern "C" int fn_802E7A50(O* o, char* name, int i) {
    char buf[0x50];
    int tmp;
    if (strcasecmp(name, lbl_8038A12C) == 0) {
        if (fn_801CEB2C(o->h, buf, 0x50) > 0) {
            if (sscanf(buf, lbl_8038A138, &tmp) == 1) {
                o->p2c[i] = (short)tmp;
                return 1;
            }
        }
    }
    return 0;
}
