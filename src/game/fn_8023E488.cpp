#include "port/types.h"
#include "game/vtab.h"
// Counts the entries of the list at +0 (linked by +0x14).
extern "C" int ActorList__GetCount(char* o)
{
    int n = 0;
    char* e = PORT_F(char*, o, 0);
    if (e) do {
        e = PORT_F(char*, e, 0x14);
        n++;
    } while (e);
    return n;
}
