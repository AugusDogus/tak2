#include "port/types.h"
struct Inv { GP(char) owner; GP(char) items[0x6a]; S32 cur; };
extern "C" int fn_80086538(Inv*, int);
// Select the item of this type; returns it (0 when absent).
extern "C" char* fn_80086358(Inv* v, int type)
{
    int k = fn_80086538(v, type);
    char* r;
    if (k != 0x6a) {
        v->cur = k;
        r = v->items[k];
    } else {
        v->cur = k;
        r = 0;
    }
    return r;
}
