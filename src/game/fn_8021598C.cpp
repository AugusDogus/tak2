#include "port/types.h"
extern "C" {
void Heap_DeleteArray(void* p);   // operator delete[]
void Heap_Delete(void* p);   // operator delete
}
// Destructor of the array holder: frees the array at +8 and the object when bit 0 of the flags is set.
extern "C" void Camera__DeleteTrackArray(char* o, int flags)
{
    char* a = PORT_F(char*, o, 8);
    if (a) delete[] a;
    PORT_F(S32, o, 8) = 0;
    if (flags & 1) delete o;
}
