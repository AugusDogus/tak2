#include "port/types.h"
#include "game/vtab.h"
extern "C" {
char* fn_802646F8(void* o, int);
char* fn_8026884C(void* p);
void fn_802685BC(void* p);
void fn_8026A5CC(void* p, int v);
}
// Unregisters the object's entry (and releases its sub-entry); returns whether there was one.
extern "C" int fn_802645D8(char* o, int pa4)
{
    char* q = fn_802646F8(o, pa4);
    int r = 0;
    if (q) {
        char* a = fn_8026884C(q);
        fn_802685BC(q);
        if (a) fn_8026A5CC(a, 3);
        r = 1;
    }
    return r;
}
