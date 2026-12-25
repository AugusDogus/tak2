#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000008=0x92100000,0x9200000c=1,0x92000014=0x92400000,0x92000018=64,0x92100000=0x92200000,0x92100004=3,0x92100008=8,0x92100010=1,0x92200000=0x92300000,0x92300020=1,0x92200004=0x92300100,0x92300120=0,0x92200008=0x92300200,0x92300220=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000008=0x92100000,0x9200000c=0,0x92000014=0x0,0x92000018=64,0x92100000=0x92200000,0x92100004=3,0x92100008=8,0x92100010=0,0x92200000=0x92300000,0x92300020=0,0x92200004=0x92300100,0x92300120=0,0x92200008=0x92300200,0x92300220=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000008=0x92100000,0x9200000c=1,0x92000014=0x92400000,0x92000018=64,0x92100000=0x92200000,0x92100004=3,0x92100008=8,0x92100010=1,0x92200000=0x92300000,0x92300020=0,0x92200004=0x92300100,0x92300120=0,0x92200008=0x92300200,0x92300220=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000008=0x92100000,0x9200000c=1,0x92000014=0x92400000,0x92000018=64,0x92100000=0x92200000,0x92100004=3,0x92100008=8,0x92100010=0,0x92200000=0x92300000,0x92300020=1,0x92200004=0x92300100,0x92300120=1,0x92200008=0x92300200,0x92300220=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000008=0x92100000,0x9200000c=1,0x92000014=0x0,0x92000018=64,0x92100000=0x92200000,0x92100004=0,0x92100008=8,0x92100010=1
// ppcdiff-plain: off random ring counts never finish (step limit); the steered runs build the ring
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
