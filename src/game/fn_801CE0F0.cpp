#include "port/types.h"
extern "C" void fn_801BBA44(void* p);   // operator delete[]
struct Pool { S32 count; char pad[4]; GP(char) items; };
// Free every buffer of the table (8-byte entries, buffer pointer first) and the table itself.
extern "C" void fn_801CE0F0(Pool* o)
{
    if (o->items) {
        for (int i = 0; i < o->count; i++) {
            char* p = PORT_F(char*, o->items, i * 8);
            if (p) fn_801BBA44(p);
        }
        if (o->items) fn_801BBA44(o->items);
        o->items = 0;
        o->count = 0;
    }
}
