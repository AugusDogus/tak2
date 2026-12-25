#include "port/types.h"
extern "C" { extern char lbl_803A8A04[]; }
// Loads the five-float record selected by +0x37c into +0x4c8 and clears the byte at +0x4c4.
extern "C" void SoundDriver__LoadReverbPreset(char* o)
{
    int i = PORT_F(S32, o, 0x37c);
    PORT_F(char, o, 0x4c4) = 0;
    int off = i * 0x14;
    char* b = lbl_803A8A04;
    char* b1 = b + 4;
    char* b2 = b + 8;
    char* b3 = b + 0xc;
    char* b4 = b + 0x10;
    PORT_F(F32, o, 0x4c8) = *(F32*)(b + off);
    PORT_F(F32, o, 0x4cc) = *(F32*)(b1 + off);
    PORT_F(F32, o, 0x4d0) = *(F32*)(b2 + off);
    PORT_F(F32, o, 0x4d4) = *(F32*)(b3 + off);
    PORT_F(F32, o, 0x4d8) = *(F32*)(b4 + off);
}
