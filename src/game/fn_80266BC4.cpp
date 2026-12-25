#include "port/types.h"
#include "game/vtab.h"
extern "C" void Heap_DeleteArray(void* p);   // operator delete[]
// Grows the integer buffer (+0xb8, capacity +0xbc) to n entries.
extern "C" void SfxEnvPlayer__ReserveTriggerQuery(char* o, int n)
{
    if (n > PORT_F(S32, o, 0xbc)) {
        char* b = PORT_F(char*, o, 0xb8);
        if (b) delete[] b;
        S32* p = new int[n];
        PORT_F(S32, o, 0xbc) = n;
        PORT_F(S32*, o, 0xb8) = p;
        if (!p) PORT_F(S32, o, 0xbc) = (int)p;
    }
}
