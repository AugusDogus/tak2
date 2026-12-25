#include "port/types.h"
#ifdef TAK2_HOST
#include <string.h>
#else
extern "C" {
void* memset(void*, int, unsigned);
void* memcpy(void*, const void*, ...);
void* memmove(void*, const void*, unsigned);
}
#endif
template <class T> struct Array {
    GP(T) data;
    S32 count;
    S32 cap;
    S32 grow;
    S32 clearOnFree;
    S32 f14;
#ifdef TAK2_HOST
    void* operator new(size_t n) { return port_alloc(n, 0); }
#endif
    Array(int c, int g)
    {
        data = PORT_NEW_ARR(T, c);
        cap = c;
        count = 0;
        grow = g;
        clearOnFree = 0;
        f14 = 0;
    }
    void Clear()
    {
        if (clearOnFree && data) memset(data, 0, cap * sizeof(T));
        count = 0;
    }
    void Free() { if (data) PORT_DELETE(data); }
    T& Get(int i)
    {
        int n = count;
        while (i < 0) i += n;
        while (i >= n) i -= n;
        return data[i];
    }
    int Insert(int i, const T& v)
    {
        if (count == cap) {
            int oldSize = count * sizeof(T);
            int newSize = (count + grow) * sizeof(T);
            T* nd = (T*)PORT_NEW_ARR(char, newSize);
            if (!nd) return 0;
            if (data) {
                memcpy(nd, data, oldSize);
                if (data) PORT_DELETE(data);
            }
            data = nd;
            cap = cap + grow;
            if (clearOnFree) memset((char*)nd + oldSize, 0, newSize - oldSize);
        }
        T* d = data;
        T* at = d + i;
        int tail = count - i;
        if (tail) memmove(at + 1, at, tail * sizeof(T));
        d[i] = v;
        count++;
        return 1;
    }
    int Add(const T& v) { return Insert(count, v); }
};
struct Item { char pad[4]; virtual void Destroy(int); };
struct PtrList {
    GP(Array<GP(Item)>) list; S32 owns;
    void Destroy()
    {
        if (owns) {
            unsigned n = list->count;
            for (unsigned i = 0; i < n; i++) {
                Item* e = list->Get(i);
                if (e) e->Destroy(3);
            }
        }
        list->Clear();
        Array<GP(Item)>* l = list;
        if (l) {
            l->Free();
            PORT_DELETE(l);
        }
    }
};
struct Elem { char d[8]; ~Elem() {} };
struct Mgr { char pad[0x20]; PtrList items; char pad2[8]; GP(char) p30; GP(Elem) p34; GP(char) p38; };
extern "C" void fn_802C46E0(Mgr* o, int flags)
{
    if (o->p38) delete[] o->p38;
    if (o->p30) delete[] o->p30;
    delete[] o->p34;
    o->items.Destroy();
    if (flags & 1) PORT_DELETE(o);
}
