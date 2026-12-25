#include "port/types.h"
#include "game/vtab.h"
extern "C" void Heap_Delete(void* p);   // operator delete
// Removes the node holding the id from the list (+8, doubly linked by +4 / +8) and counts it down (+0x18).
extern "C" void fn_802814FC(char* o, int id)
{
    char* p = PORT_F(char*, o, 8);
    if (p) do {
        if (PORT_F(S32, p, 0) == id) {
            if (p == PORT_F(char*, o, 8)) PORT_F(S32, o, 8) = PORT_F(S32, p, 8);
            char* a = PORT_F(char*, p, 4);
            if (a) PORT_F(S32, a, 8) = PORT_F(S32, p, 8);
            char* b = PORT_F(char*, p, 8);
            if (b) PORT_F(S32, b, 4) = PORT_F(S32, p, 4);
            delete p;
            PORT_F(S32, o, 0x18) = PORT_F(S32, o, 0x18) - 1;
            break;
        }
        p = PORT_F(char*, p, 8);
    } while (p);
}
