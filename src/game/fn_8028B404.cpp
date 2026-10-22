#include "port/types.h"
#include "game/vtab.h"
struct V { F32 x, y, z; };
struct W { S32 x, y, z; };
struct G { char a[0x54]; GP(char) cur; S32 st; W pos; char b[0x8]; V tgt; char c[0x10]; S32 flag; };
extern "C" {
extern G lbl_803D6224;
void fn_8029DBD0(void* p);
void fn_8029DC20(void* p);
}
// Sets the target pose (position a, direction b) and switches the current pointer to the pose block.
extern "C" void fn_8028B404(W* a, V* b)
{
    G* g = &lbl_803D6224;
    g->pos = *a;
    char* old = g->cur;
    char* nw = (char*)&g->pos - 4;
    g->tgt.x = b->x;
    g->tgt.y = b->y;
    g->st = 5;
    g->tgt.z = b->z;
    g->flag = 1;
    g->cur = nw;
    if (old != nw) {
        if (old) fn_8029DBD0(old);
        if (g->cur) fn_8029DC20(g->cur);
    }
}
