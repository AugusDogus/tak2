#include "port/types.h"
#ifdef TAK2_HOST
#include <string.h>
#else
extern "C" {
void* memmove(void* d, const void* s, unsigned n);
void* memset(void* p, int c, unsigned n);
}
#endif
struct Ent { S32 a; U16 id; U16 b; };
struct Ring {
    GP(Ent) data;
    S32 count, cap, grow, clearOnFree;
    Ent& Get(int i)
    {
        int n = count;
        while (i < 0) i += n;
        while (i >= n) i -= n;
        return data[i];
    }
    void Remove(int i)
    {
        if (i < 0) i = count - 1;
        else if (i >= count) return;
        Ent* e = data + i;
        int j = i + 1;
        int n = count - j;
        if (n > 0) memmove(e, e + 1, n * sizeof(Ent));
        count--;
        if (clearOnFree) memset(data + count, 0, sizeof(Ent));
    }
};
// Removes every entry whose id equals the key from the ring, walking from the last entry down.
extern "C" void fn_8028CFCC(int key, Ring* r)
{
    for (int i = r->count - 1; i >= 0; i--) {
        if (r->Get(i).id == key) r->Remove(i);
    }
}
