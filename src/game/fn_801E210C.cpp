#include "port/types.h"
extern "C" {
extern char lbl_8037E558[], lbl_8037E538[], lbl_8037E468[], lbl_8037E600[];
void fn_801FCF3C(void* p, int v);
void fn_80201F68(void* p, int flags);
}
// Destructor: restores the tables, frees the buffer at +0x4d8, destroys the member and the base.
extern "C" void fn_801E210C(char* o, int flags)
{
    PORT_F(char*, o, 0x190) = lbl_8037E558;
    PORT_F(char*, o, 0x1ac) = lbl_8037E538;
    PORT_F(char*, o, 0x4ac) = lbl_8037E468;
    PORT_F(char*, o, 0x30) = lbl_8037E600;
    char* b = PORT_F(char*, o, 0x4d8);
    if (b) {
        delete b;
        PORT_F(S32, o, 0x4d8) = 0;
    }
    fn_801FCF3C(o + 0x40c, 0);
    fn_80201F68(o, flags);
}
