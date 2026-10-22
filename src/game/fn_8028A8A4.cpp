#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_803D6EB8[], lbl_803D6EAC[];
void fn_8028BA24(void* p);
void fn_801BBB44(void* l, void* p);
void fn_801BBC00(void* l, void* p);
}
extern "C" void fn_8028A8A4(char* p)
{
    if (PORT_F(U8, p, 1) == 8) {
        if (PORT_F(S32, p, 0x54)) { fn_8028BA24(PORT_F(char*, p, 0x54)); PORT_F(S32, p, 0x54) = 0; }
        if (PORT_F(S32, p, 0x58)) { fn_8028BA24(PORT_F(char*, p, 0x58)); PORT_F(S32, p, 0x58) = 0; }
    }
    int z = 0;
    PORT_F(S32, p, 4) = z;
    PORT_F(U16, p, 2) = z;
    fn_801BBB44(lbl_803D6EB8, p);
    fn_801BBC00(lbl_803D6EAC, p);
}
