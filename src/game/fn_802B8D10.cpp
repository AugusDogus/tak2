#include "port/types.h"
#include "game/vtab.h"
struct N { GP(N) next; char a[0xa]; U16 he; };
extern "C" { extern GP(N) lbl_803DAF40[]; }
extern "C" void TextureAnim__SetAllEnabled(int on)
{
    N* n = lbl_803DAF40[0];
    if (!n) return;
    do {
        if (on) n->he = n->he | 2;
        else n->he = n->he & ~2;
        n = n->next;
    } while (n);
}
