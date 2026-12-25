#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_80382EE0[];
void Heap_DeleteArray(void* p);   // operator delete[]
void Path__Destroy(void* o, int flags);
}
// Destructor: restores the table, frees the owned buffers and runs the base destructor.
extern "C" void SplinePath__Destroy(char* o, int flags)
{
    PORT_F(char*, o, 0x14) = lbl_80382EE0;
    if (PORT_F(S32, o, 0xc) & 4) {
        char* a = PORT_F(char*, o, 0x1c);
        if (a) delete[] a;
    }
    if (PORT_F(S32, o, 0xc) & 8) {
        char* b = PORT_F(char*, o, 0x24);
        if (b) delete[] b;
    }
    Path__Destroy(o, flags);
}
