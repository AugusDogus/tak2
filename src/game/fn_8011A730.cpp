#include "port/types.h"
extern "C" int fn_80119C88(char*);
extern "C" int fn_80119BE8(char*, int);
struct Player { char pad[0x330]; GP(char) m330; char pad334[0x6524 - 0x334]; S32 m6524; };
struct P { char pad[0x174]; F32 m174; char pad178[0xa0]; S32 m218; GP(Player) o; };
extern "C" int fn_8011A730(P* p)
{
    if (p->o->m6524 > 0) {
        if (!p->m218) return 0;
        if (fn_80119C88(p->o->m330) || fn_80119BE8(p->o->m330, 10) || !(__builtin_fabsf(p->m174) < 1e-7f)) return 1;
    }
    return 0;
}
