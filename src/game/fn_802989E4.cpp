#include "port/types.h"
#include "game/vtab.h"
struct N { GP(N) next; };
struct S { char a[0x10]; GP(N) head; char b[0x10]; S32 on; };
extern "C" {
extern S lbl_803D6F58;
void fn_80270A7C(void* a, void* b);
void fn_80298A60(void* n, void* o);
}
extern "C" void ReflectionMgr__RenderAll(char* o)
{
    S* s = &lbl_803D6F58;
    if (s->on && s->head) {
        fn_80270A7C(o + 0x98, o + 0x284);
        N* n = s->head;
        if (n) do {
            fn_80298A60(n, o);
            n = n->next;
        } while (n);
    }
}
