#include "port/types.h"
extern "C" { void Heap_DeleteArray(void* p); void* memset(void*, int, unsigned int); }
template <class T> struct Ring {
    GP(T) data;
    S32 count, cap, grow, clearOnFree;
    T& operator[](int k) { return data[k]; }
    int Wrap(int k) const { int c = count; while (k < 0) k += c; while (k >= c) k -= c; return k; }
    T& At(int k) { k = Wrap(k); return (*this)[k]; }
    int Count() const { return count; }
    void Clear()
    {
        if (clearOnFree && data) memset(data, 0, cap * sizeof(T));
        count = 0;
    }
};
struct E { char pad[0x4c]; GP(void) p4c; };
struct O { char pad[0xb4]; Ring<E> a; };
extern "C" void fn_8025DEB8(O* o) {
    for (int i = 0; i < o->a.Count(); i++) {
        void* p = o->a.At(i).p4c;
        if (p) Heap_DeleteArray(p);
    }
    o->a.Clear();
}
