// ppcdiff-run: PPC_CMPVALS=1
#include "port/types.h"
struct E { S32 id; F32 t; };
struct Clock { F32 t; F32 b, c; };
extern "C" Clock lbl_803D527C;
extern "C" E lbl_803A2BC4[];
extern "C" int fn_8012ED18(char* p, S32* ids, int n)
{
    float t = lbl_803D527C.t;
    for (int i = 0; i < n; i++) {
        E* e = &lbl_803A2BC4[i];
        if (!((t < e->t || e->t == 0.0f) && (ids[i] == e->id || ids[i] == 0xff))) return 0;
    }
    return 1;
}
