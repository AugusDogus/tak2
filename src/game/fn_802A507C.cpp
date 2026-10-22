#include "port/types.h"
struct O { char pad[0xe8]; unsigned char a[4]; unsigned char b[3]; };
extern "C" void fn_802A507C(O* o, unsigned char* d, float t) {
    unsigned char* a = o->a;
    unsigned char* b = o->b;
    d[0] = b[0] + (int)(t * (float)(a[0] - b[0]));
    d[1] = b[1] + (int)(t * (float)(a[1] - b[1]));
    d[2] = b[2] + (int)(t * (float)(a[2] - b[2]));
}
