#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_803105F4(void* h, int v);
void fn_80312B9C(void* h, int v);
}
// Updates the handle (+8 of the record at +0x1c): optionally sets 0x1f, then enables it; returns 1.
extern "C" int fn_802624F8(char* o, int on)
{
    char* h = PORT_F(char*, PORT_F(char*, o, 0x1c), 8);
    if (h) {
        if (on) fn_803105F4(h, 0x1f);
        fn_80312B9C(PORT_F(char*, PORT_F(char*, o, 0x1c), 8), 1);
    }
    return 1;
}
