#include "port/types.h"
extern "C" {
int strncasecmp(const char* a, const char* b, int n);   // strncmp
int strcasecmp(const char* a, const char* b);          // strcmp
}
struct StrBase {
    S32 count;
    virtual const char* Get(int i);
};
// Index of the entry equal to name (compared over len characters, or fully when len < 0); -1 when absent.
extern "C" int CSurfaceTable_FindType(StrBase* t, const char* name, int len)
{
    if (!name || !*name) return -1;
    int i;
    if (len >= 0) {
        for (i = 0; i < t->count; i++) {
            const char* s = t->Get(i);
            if (s && strncasecmp(name, s, len) == 0) break;
        }
    } else {
        for (i = 0; i < t->count; i++) {
            const char* s = t->Get(i);
            if (s && strcasecmp(name, s) == 0) break;
        }
    }
    int r = -1;
    if (i < t->count) r = i;
    return r;
}
