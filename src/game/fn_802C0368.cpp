#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern S16 lbl_804060BC;
int fn_802BFB58(int);
int fn_802BFBEC(int v);
void fn_802BA0AC(int a, int b, int c, int d);
}
extern "C" void fn_802C0368(int v)
{
    lbl_804060BC = v;
    int a = fn_802BFB58(v);
    int b = fn_802BFBEC(v);
    fn_802BA0AC(0, 0, a, b);
}
