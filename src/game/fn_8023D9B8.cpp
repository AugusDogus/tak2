#include "port/types.h"
extern "C" {
extern char lbl_80381680[];
extern S32 lbl_80405788;
void fn_80264AB4(int h, void* p);
void fn_8025D4B0(int g, int h, int v);
}
// Destructor: restores the table, releases the handle (+4) and frees the object when bit 0 of the flags is set.
extern "C" void fn_8023D9B8(char* o, int flags)
{
    PORT_F(char*, o, 0xc) = lbl_80381680;
    if (PORT_F(S32, o, 8)) fn_80264AB4(PORT_F(S32, o, 4), o + 8);
    fn_8025D4B0(lbl_80405788, PORT_F(S32, o, 4), 1);
    if (flags & 1) delete o;
}
