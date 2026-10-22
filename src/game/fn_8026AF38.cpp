#include "port/types.h"
struct V { F32 x, y, z; };
extern "C" { extern const F32 lbl_80381F14[]; float fn_8026AA14(void* a, void* b, void* c, float, float); float fn_8026AD54(void* o, V* a, V* b, V* c, float, float); float fn_8026ABB4(void* o, V* a, V* b, float, float); }
// Returns the callee's float (the caller fn_80267DC0 divides it); pf1 unchanged when both vectors are ~0 (retlive 2026-10-06).
extern "C" float fn_8026AF38(void* o, V* a, V* b, V* c, float pf1, float pf2) {
    V sa;
    sa.x = a->x * a->x; sa.y = a->y * a->y; sa.z = a->z * a->z;
    V sb;
    sb.x = c->x * c->x; sb.y = c->y * c->y; sb.z = c->z * c->z;
    float e = lbl_80381F14[0];
    int A = __builtin_fabsf(sa.x + sa.y + sa.z) < e;
    int B = __builtin_fabsf(sb.x + sb.y + sb.z) < e;
    int k = A * 2 + B;   // both flags materialised (fcmpu + mfcr LT) like the original: NaN counts as not small
    if (k & 2) {
        if (k & 1) return pf1;
        return fn_8026AA14(o, b, c, pf1, pf2);
    } else {
        if (k & 1) return fn_8026ABB4(o, a, b, pf1, pf2);   // a, b, f1, f2 pass through untouched
        else return fn_8026AD54(o, a, b, c, pf1, pf2);
    }
}
