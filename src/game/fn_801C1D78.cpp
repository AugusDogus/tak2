#include "port/types.h"
extern "C" {
void* memmove(void*, const void*, unsigned);
void* memset(void*, int, unsigned);
}
struct Elem;
struct Ring {
    GP(GP(Elem)) data;
    S32 count, cap, grow, clear, f14;
    int RemoveAt(int i)
    {
        if (i < 0) i = count - 1;
        else if (i >= count) return 0;
        GP(Elem)* p = data + i;
        int next = i + 1;
        int tail = count - next;
        if (tail > 0) memmove(p, p + 1, tail * 4);
        count--;
        if (clear) memset(data + count, 0, 4);
        return 1;
    }
};
extern "C" void fn_801C6074(Elem*, int);         // element destructor
inline void Destroy(Elem* x) { if (x) fn_801C6074(x, 3); }
struct RingRef {
    GP(Ring) r;
    S32 owns;
    GP(Elem)* Slot(int i) const {
        Ring* q = r;
        int n = q->count;
        while (i < 0) i += n;
        while (i >= n) i -= n;
        return q->data + i;
    }
    int Delete(int i)
    {
        if (owns) {
            GP(Elem)* p = Slot(i);
            if (p) Destroy(*p);
        }
        return r->RemoveAt(i);
    }
};
struct Mgr {
    S32 cur;
    S32 on;
    RingRef ring;                        // +8
    S32 sel;
};
extern "C" int fn_801C34A4(Mgr*, const char*);   // index by name
// Remove (and delete, when owned) the element called name; the default element 0 stays.
extern "C" int fn_801C1D78(Mgr* o, const char* name)
{
    int i = fn_801C34A4(o, name);
    if (i < 0) return 0;
    if (i == 0) return 0;
    return o->ring.Delete(i);
}
