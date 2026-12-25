#include "port/types.h"
struct N { GP(N) next; };
extern "C" {
extern GP(N) lbl_803DAF40[];
extern char lbl_803DAE68[];
void fn_802B807C(N*);
void fn_802B88F4(void);
void fn_802C04FC(void*);
void TextureMgr__ReleaseScreenTextures(void);
void fn_802BEDAC(int);
}
extern "C" void TextureMgr__UnloadAll(int a)
{
    N* p = lbl_803DAF40[0];
    while (p) {
        N* cur = p;
        p = p->next;
        fn_802B807C(cur);
    }
    fn_802B88F4();
    fn_802C04FC(lbl_803DAE68);
    TextureMgr__ReleaseScreenTextures();
    fn_802BEDAC(a);
}
