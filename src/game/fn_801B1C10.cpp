#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct M9 { F32 a, b, c, d, e, f, g, h, i; };
struct I3 { S32 a, b, c; };
static inline void Cp(M9* d, M9* s) {
    d->a = s->a; d->b = s->b; d->c = s->c; d->d = s->d; d->e = s->e; d->f = s->f; d->g = s->g; d->h = s->h; d->i = s->i;
}
extern "C" void fn_801B1C10(char* p, F32* o0, M9* o1, I3* o2, M9* o3, I3* o4, I3* o5) {
    *o0 = F(float, p, 0x19c);
    Cp(o1, &F(M9, p, 0x1a4));
    *o2 = F(I3, p, 0x21c);
    Cp(o3, &F(M9, p, 0x228));
    *o4 = F(I3, p, 0x24c);
    *o5 = F(I3, p, 0x258);
}
