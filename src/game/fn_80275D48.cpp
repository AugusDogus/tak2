#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern S32 lbl_803D53F4[];
extern char lbl_803831D4[];
U16* fn_80274F60(int kind, const char* s, int a, int b);
char* fn_80275B34(void* r, int i);
}
// Finds the table entry with the given id (+0x9c); 0 when absent.
extern "C" char* fn_80275D48(int id)
{
    U16* r = fn_80274F60(0x60, lbl_803831D4, lbl_803D53F4[0], 0);
    if (r) {
        for (unsigned i = 0; i < *r; i++) {
            char* e = fn_80275B34(r, i);
            if (id == PORT_F(S32, e, 0x9c)) return e;
        }
    }
    return 0;
}
