#include "port/types.h"
#include "game/vtab.h"
extern "C" { extern char lbl_803D5FB8[]; }
struct Ob { char d[0x18]; VS1(a) virtual void Go(int a, int b, char* t, float f); };   // vptr at +0x18 of each 0x1c-byte element, slot 1
// Runs the virtual of every element (0x1c bytes from +0x18) with the arguments and the table.
extern "C" void fn_80279EF0(char* o, int a, int b, float f)
{
    unsigned i = 0;
    if (i < PORT_F(U16, PORT_F(char*, o, 4), 0x32)) {
        int off = 0;
        do {
            char* e = (char*)off;
            e += (int)PORT_F(char*, o, 0x18);
            i++;
            off += 0x1c;
            ((Ob*)e)->Go(a, b, lbl_803D5FB8, f);
        } while (i < PORT_F(U16, PORT_F(char*, o, 4), 0x32));
    }
}
