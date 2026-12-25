#include "port/types.h"
#include "game/vtab.h"
struct En { char d[8]; virtual void Free(int flags); };   // vptr at +8, slot 0
// Unlinks the entry from the list at +0x3c (head/tail/count at +0x3c/+0x40/+0x48), releases it and pushes it on the free list (+0x4c).
extern "C" void ProtagonistGroup__RemoveSubgroup(char* o, char* e)
{
    if (e) {
        char* l = o + 0x3c;
        if (PORT_F(char*, o, 0x3c) == e) PORT_F(S32, o, 0x3c) = PORT_F(S32, e, 0x10);
        else PORT_F(S32, PORT_F(char*, e, 0xc), 0x10) = PORT_F(S32, e, 0x10);
        if (PORT_F(char*, l, 4) == e) PORT_F(S32, l, 4) = PORT_F(S32, e, 0xc);
        else PORT_F(S32, PORT_F(char*, e, 0x10), 0xc) = PORT_F(S32, e, 0xc);
        int z = 0;
        PORT_F(S32, e, 0xc) = z;
        PORT_F(S32, e, 0x10) = z;
        PORT_F(S32, l, 0xc) = PORT_F(S32, l, 0xc) - 1;
        if (e) {
            ((En*)e)->Free(2);
            PORT_F(S32, e, 0) = PORT_F(S32, o, 0x4c);
            PORT_F(char*, o, 0x4c) = e;
        }
    }
}
