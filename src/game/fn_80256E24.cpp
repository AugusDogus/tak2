#include "port/types.h"
#include "game/vtab.h"
extern "C" void Heap_DeleteArray(void* p);   // operator delete[]
// Frees the records of the table (+0xc, 16 bytes each) and the table, resetting the fields.
extern "C" void SurfaceType__Clear(char* o)
{
    if (PORT_F(S32, o, 0xc)) {
        for (int i = 0; i < PORT_F(S32, o, 0); i++) {
            char* p = PORT_F(char*, PORT_F(char*, o, 0xc), i * 16);
            if (p) delete[] p;
        }
        char* t = PORT_F(char*, o, 0xc);
        if (t) delete[] t;
        int z = 0;
        PORT_F(S32, o, 0xc) = z;
        PORT_F(S32, o, 0) = z;
        PORT_F(S32, o, 8) = z;
        PORT_F(S32, o, 0x10) = 7;
    }
}
