#include "port/types.h"
struct Arr24 { GP(char) data; S32 count; };
struct Store { GP(Arr24) arr; S32 count; };
// Free the store's record array.
extern "C" void Environment__ClearEntityList(Store* s)
{
    Arr24* a = s->arr;
    if (a) {
        if (a->data) delete a->data;
        delete (char*)a;
        s->arr = 0;
    }
}
