// ppcdiff-plain: off the release loop ends when fn_801BBB44 unlinks the head (lbl_803D6224+0x20); the stub does not, so unsteered runs never end
// ppcdiff-run: PPC_POKE=0x803D6238=0x81000000,0x81000000=0x81000100,0x81000004=4,0x81000038=11,0x81000100=0,0x81000104=1,0x803D6244=0x82000000 PPC_AFTER=fn_801BBB44:0x803D6244+0=0
// ppcdiff-run: PPC_POKE=0x803D6238=0,0x803D6244=0x82000000 PPC_AFTER=fn_801BBB44#1:0x803D6244+0=0x82000100;fn_801BBB44#2:0x803D6244+0=0
// ppcdiff-run: PPC_POKE=0x803D6238=0,0x803D6244=0
#include "port/types.h"
#include "game/vtab.h"
struct N { GP(N) next; U32 fl; };
extern "C" {
extern GP(N) lbl_803D6238[];
struct G { char d[0x20]; GP(char) a20; };
extern G lbl_803D6224;
void fn_801BBB44(void* l, void* p);
void fn_801BBC00(void* l, void* p);
void fn_8028B01C(int h);
void fn_802BA81C(void* p);
void fn_8028B2EC(void);
}
extern "C" void fn_8028B1C4(void)
{
    N* n = lbl_803D6238[0];
    while (n) {
        N* c = n;
        n = c->next;
        if (c->fl & 4) fn_8028B01C(PORT_F(S32, c, 0x38));
    }
    G* g = &lbl_803D6224;
    if (g->a20) do {
        char* c = g->a20;
        fn_801BBB44((char*)g + 0x20, c);
        fn_801BBC00((char*)g + 0x14, c);
        fn_802BA81C(c + 4);
    } while (g->a20);
    fn_8028B2EC();
}
