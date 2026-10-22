#include "port/types.h"
extern "C" {
int fn_802AB650(void* o, int ch);
char* fn_802AB73C(void* o, int ch, S32* own);
void fn_802A5348(void* o, int which, char* name, int kind, int z);
void fn_802A590C(void* o, int which, int v, int z);
void fn_802A5A0C(void* o, int which, int z);
void fn_8030C5F4(void* p);   // free
}
// Starts the entry named by the channel's name argument on slot a; sets its value b when b is not 0xffff.
extern "C" void fn_801D63AC(char* o, int ch)
{
    int own;
    int a = fn_802AB650(o, ch);
    int b = fn_802AB650(o, ch);
    char* name = fn_802AB73C(o, ch, &own);
    fn_802A5348(o, a, name, 0x26, 1);
    if (b != 0xffff) {
        fn_802A590C(o, a, b & 0xffff, 1);
        fn_802A5A0C(o, a, 1);
    }
    if (own) fn_8030C5F4(name);
}
