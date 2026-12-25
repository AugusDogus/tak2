#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern S32 gLevelDbl[];
extern char lbl_803831D4[];
U16* dblFindSection(int kind, const char* s, int a, int b);
char* dblGetItem(void* r, int i);
}
// Finds the table entry with the given id (+0x9c); 0 when absent.
extern "C" char* Database__FindObjectByLinkedValue(int id)
{
    U16* r = dblFindSection(0x60, lbl_803831D4, gLevelDbl[0], 0);
    if (r) {
        for (unsigned i = 0; i < *r; i++) {
            char* e = dblGetItem(r, i);
            if (id == PORT_F(S32, e, 0x9c)) return e;
        }
    }
    return 0;
}
