#include "port/types.h"
static inline int Has(char* m, int id)
{
    if (m && id) {
        int n = PORT_F(S32, m, 0x18);
        for (int i = 0; i < n; i++) {
            if (id == PORT_F(S32*, m, 0x20)[i]) return 1;
        }
    }
    return 0;
}
// Returns 0 when the id is in the list of the object at +0x40, else the value at +0x5c.
extern "C" int fn_8020C5DC(char* o, int id)
{
    int f = Has(PORT_F(char*, o, 0x40), id);
    if (f) return 0;
    return PORT_F(S32, o, 0x5c);
}
