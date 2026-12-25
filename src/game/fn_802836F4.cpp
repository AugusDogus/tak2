#include "port/types.h"
struct E { S32 ref; char pad[0xc]; };
struct O { S32 count; E e[1]; };
extern "C" void* dblGetItem(void*, int);
extern "C" void ParticleLibrary__ResolveDefs(O* o, void* t)
{
    E* e = o->e;
    for (int i = 0; i < o->count; i++) {
        if (!(((unsigned char*)e)[0xd] & 2)) e->ref = (int)dblGetItem(t, e->ref);
        e++;
    }
}
