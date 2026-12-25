#include "port/types.h"
#include "game/vtab.h"
struct N { GP(N) next; char a[0x14]; S32 cnt; };
extern "C" {
extern GP(N) lbl_803D6D2C[];
extern char lbl_803D6D1C[];
void ShadowMgr__ReleaseLightSlot(void* n, int i);
int MemFree(void* p);
void* memset(void* p, int c, unsigned n);
}
extern "C" void ShadowMgr__Shutdown(void)
{
    N* n = lbl_803D6D2C[0];
    if (n) do {
        int i = 0;
        if (i < n->cnt) {
            do {
                ShadowMgr__ReleaseLightSlot(n, i);
                i++;
            } while (i < n->cnt);
        }
        n = n->next;
    } while (n);
    char* g = lbl_803D6D1C;
    if (PORT_F(S32, g, 0)) MemFree(PORT_F(char*, g, 0));
    memset(g, 0, 0x3c);
}
