#include "port/types.h"
struct Rec { GP(char) name; S32 id; char pad[0x14 - 8]; };
extern "C" Rec lbl_80374730[];
// Name of the entry with this id in the 0x10d-entry table, or 0.
extern "C" char* ActorTypeNameFromId(int id)
{
    Rec* r = lbl_80374730;
    for (int i = 0; i < 0x10d; i++, r++)
        if (r->id == id) return r->name;
    return 0;
}
