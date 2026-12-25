#include "port/types.h"
// Split a "~key:value" line in place: *key = key text, *val = text after the ':' (0 when there is none). True when a value was found.
typedef GP(char) StrPtr;
extern "C" int fn_801CEBB8(void* self, char* line, StrPtr* key, StrPtr* val)
{
    if (line[0] != '~') return 0;
    *key = line + 1;
    *val = 0;
    for (int i = 1; line[i]; i++) {
        if (line[i] == ':') {
            line[i] = 0;
            *val = &line[i + 1];
            break;
        }
    }
    return *val != 0;
}
