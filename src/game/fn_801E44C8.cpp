#include "port/types.h"
extern "C" {
extern char lbl_8037E1A8[], lbl_8037E188[], lbl_8037E0B8[], CMover__vtable[];
void fn_801E18E4(void* p, int v);
void CFloater__dtor(void* o, int flags);
}
// Destructor: restores the tables, destroys the member at +0x574 and frees the buffers at +0x584/+0x5a4, then runs the base destructor.
extern "C" void CMover__dtor(char* o, int flags)
{
    PORT_F(char*, o, 0x190) = lbl_8037E1A8;
    PORT_F(char*, o, 0x1ac) = lbl_8037E188;
    PORT_F(char*, o, 0x4ac) = lbl_8037E0B8;
    PORT_F(char*, o, 0x30) = CMover__vtable;
    char* m = PORT_F(char*, o, 0x574);
    if (m) fn_801E18E4(m, 3);
    char* a = PORT_F(char*, o, 0x584);
    if (a) delete a;
    char* b = PORT_F(char*, o, 0x5a4);
    if (b) delete b;
    CFloater__dtor(o, flags);
}
