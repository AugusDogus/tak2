#include "port/types.h"
extern "C" void ProtagonistGroup__RemoveSubgroup(void* o, void* e);
// Releases every entry of the list at +0x3c.
extern "C" void ProtagonistGroup__RemoveAllSubgroups(char* o)
{
    char* n = PORT_F(char*, o, 0x3c);
    if (n) do {
        char* c = n;
        n = PORT_F(char*, n, 0x10);
        ProtagonistGroup__RemoveSubgroup(o, c);
    } while (n);
}
