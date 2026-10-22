#include "port/types.h"
struct V3 { F32 x, y, z; V3() {} V3(float a, float b, float c) : x(a), y(b), z(c) {} };
struct M { F32 m[16]; };
struct O { char pad[0x18]; S32 n1; char pad1[0x54 - 0x1c]; S32 n0; char pad2[0x78 - 0x58]; GP(V3) in0; GP(V3) in1; };
static inline V3 Tx(const V3& v, const M* m)
{
    return V3(v.x * m->m[0] + v.y * m->m[4] + v.z * m->m[8] + m->m[12],
              v.x * m->m[1] + v.y * m->m[5] + v.z * m->m[9] + m->m[13],
              v.x * m->m[2] + v.y * m->m[6] + v.z * m->m[10] + m->m[14]);
}
extern "C" void fn_8026F560(O* o, M* m)
{
    for (int i = 0; i < o->n0; i++)
        {
            V3 t = Tx(o->in0[i], m);
            ((V3*)*(GP(char)*)((char*)o + 0x58))[i] = t;
        }
    for (int i = 0; i < o->n1; i++)
        {
            V3 t = Tx(o->in1[i], m);
            ((V3*)*(GP(char)*)((char*)o + 0x1c))[i] = t;
        }
}
