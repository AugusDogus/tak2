#include "port/types.h"
struct N { GP(N) next; U32 fl; };
struct List { GP(N) head; GP(N) tail; S32 count; };
struct G { char a[0x14]; List used; List done; };
extern "C" {
extern G lbl_803D6224;
void HwLight__RemoveFromActive(void* p);
void SList__Remove(void* l, void* p);
void SList__PushFront(void* l, void* p);
void SceneLights__RebuildCache(void);
void SceneLights__RefreshProjectedFlag(void);
}
extern "C" void fn_8028B144(void)
{
    N* n = lbl_803D6224.used.head;
    while (n) {
        N* c = n;
        n = n->next;
        if (c->fl & 4) {
            HwLight__RemoveFromActive((char*)c + 4);
            SList__Remove(&lbl_803D6224.used, c);
            SList__PushFront(&lbl_803D6224.done, c);
        }
    }
    SceneLights__RebuildCache();
    SceneLights__RefreshProjectedFlag();
}
