#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_80382F30[];
void Heap_DeleteArray(void* p);   // operator delete[]
}
// Destructor: restores the table, frees the owned buffer (+4 when flagged in +0xc) and the object when bit 0 of the flags is set.
extern "C" void Path__Destroy(char* o, int flags)
{
    char* b = PORT_F(char*, o, 4);
    PORT_F(char*, o, 0x14) = lbl_80382F30;
    if (b) {
        if (PORT_F(S32, o, 0xc) & 1) delete[] b;
    }
    if (flags & 1) delete o;
}
