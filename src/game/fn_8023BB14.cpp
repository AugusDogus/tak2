#include "port/types.h"
struct V { F32 x, y, z; V() {} V(float a, float b, float c) { x = a; y = b; z = c; } };
struct M { F32 m[16]; };
struct O { char pad[0x80]; GP(char) p80; };
extern "C" V fn_8023BB14(O* o, V* in) {
    M* m = (M*)(o->p80 + 0x10);
    return V(in->x * m->m[0] + in->y * m->m[4] + in->z * m->m[8] + m->m[12],
             in->x * m->m[1] + in->y * m->m[5] + in->z * m->m[9] + m->m[13],
             in->x * m->m[2] + in->y * m->m[6] + in->z * m->m[10] + m->m[14]);
}
