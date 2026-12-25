#include "port/types.h"
extern "C" {
extern char lbl_8037F570[], lbl_80345390[];
void Camera__DeleteTrackArray(void* o, int flags);
}
// Destructor: frees the buffer at +0x98, destroys the two holders and restores the base table.
extern "C" void Camera__DestroyTrackData(char* o, int flags)
{
    PORT_F(char*, o, 0xc) = lbl_8037F570;
    delete PORT_F(char*, o, 0x98);
    Camera__DeleteTrackArray(o + 0x80, 2);
    Camera__DeleteTrackArray(o + 0x68, 2);
    PORT_F(char*, o, 0xc) = lbl_80345390;
    if (flags & 1) delete o;
}
