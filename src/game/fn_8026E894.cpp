#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_80382E80[];
void Heap_DeleteArray(void* p);   // operator delete[]
void SplinePath__Destroy(void* o, int flags);
}
// Destructor: restores the table, frees the owned buffers and runs the base destructor.
extern "C" void BezierPath__Destroy(char* o, int flags)
{
    PORT_F(char*, o, 0x14) = lbl_80382E80;
    if (PORT_F(S32, o, 0xc) & 0x10) {
        char* a = PORT_F(char*, o, 0x58);
        if (a) delete[] a;
    }
    SplinePath__Destroy(o, flags);
}
