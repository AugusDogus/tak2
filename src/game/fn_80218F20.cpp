#include "port/types.h"
extern "C" {
extern char lbl_8037F4F8[], lbl_80345390[];
extern S32 lbl_80405730;
void CTextItem_dtor(void* p, int v);
}
// Destructor: clears the global, destroys the two members and restores the base table.
extern "C" void fn_80218F20(char* o, int flags)
{
    PORT_F(char*, o, 0xc) = lbl_8037F4F8;
    lbl_80405730 = 0;
    CTextItem_dtor(o + 0x21c, 2);
    CTextItem_dtor(o + 0x30, 2);
    PORT_F(char*, o, 0xc) = lbl_80345390;
    if (flags & 1) delete o;
}
