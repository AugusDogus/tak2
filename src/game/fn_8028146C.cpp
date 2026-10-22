#include "port/types.h"
#include "game/vtab.h"
// True when the list at +8 (linked by +8) contains the id.
extern "C" int fn_8028146C(char* o, int id)
{
    char* p = PORT_F(char*, o, 8);
    if (p) do {
        if (PORT_F(S32, p, 0) == id) return 1;
        p = PORT_F(char*, p, 8);
    } while (p);
    return 0;
}
