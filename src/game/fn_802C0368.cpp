#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern S16 lbl_804060BC;
int TexBind__GetWidth(int);
int TexBind__GetHeight(int v);
void fn_802BA0AC(int a, int b, int c, int d);
}
extern "C" void fn_802C0368(int v)
{
    lbl_804060BC = v;
    int a = TexBind__GetWidth(v);
    int b = TexBind__GetHeight(v);
    fn_802BA0AC(0, 0, a, b);
}
