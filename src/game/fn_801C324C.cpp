#include "port/types.h"
extern "C" {
void fn_801C6074(void*, int);            // element dtor
void memmove(void*, const void*, int);
void memset(void*, int, int);
}
struct Elem {
    char name[0x20];
    S32 keep;                            // +0x20
};
static inline void Destroy(Elem* e) { if (e) fn_801C6074(e, 3); }
template <class T> struct Ring {
    GP(GP(T)) data;
    S32 count, cap, grow, clearOnFree;
    GP(T)& operator[](int k) { return data[k]; }
    int Wrap(int k) const { int c = count; while (k < 0) k += c; while (k >= c) k -= c; return k; }
    GP(T)& At(int k) { k = Wrap(k); return (*this)[k]; }
    void RemoveAt(int i)
    {
        if (i >= 0) {
            if (i < count) goto ok;
            return;
        }
        i = count - 1;
    ok:
        GP(T)* p = data + i;
        int next = i + 1;
        int tail = count - next;
        if (tail > 0) memmove(p, p + 1, tail * 4);
        count--;
        if (clearOnFree)
            memset(data + count, 0, 4);
    }
};
template <class T> struct RingRef {
    GP(Ring<T>) r;
    S32 owns;
    int Count() const { return r->count; }
    GP(T)& Get(int i) const { return r->At(i); }
    GP(T)* Slot(int i)
    {
        Ring<T>* q = r;
        int n = q->count;
        while (i < 0) i += n;
        while (i >= n) i -= n;
        return q->data + i;
    }
    void Delete(int i)
    {
        if (owns) {
            GP(T)* p = Slot(i);
            if (p) Destroy((T*)*p);
        }
        r->RemoveAt(i);
    }
};
struct Mgr {
    S32 cur;
    S32 on;
    RingRef<Elem> ring;                  // +8
    S32 sel;
    GP(char) line;
    S32 lineSize;
};
// Delete every element without the keep flag (+0x20), then the line buffer.
extern "C" void fn_801C324C(Mgr* o)
{
    int i = 0;
    while (i < o->ring.Count()) {
        if (o->ring.Get(i)->keep) i++;
        else o->ring.Delete(i);
    }
    if (o->line) delete[] o->line;
    o->line = 0;
    o->lineSize = 0;
}
