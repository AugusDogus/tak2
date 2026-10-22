#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_8025F918(void* o);
void fn_80262620(void* n);
}
// Runs the base step and then the per-node step on every node of the list at +0x4dc (linked by +0x2c).
extern "C" void fn_80261D20(char* o)
{
    fn_8025F918(o);
    char* n = PORT_F(char*, o, 0x4dc);
    if (n) do {
        fn_80262620(n);
        n = PORT_F(char*, n, 0x2c);
    } while (n);
}
