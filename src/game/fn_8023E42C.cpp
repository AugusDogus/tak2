#include "port/types.h"
#include "game/vtab.h"
struct Sb { VS1(a) virtual void Detach(int e); };   // slot 1
// Detaches entries from the head (+0x84) one by one.
extern "C" void fn_8023E42C(char* o)
{
    while (PORT_F(S32, o, 0x84)) {
        int e = PORT_F(S32, o, 0x84);
        ((Sb*)PORT_F(char*, PORT_F(char*, e, 0xc), 4))->Detach(e);
    }
}
