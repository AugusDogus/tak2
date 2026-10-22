#include "port/types.h"
extern "C" {
extern char lbl_8037E558[], lbl_8037E538[], lbl_8037E468[], lbl_8037E600[];
extern S32 lbl_80407070;
extern char lbl_803C5D2C[];
void fn_80201DFC(void* p, void* t);
void fn_801FCE74(void* p);
}
// Constructor: base init with the table, member init, then the sub-object tables and zeroed fields.
extern "C" char* fn_801E200C(char* o)
{
    fn_80201DFC(o, lbl_803C5D2C);
    fn_801FCE74(o + 0x40c);
    int g = lbl_80407070;
    PORT_F(char*, o, 0x190) = lbl_8037E558;
    PORT_F(char*, o, 0x1ac) = lbl_8037E538;
    PORT_F(char*, o, 0x4ac) = lbl_8037E468;
    PORT_F(char*, o, 0x30) = lbl_8037E600;
    PORT_F(S32, o, 0x128) = g;
    PORT_F(S32, o, 0x4b4) = 0;
    PORT_F(S32, o, 0x4d8) = 0;
    return o;
}
