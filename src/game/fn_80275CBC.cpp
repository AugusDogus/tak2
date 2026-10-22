#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern S32 lbl_803D53F4[];
extern char lbl_803831D4[];
U16* fn_80274F60(int kind, const char* s, int a, int b);
char* fn_80275B34(void* r, int i);
}
// Finds the table entry equal to the object and returns its id (+0x9c); 0 when absent.
extern "C" int fn_80275CBC(char* o)
{
    U16* r = fn_80274F60(0x60, lbl_803831D4, lbl_803D53F4[0], 0);
    if (r) {
        for (unsigned i = 0; i < *r; i++) {
            if (o == fn_80275B34(r, i)) return PORT_F(S32, o, 0x9c);
        }
    }
    return 0;
}
