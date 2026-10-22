// ppcdiff-run: PPC_CMPVALS=1
#include "port/types.h"
extern "C" {
extern char lbl_803C5D1C[];
char* fn_80250C08(void* o);
void fn_8020B34C(void* o);
}
// Activates the object (+0x250) unless it is held (+0x24c) when its target is of the marked kind (or, for the marked kind, already active).
extern "C" void fn_80207B68(char* o)
{
    char* r = fn_80250C08(o);
    if (r) {
        if ((PORT_F(S32, r, 0) & PORT_F(S32, lbl_803C5D1C, 4)) != PORT_F(S32, lbl_803C5D1C, 0)) {
            if (!PORT_F(S32, o, 0x24c)) {
                PORT_F(S32, o, 0x250) = 1;
                fn_8020B34C(o);
            }
        } else {
            if (PORT_F(S32, r, 0x250)) {
                if (!PORT_F(S32, o, 0x24c)) {
                    PORT_F(S32, o, 0x250) = 1;
                    fn_8020B34C(o);
                }
            }
        }
    }
}
