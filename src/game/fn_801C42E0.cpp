#include "port/types.h"
extern "C" {
const char* fn_801C43C8(const char*);    // skip blanks
int fn_801C4394(int, const char*);       // char in set
}
// Copy the next token (up to max characters, ending at a delimiter) to out; *hit tells whether a
// delimiter ended it (it is skipped). Returns the rest of the text, blanks skipped.
extern "C" const char* fn_801C42E0(const char* s, const char* delims, char* out, int max, S32* hit)
{
    const char* p = fn_801C43C8(s);
    while ((signed char)*p && !fn_801C4394((signed char)*p, delims) && max > 0) {
        *out++ = *p++;
        max--;
    }
    *out = 0;
    int d = fn_801C4394((signed char)*p, delims);
    if (hit) *hit = d;
    if (d) p++;
    return fn_801C43C8(p);
}
