#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int fn_802AD408(void* p);
void fn_8023ED30(void* o);
void fn_8023F760(void* o);
}
// When the member's handle (+0xc / +0x34) is live, runs the two update steps.
extern "C" void fn_8023ECE4(char* o)
{
    if (fn_802AD408(PORT_F(char*, PORT_F(char*, o, 0xc), 0x34))) {
        fn_8023ED30(o);
        fn_8023F760(o);
    }
}
