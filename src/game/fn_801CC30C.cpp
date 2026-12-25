#include "port/types.h"
extern "C" char* dblFindSection(int id, int kind, void* h, int z);
// Number of entries in this object's kind-0x201 table (0 when it has none).
extern "C" int fn_801CC30C(char* o, int kind)
{
    char* t = dblFindSection(0x201, kind, PORT_F(char*, o, 0x10), 0);
    int r;
    if (!t) r = 0;
    else r = PORT_F(U16, t, 0);
    return r;
}
