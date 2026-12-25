#include "port/types.h"
struct StrEntry { GP(char) s; S32 pad; };
struct StrTab { S32 count; char vp[4]; GP(StrEntry) items; };
// Entry i of the string table (0 when out of range or empty).
extern "C" const char* NameList__GetEntryName(StrTab* t, int i)
{
    if (t->items && i >= 0 && i < t->count) return t->items[i].s;
    return 0;
}
