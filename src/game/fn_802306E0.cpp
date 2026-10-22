#include "port/types.h"
extern "C" void fn_80230E14(void* p);
// Constructor: stores the owner and builds the slot table from the 32 sizes (one slot per non-zero size).
extern "C" char* fn_802306E0(char* o, int a, S32* sizes, int base)
{
    PORT_F(S32, o, 0) = a;
    PORT_F(S32, o, 0x104) = 0;
    for (int i = 0; i < 32; i++) {
        if (sizes[i + 1]) {
            PORT_F(S32, o + 8, PORT_F(S32, o, 0x104) * 8) = base;
            PORT_F(S32, o + 4, PORT_F(S32, o, 0x104) * 8) = 1 << i;
            fn_80230E14((void*)PORT_F(S32, o + 8, PORT_F(S32, o, 0x104) * 8));
            PORT_F(S32, o, 0x104) = PORT_F(S32, o, 0x104) + 1;
            base += sizes[i + 1];
        }
    }
    return o;
}
