#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_CMPVALS=1
#include "game/vtab.h"
extern "C" {
void* memmove(void*, const void*, unsigned);
void* memset(void*, int, unsigned);
int fn_80190C20(const char*, const char*);
}
template <class T> inline void Destroy(T* x) { if (x) delete x; }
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
    GP(T)& Get(int k) const { return r->At(k); }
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
// A free alias record, and a named entry with virtual destructor.
struct Alias { GP(Alias) next; };
struct Entry { GP(Entry) next; char d[0x60]; virtual int s0(); virtual void v1(); virtual void v2(); virtual ~Entry(); };
struct Bank {
    char pad[0x188];
    RingRef<Entry> entries;
    RingRef<Alias> aliases;
    char pad198[0x20];
    GP(Alias) freeAliases;
};
extern "C" {
const char* fn_80268D30(Alias*);
const char* fn_80268EC0(Entry*);
void fn_8025DA3C(Bank*, Entry*);
}
static inline void Free(Bank* o, Alias* a) { if (a) { a->next = o->freeAliases; o->freeAliases = a; } }
// Removes the alias or, failing that, the entry with this name; returns whether one was found.
extern "C" int fn_8025CD2C(Bank* o, const char* name)
{
    int i;
    for (i = 0; i < o->aliases.Count(); i++) {
        if (!fn_80190C20(fn_80268D30(o->aliases.Get(i)), name)) {
            Free(o, o->aliases.Get(i));
            o->aliases.Delete(i);
            return 1;
        }
    }
    for (i = 0; i < o->entries.Count(); i++) {
        if (!fn_80190C20(fn_80268EC0(o->entries.Get(i)), name)) {
            fn_8025DA3C(o, o->entries.Get(i));
            o->entries.Delete(i);
            return 1;
        }
    }
    return 0;
}
