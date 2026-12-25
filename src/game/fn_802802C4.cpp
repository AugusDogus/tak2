#include "port/types.h"
struct X { virtual ~X(); };
struct D { char pad[0x18]; S32 f18; };
struct L { GP(char) p0; S32 count, cap; GP(char) arr; };
extern "C" {
void* __builtin_new(unsigned);
void* fn_8027937C(void*, int, char*, int, int);
int fn_801BD8DC(void*, char*, char*, int);
int fn_8029AEA0(char*, int, int);
}
extern "C" int SecondaryModelSet__AddModel(L* l, int a, int b) {
    if (l->count >= l->cap) return 0;
    X* x = (X*)fn_8027937C(__builtin_new(0x50), a, l->p0, 0, 0);
    D* d = (D*)__builtin_new(0x40);
    if (!fn_801BD8DC(x, l->arr + l->count * 0xb0, (char*)d, 1)) {
        delete d;
        delete x;
        return 0;
    }
    d->f18 = b;
    fn_8029AEA0(l->arr + l->count * 0xb0, 0, 0);
    l->count++;
    return 1;
}
