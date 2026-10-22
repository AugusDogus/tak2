#include "port/types.h"
struct Cur { S32 pad0; S32 view; };
extern "C" Cur* lbl_803D6A44[];
extern "C" void fn_8006CB7C(void*, int);
struct Game { char pad[0x3d0]; S32 views[2]; S32 count; };
// Select the light set of the current view, if it is one of ours.
extern "C" int fn_8006CAFC(Game* g)
{
    int v = lbl_803D6A44[0]->view;
    int n = g->count;
    int i = 0;
    while (i < n && g->views[i] != v) i++;
    if (i == g->count) return 1;
    fn_8006CB7C(g, i);
    return 1;
}
