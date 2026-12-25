#include "port/types.h"
extern "C" {
const char* String__SkipWhitespace(const char*);    // skip blanks
int String__IsCharInSet(int, const char*);       // char in set
}
// Copy the next token (up to max characters, ending at a delimiter) to out; *hit tells whether a
// delimiter ended it (it is skipped). Returns the rest of the text, blanks skipped.
extern "C" const char* String__ReadToken(const char* s, const char* delims, char* out, int max, S32* hit)
{
    const char* p = String__SkipWhitespace(s);
    while ((signed char)*p && !String__IsCharInSet((signed char)*p, delims) && max > 0) {
        *out++ = *p++;
        max--;
    }
    *out = 0;
    int d = String__IsCharInSet((signed char)*p, delims);
    if (hit) *hit = d;
    if (d) p++;
    return String__SkipWhitespace(p);
}
