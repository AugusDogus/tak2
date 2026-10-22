#include "port/types.h"
extern "C" {
void fn_80228C34(void* p);
void fn_80230478(void* p);
void fn_8021B6E4(void* p);
}
// Runs the per-kind update (kinds 0, 2, 5) on every node of the list at +0x1c of the second object.
extern "C" void fn_8023803C(char* a, char* b)
{
    char* n = PORT_F(char*, b, 0x1c);
    if (n) do {
        char* x = PORT_F(char*, n, 0x1c);
        switch (PORT_F(S32, x, 0x14)) {
        case 0: fn_80228C34(x); break;
        case 2: fn_80230478(x); break;
        case 5: fn_8021B6E4(x); break;
        }
        n = PORT_F(char*, n, 0x28);
    } while (n);
}
