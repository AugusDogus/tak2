#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
struct Ring { GP(GP(void)) a; S32 n; };
extern "C" void* fn_802FC418(GP(Ring)* o, int k) { Ring* r = *o; int n = r->n; while (k < 0) k += n; GP(void)* a = r->a; while (k >= n) k -= n; return a[k]; }
