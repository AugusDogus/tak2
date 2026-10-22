#include "port/types.h"
#include "game/vtab.h"
extern "C" void fn_8026BB30(void* item, int a);
// Applies fn_8026BB30 to every item of the lists of the slots selected by the mask.
extern "C" void fn_8026C61C(char* o, int a, int mask)
{
    char* base = o + 8;
    int i = 0;
    do {
        int next = i + 1;
        char* s = PORT_F(char*, base, i * 4);
        if (s && (mask & PORT_F(S32, s, 4))) {
            char* n = PORT_F(char*, s, 0xc);
            if (n) do {
                fn_8026BB30(PORT_F(char*, n, 0), a);
                n = PORT_F(char*, n, 4);
            } while (n);
        }
        i = next;
    } while (i <= 31);
}
