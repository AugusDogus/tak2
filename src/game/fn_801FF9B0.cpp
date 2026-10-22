#include "port/types.h"
extern "C" {
extern char lbl_803C5D3C[];
extern char lbl_8037DDF8[], lbl_8037DDD8[], lbl_8037DEA0[], lbl_8037E070[];
void fn_80201DFC(void* o, void* t);
void fn_80248CD0(void* m);
}
// Constructor: base init, member init, tables and the small list at +0x588 (capacity 0x14, storage at +0x598).
extern "C" char* fn_801FF9B0(char* o)
{
    fn_80201DFC(o, lbl_803C5D3C);
    char* m = o + 0x40c;
    PORT_F(char*, o, 0x190) = lbl_8037DDF8;
    PORT_F(char*, o, 0x1ac) = lbl_8037DDD8;
    PORT_F(char*, o, 0x30) = lbl_8037DEA0;
    fn_80248CD0(m);
    PORT_F(char*, m, 0x34) = lbl_8037E070;
    char* l = o + 0x588;
    PORT_F(S32, l, 8) = 0x14;
    PORT_F(char*, l, 0xc) = o + 0x598;
    PORT_F(S32, l, 4) = 0;
    PORT_F(S32, o, 0x5f4) = 0;
    PORT_F(S32, o, 0x63c) = 0;
    PORT_F(S32, o, 0x640) = 0;
    PORT_F(S32, o, 0x644) = 0;
    PORT_F(S32, o, 0x638) = 0;
    return o;
}
