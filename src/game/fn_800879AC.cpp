#include "port/types.h"
struct Arr24 { GP(char) data; S32 count; };
struct Store { GP(Arr24) arr; S32 count; };
// Store destructor: free the record array, free when asked.
extern "C" void Environment__DestroyEntityList(Store* s, int flags)
{
    Arr24* a = s->arr;
    if (a) {
        if (a->data) delete a->data;
        delete (char*)a;
    }
    if (flags & 1) delete (char*)s;
}
