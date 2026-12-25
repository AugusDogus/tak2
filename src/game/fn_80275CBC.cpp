#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern S32 gLevelDbl[];
extern char lbl_803831D4[];
U16* dblFindSection(int kind, const char* s, int a, int b);
char* dblGetItem(void* r, int i);
}
// Finds the table entry equal to the object and returns its id (+0x9c); 0 when absent.
extern "C" int Database__GetLinkedValueForObject(char* o)
{
    U16* r = dblFindSection(0x60, lbl_803831D4, gLevelDbl[0], 0);
    if (r) {
        for (unsigned i = 0; i < *r; i++) {
            if (o == dblGetItem(r, i)) return PORT_F(S32, o, 0x9c);
        }
    }
    return 0;
}
