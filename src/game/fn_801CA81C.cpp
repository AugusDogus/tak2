#include "port/types.h"
extern "C" {
extern S32 kClass_Simple[];   // { value, mask }
void CEventDispatcher_Send(void* set, int mask, int a, int b, void* only);
}
// Dispatch to the listener of target (directly when it carries the marker bits, else through the set's resolver at +0xa0).
extern "C" void CEventDispatcher_SendTo(char* set, int mask, int a, int b, S32* target)
{
    if (!target) {
        CEventDispatcher_Send(set, mask, a, b, 0);
        return;
    }
    S32* g = kClass_Simple;
    if ((target[0] & g[1]) == kClass_Simple[0]) {
        CEventDispatcher_Send(set, mask, a, b, (char*)target + 0x194);
    } else if (PORT_F(void*, set, 0xa0)) {
        void* r = PORT_FNAT(void*, (void*), set, 0xa0)(target);
        if (r) CEventDispatcher_Send(set, mask, a, b, r);
    }
}
