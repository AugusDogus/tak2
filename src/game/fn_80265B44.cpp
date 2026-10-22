#include "port/types.h"
#include "game/vtab.h"
extern "C" {
char* fn_8026A61C(void* p);
int fn_80268480(void* p);
void fn_80264AB4(int a, void* p);
void fn_8026A5CC(void* p, int v);
}
// Releases the entry (+0x20): through the owner when it resolves, else directly.
extern "C" void fn_80265B44(char* o)
{
    if (PORT_F(S32, o, 0x20)) {
        char* h = fn_8026A61C(PORT_F(char*, o, 0x20));
        if (h) {
            fn_80264AB4(fn_80268480(h), o + 0x20);
        } else {
            if (PORT_F(S32, o, 0x20)) fn_8026A5CC(PORT_F(char*, o, 0x20), 3);
            PORT_F(char*, o, 0x20) = h;
        }
    }
}
