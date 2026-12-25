#include "port/types.h"
struct N { char pad[4]; GP(N) next; S32 pad2; S32 key; };
extern "C" {
extern GP(N) lbl_803D7084[];
int fn_8028D2FC(int);
void SwooshStreak__FreeEntry(N*);
}
extern "C" void SwooshStreak__FreeLibraryAssets(int filter)
{
    int key = -1;
    if (filter) {
        key = fn_8028D2FC(filter);
        if (key == 0x14) return;
    }
    N* n = lbl_803D7084[0];
    while (n) {
        N* cur = n;
        n = n->next;
        if (!filter || cur->key == key) SwooshStreak__FreeEntry(cur);
    }
}
