#include "port/types.h"
#include "game/vtab.h"
struct S { char a[0x480]; S32 tbl[20]; };
extern "C" { extern S gParticleSystem; }
extern "C" int fn_8028D2FC(int v)
{
    int i = 0;
    if (v != gParticleSystem.tbl[i]) {
        do {
            i++;
            if (i > 0x13) break;
        } while (v != gParticleSystem.tbl[i]);
    }
    return i;
}
