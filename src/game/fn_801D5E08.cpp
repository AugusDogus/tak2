#include "port/types.h"
extern "C" {
void fn_802AB564(void* o, int ch, int v);
void fn_802A5998(void* o, int ch, int v);
void fn_802A5A0C(void* o, int ch, int v);
int fn_802AB650(void* o, int ch);
}
// Runs the three-value script command on channel 3 (values b, c, d), restarts the channel with a and records the outcome in the state record at +0xfc.
extern "C" void fn_801D5E08(char* o, int a, int b, int c, int d)
{
    char* s = PORT_F(char*, o, 0xfc);
    int busy = PORT_F(U8, s, 4) & 8;
    if (!busy) {
        int f0c = PORT_F(S32, s, 0xc);
        int f10 = PORT_F(S32, s, 0x10);
        int f14 = PORT_F(S32, s, 0x14);
        fn_802AB564(o, 3, b);
        fn_802AB564(o, 3, c);
        fn_802AB564(o, 3, d);
        fn_802A5998(o, 3, a);
        fn_802A5A0C(o, 3, 1);
        PORT_F(S32, PORT_F(char*, o, 0xfc), 0xc) = f0c;
        PORT_F(S32, PORT_F(char*, o, 0xfc), 0x10) = f10;
        PORT_F(S32, PORT_F(char*, o, 0xfc), 0x14) = f14;
        int r = fn_802AB650(o, 3);
        if (r == -2) {
            PORT_F(S32, PORT_F(char*, o, 0xfc), 0x10) = busy;
        } else if (r != -1) {
            PORT_F(S8, PORT_F(char*, o, 0xfc), 8) = -1;
            PORT_F(S8, PORT_F(char*, o, 0xfc), 9) = -1;
            fn_802A5998(o, 3, r);
        }
    }
}
