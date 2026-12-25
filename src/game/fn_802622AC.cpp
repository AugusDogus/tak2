#include "port/types.h"
#include "game/vtab.h"
// Appends the node to the list at +0x4dc of the object (head/tail/count at +0x4dc/+0x4e0/+0x4e8; nodes linked by +0x28 prev, +0x2c next).
extern "C" void SoundDriver__LinkActiveChannel(GP(char)* pp, char* n)
{
    char* o = *pp;
    char* l = o + 0x4dc;
    int h = PORT_F(S32, o, 0x4dc);
    if (!h) {
        PORT_F(char*, l, 4) = n;
        PORT_F(char*, o, 0x4dc) = n;
        PORT_F(S32, n, 0x2c) = h;
        PORT_F(S32, n, 0x28) = h;
    } else {
        PORT_F(S32, n, 0x2c) = 0;
        PORT_F(S32, n, 0x28) = PORT_F(S32, l, 4);
        PORT_F(char*, PORT_F(char*, l, 4), 0x2c) = n;
        PORT_F(char*, l, 4) = n;
    }
    PORT_F(S32, l, 0xc) = PORT_F(S32, l, 0xc) + 1;
}
