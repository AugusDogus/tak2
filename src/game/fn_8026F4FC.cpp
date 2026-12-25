#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_80383010[];
void Heap_DeleteArray(void* p);   // operator delete[]
void BezierPath__Destroy(void* o, int flags);
}
// Destructor: restores the table, frees the owned buffers and runs the base destructor.
extern "C" void CopiedBezierPath__Destroy(char* o, int flags)
{
    PORT_F(char*, o, 0x14) = lbl_80383010;
    char* a = PORT_F(char*, o, 0x78);
    if (a) delete[] a;
    char* b = PORT_F(char*, o, 0x7c);
    if (b) delete[] b;
    BezierPath__Destroy(o, flags);
}
