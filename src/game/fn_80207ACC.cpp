#include "port/types.h"
extern "C" {
extern S32 lbl_80405700;
extern char gEvents[];
void CEventDispatcher_SendTo(void* t, int id, int a, int b, void* o);
}
// Sets the owner id once (+0x36c) and notifies.
extern "C" void fn_80207ACC(char* o, int a)
{
    if (!PORT_F(S32, o, 0x36c)) {
        int g = lbl_80405700;
        PORT_F(S32, o, 0x36c) = a;
        if (g) CEventDispatcher_SendTo(gEvents, g, 0, a, o);
    }
}
