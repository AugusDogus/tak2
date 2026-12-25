#include "port/types.h"
struct Range { U16 start, size; GP(void) slots; };
// Range (of 100 ids) containing id among the 30 entries; past the end when none does.
extern "C" Range* TexBind__FindBlock(Range* t, unsigned id)
{
    Range* e = t;
    for (int n = 30; n; n--) {
        if (id <= (unsigned short)(e->start + 99)) return e;
        e++;
    }
    if (!e) return 0;
    return e;
}
