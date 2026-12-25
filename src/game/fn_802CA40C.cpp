#include "port/types.h"
struct W { char pad[0x198]; virtual ~W(); };
struct Y { char pad[0x2c]; virtual ~Y(); };
extern "C" {
extern char lbl_803876C0[];
extern S32 lbl_8040592C;
void fn_802CA5FC(void*);
void fn_802C68FC(void*, int);
void fn_802D2124(void*, int);
void fn_802C9548(void*, int);
}
struct O {
    char p0[0x10];
    GP(char) vt;
    char p14[0xc4 - 0x14];
    char label[0x19c];
    GP(W) a[18];
    GP(W) b[18];
    GP(W) c[18];
    GP(W) d[18];
    char anim[0x30];
    GP(Y) e[18];
    GP(Y) f[18];
};
extern "C" void fn_802CA40C(O* o, int flags)
{
    o->vt = lbl_803876C0;
    fn_802CA5FC(o);
    for (int i = 0; i < 18; i++) {
        delete o->d[i];
        delete o->a[i];
        delete o->b[i];
        delete o->c[i];
        delete o->e[i];
        delete o->f[i];
    }
    lbl_8040592C -= 0x458;
    fn_802C68FC(o->anim, 2);
    fn_802D2124(o->label, 2);
    fn_802C9548(o, flags);
}
