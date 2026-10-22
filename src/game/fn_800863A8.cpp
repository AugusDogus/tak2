#include "port/types.h"
struct Inv { GP(char) owner; GP(char) items[0x6a]; S32 cur; };
extern "C" void fn_80086448(Inv*);
// The selected item (re-selecting when its slot emptied).
extern "C" char* fn_800863A8(Inv* v)
{
    if (v->cur == 0x6a) return 0;
    if (!v->items[v->cur]) fn_80086448(v);
    return v->items[v->cur];
}
