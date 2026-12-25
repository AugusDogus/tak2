#include "port/types.h"
extern "C" {
extern char lbl_8037E558[], lbl_8037E538[], lbl_8037E468[], CFloater__vtable[];
void fn_801FCF3C(void* p, int v);
void CSimple__dtor(void* p, int flags);
}
// Destructor: restores the tables, frees the buffer at +0x4d8, destroys the member and the base.
extern "C" void CFloater__dtor(char* o, int flags)
{
    PORT_F(char*, o, 0x190) = lbl_8037E558;
    PORT_F(char*, o, 0x1ac) = lbl_8037E538;
    PORT_F(char*, o, 0x4ac) = lbl_8037E468;
    PORT_F(char*, o, 0x30) = CFloater__vtable;
    char* b = PORT_F(char*, o, 0x4d8);
    if (b) {
        delete b;
        PORT_F(S32, o, 0x4d8) = 0;
    }
    fn_801FCF3C(o + 0x40c, 0);
    CSimple__dtor(o, flags);
}
