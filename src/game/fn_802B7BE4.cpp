#include "port/types.h"
struct S { char pad[6]; U16 h6; U16 h8; U16 pad2; S32 c; char pad3[4]; U16 h14; };
extern "C" {
extern S lbl_803DAE68;
void fn_802BF038(int, int);
}
extern "C" void TextureMgr__ReleaseScreenTextures(void)
{
    S* s = &lbl_803DAE68;
    if (s->h14) {
        fn_802BF038(s->h14, 0);
        s->h14 = 0;
    }
    if (s->h6) {
        fn_802BF038(s->h6, 0);
        s->h6 = 0;
    }
    if (s->h8) {
        fn_802BF038(s->h8, 0);
        s->h8 = 0;
        s->c = 0;
    }
}
