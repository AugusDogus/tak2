#include "port/types.h"
extern "C" { extern const F32 lbl_8038392C[]; int dblGetItem(int a, int b); }
struct O { S32 t[2]; F32 f[2]; };
extern "C" void Database__FixupChunk98Element(O* o, int a) {
    float k = lbl_8038392C[0];
    int found = 0;
    for (int i = 0; i < 2; i++) {
        if (found) o->t[i] = 0;
        else o->t[i] = dblGetItem(a, o->t[i]);
        if (o->f[i] == k) found = 1;
    }
}
