#include "port/types.h"
extern "C" {
extern char lbl_8037F450[];
extern F32 lbl_8037F218[], lbl_8037F21C[], lbl_8037F220[], lbl_8037F224[], lbl_8037F228[], lbl_8037F22C[];
extern F32 lbl_80406F88;
}
// Constructor: table pointer, zeroed header, vector defaults and the four scaled angles.
extern "C" char* fn_802175A0(char* o)
{
    int z = 0;
    PORT_F(char*, o, 0xc) = lbl_8037F450;
    PORT_F(S32, o, 0x14) = z;
    PORT_F(S32, o, 0) = z;
    PORT_F(S32, o, 4) = z;
    PORT_F(S32, o, 8) = z;
    PORT_F(S32, o, 0x10) = z;
    char* v = o + 0x18;
    float k = lbl_8037F218[0];
    float a = lbl_80406F88 * lbl_8037F21C[0];
    float b = lbl_80406F88 * lbl_8037F220[0];
    float c = lbl_80406F88 * lbl_8037F228[0];
    float d = lbl_80406F88 * lbl_8037F224[0];
    PORT_F(F32, o, 0x18) = k;
    PORT_F(F32, v, 8) = k;
    PORT_F(F32, v, 4) = k;
    PORT_F(F32, o, 0x24) = a;
    PORT_F(F32, o, 0x28) = b;
    PORT_F(F32, o, 0x2c) = d;
    PORT_F(F32, o, 0x30) = c;
    PORT_F(S32, o, 0x38) = -1;
    PORT_F(F32, o, 0x34) = k;
    char* w = o + 0x3c;
    PORT_F(F32, o, 0x3c) = k;
    PORT_F(F32, w, 8) = lbl_8037F22C[0];
    PORT_F(F32, w, 4) = k;
    return o;
}
