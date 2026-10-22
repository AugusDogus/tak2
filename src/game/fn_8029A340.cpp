#include "port/types.h"
#include "game/vtab.h"
struct Aux { GP(char) p; };
struct O { S32 a0; S32 a4; char b[0x14]; S32 a1c; char c[8]; S32 a28; char d[0x0c]; GP(char) a38; S32 a3c; S32 a40; S32 a44; S32 a48; S32 a4c; char e[4]; S32 a54; char f[0x4]; S32 arr[5]; char g[0x4c]; S32 abc; GP(Aux) ac0; };
extern "C" void fn_8029A340(O* o, int flag)
{
    if (o->a38) delete[] o->a38;
    Aux* p = o->ac0;
    if (p) {
        if (p->p) delete p->p;
        delete p;
    }
    int z = 0;
    o->a38 = 0;
    o->ac0 = 0;
    o->a3c = z;
    o->a44 = z;
    o->a40 = z;
    o->a4c = z;
    o->a48 = z;
    o->a0 = z;
    o->a4 = z;
    o->a1c = z;
    o->a28 = z;
    o->a54 = z;
    o->abc = z;
    for (int i = 4; i >= 0; i--) o->arr[i] = 0;
    if (flag & 1) delete o;
}
