#include "port/types.h"
extern "C" { extern F32 lbl_803804C0[]; }
// Enables (sets the low 4 flag bits and the constant) or disables (clears bit 3) the flags of the owner (+0x80).
extern "C" void fn_8023D8C4(char* o, int on)
{
    if (on) {
        char* p = PORT_F(char*, o, 0x80);
        float k = lbl_803804C0[0];
        PORT_F(U16, p, 0x9a) = PORT_F(U16, p, 0x9a) | 0xf;
        PORT_F(F32, PORT_F(char*, o, 0x80), 0xa4) = k;
    } else {
        char* p = PORT_F(char*, o, 0x80);
        PORT_F(U16, p, 0x9a) = PORT_F(U16, p, 0x9a) & 0xfff7;
    }
}
