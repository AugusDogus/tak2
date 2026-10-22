#include "port/types.h"
extern "C" {
extern char lbl_8037E1A8[], lbl_8037E188[], lbl_8037E0B8[], lbl_8037E250[];
extern const F32 lbl_8037CB4C[];
extern F32 lbl_8037CB50[];
extern char lbl_803C5D4C[];
void fn_801E2090(void* o, void* t);
void* fn_801BB95C(unsigned n);   // operator new[]
}
// Constructor: base init, tables, a growable 8-entry array at +0x5a4 and the cleared state fields.
extern "C" char* fn_801E4310(char* o)
{
    fn_801E2090(o, lbl_803C5D4C);
    float k1 = lbl_8037CB4C[0];
    PORT_F(S32, o, 0x538) = 0;
    PORT_F(char*, o, 0x190) = lbl_8037E1A8;
    PORT_F(char*, o, 0x4ac) = lbl_8037E0B8;
    PORT_F(F32, o, 0x4ec) = k1;
    PORT_F(char*, o, 0x1ac) = lbl_8037E188;
    PORT_F(char*, o, 0x30) = lbl_8037E250;
    char* a = o + 0x5a4;
    int eight = 8;
    PORT_F(void*, o, 0x5a4) = fn_801BB95C(0x20);
    float k2 = lbl_8037CB50[0];
    PORT_F(S32, a, 0xc) = eight;
    PORT_F(S32, a, 0x14) = 0;
    PORT_F(S32, a, 4) = 0;
    PORT_F(S32, a, 8) = eight;
    PORT_F(S32, a, 0x10) = 0;
    PORT_F(S32, o, 0x574) = 0;
    PORT_F(S32, o, 0x578) = 0;
    char* v = o + 0x5bc;
    PORT_F(F32, o, 0x5bc) = k2;
    PORT_F(F32, v, 8) = k2;
    PORT_F(F32, v, 4) = k2;
    PORT_F(S32, o, 0x520) = 0;
    PORT_F(S32, o, 0x51c) = PORT_F(S32, o, 0x538);
    PORT_F(S32, o, 0x57c) = 0;
    PORT_F(S32, o, 0x588) = 0;
    PORT_F(S32, o, 0x584) = 0;
    PORT_F(S32, o, 0x128) = 0;
    return o;
}
