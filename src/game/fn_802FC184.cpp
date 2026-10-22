#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_RET=fn_802FEFA4=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
extern "C" int fn_802FEFA4(void* e, char* a, char* b);
extern "C" const float lbl_8038A838[];
struct Ring { GP(GP(void)) a; S32 n; };
struct O { GP(Ring) r; };
extern "C" int fn_802FC184(O* o, char* a, char* b, F32* out) {
    unsigned i = 0;
    unsigned n = o->r->n;
    if (i < n) {
        float z = lbl_8038A838[0];
        int nz = out != 0;
        do {
            Ring* r = o->r; int m = r->n; int k = i;
            while (k < 0) k += m;
            GP(void)* v = r->a;
            while (k >= m) k -= m;
            if (fn_802FEFA4(v[k], a, b)) {
                if (nz) { out[2] = z; out[0] = z; out[1] = z; }
                return i;
            }
            i++;
        } while (i < n);
    }
    return -1;
}
