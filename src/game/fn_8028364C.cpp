#include "port/types.h"
struct T { U16 count; U16 flags; };
struct Q { U16 pad; U16 flags; S32 f4; };
extern "C" {
void Database__FixupPointerArray(T*);
int Database__GetObjectName(Q*);
int Database__FindInCurrentFile(int, int, int);
void* dblGetItem(T*, int);
void ParticleLibrary__ResolveDefs(void*, int);
}
extern "C" int Database__LoadChunk102(T* t, Q* q, GP(void)* a, GP(void)* b)
{
    Database__FixupPointerArray(t);
    int h = Database__FindInCurrentFile(0x65, Database__GetObjectName(q), 0);
    for (unsigned short i = 0; i < t->count; i++) ParticleLibrary__ResolveDefs(dblGetItem(t, i), h);
    q->flags &= ~1;
    *a = t;
    *b = (void*)q->f4;
    return 1;
}
