#include "port/types.h"
inline void* operator new(unsigned, void* p) { return p; }
struct Sub { S32 a, b, c, d; Sub() { a = 0; b = 0; c = 1; d = 0; } };
struct O {
    S32 i0; char name[0x3f]; char b43; S32 i44; Sub sub; S32 i58; S32 i5c; S32 i60; GP(char) vt;
};
extern "C" {
extern char lbl_80382618[];
void fn_80191044(void*, const char*, int);
}
extern "C" O* fn_80268D3C(O* o, const char* name, int a, int b, int c)
{
    o->vt = lbl_80382618;
    o->i0 = a;
    o->i44 = c;
    new (&o->sub) Sub;
    fn_80191044(o->name, name, 0x3f);
    o->i58 = b;
    o->i60 = 0;
    o->b43 = 0;
    o->i5c = 0;
    return o;
}
