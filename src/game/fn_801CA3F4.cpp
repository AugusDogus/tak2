#include "port/types.h"
extern "C" {
extern char lbl_8037B9D8[];
extern char gEvents[];
void EventDispatcher__LinkListener(void* registry, void* node);
}
// Constructor of a registered node: vptr at +0x18, links cleared (store order found by permutation search), appended to the global registry.
extern "C" void* EventListener__Construct(char* o)
{
    PORT_F(void*, o, 0x18) = lbl_8037B9D8;
    PORT_F(S32, o, 0) = 0;
    PORT_F(S32, o, 4) = 0;
    PORT_F(S32, o, 0x10) = 0;
    PORT_F(S32, o, 0x14) = 0;
    PORT_F(S32, o, 8) = 0;
    PORT_F(S32, o, 0xc) = 0;
    EventDispatcher__LinkListener(gEvents, o);
    return o;
}
