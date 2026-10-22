#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
void fn_800939A8(char*, int);            // load an animation set
void** fn_800939CC(char*, int);          // select an animation set
}
#define USE(n) fn_800939A8(s, n); fn_800939CC(s, n)
// Picks the animation set of the creature (s) for its current stance (+0x824) and the matching blend preset
// (+0x77c, default 0xc).
extern "C" void fn_800B5C74(char* s)
{
    F(S32, s, 0x77c) = 0xc;
    switch (F(S32, s, 0x824)) {
    case 1:
        F(S32, s, 0x77c) = 0xc;
        USE(0x1c);
        break;
    case 8:
        F(S32, s, 0x77c) = 0x11;
        USE(0x4a);
        break;
    case 10:
        fn_800939A8(s, 0x4c);
        USE(0x19);
        break;
    case 4:
        F(S32, s, 0x77c) = 0;
        USE(0x19);
        break;
    case 9:
        fn_800939A8(s, 0x4b);
        USE(0x19);
        break;
    case 0:
    case 3:
    case 5:
    case 6:
        USE(0x19);
        break;
    case 11:
        F(S32, s, 0x77c) = 0x17;
        if (F(S32, s, 0x870) != 0) {
            USE(0x1e);
        } else {
            USE(0x1d);
        }
        break;
    case 2:
        USE(0x1a);
        break;
    case 7:
        F(S32, s, 0x77c) = 0x11;
        USE(0x1b);
        break;
    default:
        USE(0x19);
        break;
    }
}
