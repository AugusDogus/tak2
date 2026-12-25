#include "port/types.h"
extern "C" {
extern char gEvents[];
void CEventDispatcher_Send(void* t, int id, int a, void* o, void* p);
}
// Dispatches the entry events (bit 0 set): bit 3 sends the three notifications, bit 2 goes to state 3, bit 1 to state 4 with the timer.
extern "C" void fn_8020069C(char* o)
{
    int f = PORT_F(S32, o, 0x5e8);
    if (f & 1) {
        if (f & 8) {
            if (PORT_F(S32, PORT_F(char*, o, 0x80), 0xfc)) CEventDispatcher_Send(gEvents, PORT_F(S32, o, 0x5fc), 0, o, o + 0x194);
            CEventDispatcher_Send(gEvents, PORT_F(S32, o, 0x5fc), (int)o, o, 0);
            if (PORT_F(S32, PORT_F(char*, o, 0x80), 0xfc)) CEventDispatcher_Send(gEvents, PORT_F(S32, o, 0x5fc), 1, o, o + 0x194);
        }
        f = PORT_F(S32, o, 0x5e8);
        if (f & 4) {
            PORT_F(S32, o, 0x5ec) = 3;
        } else if (f & 2) {
            float t = PORT_F(F32, o, 0x600);
            PORT_F(S32, o, 0x5ec) = 4;
            PORT_F(F32, o, 0x604) = t;
        }
    }
}
