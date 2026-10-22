#include "port/types.h"
extern "C" {
char* fn_802355B8(void* p);
void fn_80235618(void* p, int mask, int base);
}
// Constructor: clears the 32 entries and adds one per non-zero size (mask bit i).
extern "C" char* fn_80235EC4(char* o, int a, S32* sizes, int base)
{
    PORT_F(S32, o, 0) = a;
    char* e = o + 4;
    int k = 0x1f;
    do {
        fn_802355B8(e);
        e += 0x30;
    } while (k--);
    PORT_F(S32, o, 0x604) = 0;
    for (int i = 0; i < 32; i++) {
        if (sizes[i]) {
            fn_80235618(o + PORT_F(S32, o, 0x604) * 0x30 + 4, 1 << i, base);
            PORT_F(S32, o, 0x604) = PORT_F(S32, o, 0x604) + 1;
            base += sizes[i];
        }
    }
    return o;
}
