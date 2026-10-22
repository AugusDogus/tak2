#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_803D6E94[], lbl_803D6E88[];
void fn_801BBB44(void* l, void* p);
void fn_801BBC00(void* l, void* p);
}
// Removes the node from the two lists and clears its flags.
extern "C" void fn_80287864(char* p)
{
    fn_801BBB44(lbl_803D6E94, p);
    fn_801BBC00(lbl_803D6E88, p);
    PORT_F(U16, p, 2) = 0;
}
