#include "port/types.h"
extern "C" void* memset(void*, int, unsigned int);
struct Item { char pad[0x48]; virtual void Destroy(int); };
struct List {
    GP(GP(Item)) data; S32 count; S32 cap; S32 grow; S32 clearOnFree;
    Item*& operator[](int i) { return data[i]; }
    Item* At(int i) {
        int n = count;
        while (i < 0) i += n;
        while (i >= n) i -= n;
        return (*this)[i];
    }
    void Clear() {
        if (clearOnFree && data) memset(data, 0, cap * 4);
        count = 0;
    }
};
struct Owner { GP(List) list; S32 owns; };
// Destructor of the prototype registry: destroy owned prototypes, clear and free the list, free when asked.
extern "C" void fn_80086624(Owner* o, int flags)
{
    if (o->owns) {
        unsigned n = o->list->count;
        for (unsigned i = 0; i < n; i++) {
            Item* it = o->list->At(i);
            if (it) it->Destroy(3);
        }
    }
    o->list->Clear();
    List* l = o->list;
    if (l) {
        if (l->data) delete (char*)l->data;
        delete (char*)l;
    }
    if (flags & 1) delete (char*)o;
}
