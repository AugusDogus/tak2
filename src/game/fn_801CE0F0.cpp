#include "port/types.h"
extern "C" void Heap_DeleteArray(void* p);   // operator delete[]
struct Pool { S32 count; char pad[4]; GP(char) items; };
// Free every buffer of the table (8-byte entries, buffer pointer first) and the table itself.
extern "C" void NameList__Clear(Pool* o)
{
    if (o->items) {
        for (int i = 0; i < o->count; i++) {
            char* p = PORT_F(char*, o->items, i * 8);
            if (p) Heap_DeleteArray(p);
        }
        if (o->items) Heap_DeleteArray(o->items);
        o->items = 0;
        o->count = 0;
    }
}
