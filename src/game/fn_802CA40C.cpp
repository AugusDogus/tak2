#include "port/types.h"
struct W { char pad[0x198]; virtual ~W(); };
struct Y { char pad[0x2c]; virtual ~Y(); };
extern "C" {
extern char GameMenu__vtable[];
extern S32 lbl_8040592C;
int fn_802CA5FC(void*);
void fn_802C68FC(void*, int);
void CMenuItem_dtor(void*, int);
void BaseMenu__Destroy(void*, int);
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
extern "C" void GameMenu__dtor(O* o, int flags)
{
    o->vt = GameMenu__vtable;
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
    CMenuItem_dtor(o->label, 2);
    BaseMenu__Destroy(o, flags);
}
