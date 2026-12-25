#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_80381CD0[];
void AISetStreamVolLeft(int v);
void AISetStreamVolRight(int v);
}
// Sets the stream volume (0..255) from the float; stores it at +0x54; returns 1.
extern "C" int DvdStream__SetVolume(char* o, float f)
{
    int v = (int)(f * lbl_80381CD0[0]);
    PORT_F(unsigned char, o, 0x54) = v;
    AISetStreamVolLeft(v & 0xff);
    AISetStreamVolRight(PORT_F(unsigned char, o, 0x54));
    return 1;
}
