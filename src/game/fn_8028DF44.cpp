#include "port/types.h"
#include "game/vtab.h"
struct S { char a[0x440]; GP(char) head; char b[0xec]; S32 flag; };
extern "C" {
extern S lbl_803D62B4;
void fn_80293840(void* n);
}
extern "C" void fn_8028DF44(void)
{
    S* s = &lbl_803D62B4;
    char* n = s->head;
    if (n) do {
        char* c = n;
        int f = s->flag;
        n = PORT_F(char*, c, 0xb4);
        if (!f || (PORT_F(U32, c, 4) & 0x20000)) {
            if (PORT_F(U32, c, 4) & 0x40) fn_80293840(c);
        }
    } while (n);
}
