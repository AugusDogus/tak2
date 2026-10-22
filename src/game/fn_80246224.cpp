#include "port/types.h"
extern "C" {
extern char lbl_80381240[];
char* fn_8023E4B0(void* o, void* a, void* b);
}
struct V4 { S32 a, b, c, d; };
// Constructor: base init, table pointer, cleared fields and two zero records (+0x1c, +0x54).
extern "C" char* fn_80246224(char* o, char* a, char* b)
{
    fn_8023E4B0(o, a, b);
    int z = 0;
    PORT_F(S32, o, 0x48) = z;
    PORT_F(char*, o, 0x18) = lbl_80381240;
    PORT_F(S32, o, 0x44) = z;
    PORT_F(S32, o, 0x40) = z;
    PORT_F(S32, o, 0x4c) = z;
    PORT_F(S32, o, 0x50) = z;
    PORT_F(S32, o, 0x1c) = z;
    PORT_F(S32, o, 0x20) = z;
    PORT_F(S32, o, 0x24) = z;
    PORT_F(S32, o, 0x28) = z;
    char* q = o + 0x1c;
    char* r = o + 0x54;
    int w = PORT_F(S32, q, 0xc);
    int y = PORT_F(S32, q, 4);
    int x = PORT_F(S32, q, 8);
    PORT_F(S32, o, 0x54) = z;
    PORT_F(S32, r, 0xc) = w;
    PORT_F(S32, r, 4) = y;
    PORT_F(S32, r, 8) = x;
    return o;
}
