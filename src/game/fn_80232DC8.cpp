#include "port/types.h"
struct List { char pad[0x18]; S32 count; S32 pad2; GP(S32) items; };
struct A { char pad[0x38]; S32 x38; char pad2[4]; GP(List) list; };
static inline int contains(List* l, int key) {
    if (l != 0 && key != 0) {
        int n = l->count;
        for (int i = 0; i < n; i++)
            if (key == l->items[i]) return 1;
    }
    return 0;
}
extern "C" void* fn_80232DC8(A* self, int key) {
    if (contains(self->list, key)) return 0;
    return &self->x38;
}
