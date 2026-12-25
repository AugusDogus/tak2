// ppcdiff-plain: off random list and array counts loop past the step limit; steered destructor inputs below
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=1 PPC_POKE=0x8100001c=0x82000000,0x82000000=0x82000100,0x82000004=3,0x82000008=4,0x82000100=0x83000000,0x82000104=0,0x82000108=0x83000100,0x81000008=0x84000000,0x84000000=0x84000100,0x84000004=2,0x84000100=0x85000000,0x84000104=0,0x81000020=1,0x82000010=1
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0 PPC_POKE=0x8100001c=0x82000000,0x82000000=0x82000100,0x82000004=3,0x82000008=4,0x82000100=0x83000000,0x82000104=0,0x82000108=0x83000100,0x81000008=0x84000000,0x84000000=0x84000100,0x84000004=2,0x84000100=0x85000000,0x84000104=0,0x81000020=0,0x82000010=0
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0 PPC_POKE=0x8100001c=0x82000000,0x82000000=0x82000100,0x82000004=3,0x82000008=4,0x82000100=0x83000000,0x82000104=0,0x82000108=0x83000100,0x81000008=0x84000000,0x84000000=0x84000100,0x84000004=2,0x84000100=0x85000000,0x84000104=0,0x81000020=1,0x82000010=1,0x82000000=0,0x82000004=0,0x81000008=0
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
struct Item;
extern "C" void fn_802F66F0(Item*, int);
struct PtrList {
    GP(Array<GP(Item)>) list; S32 owns;
    void Destroy()
    {
        if (owns) {
            unsigned n = list->count;
            for (unsigned i = 0; i < n; i++) {
                Item* e = list->Get(i);
                if (e) fn_802F66F0(e, 3);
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
struct Blocks {
    GP(GP(char)) data; S32 count;
    GP(char)& operator[](int i) { return data[i]; }
};
struct Mgr {
    S32 w0, w4; GP(Blocks) blocks; char pad[0x1c - 0xc]; PtrList items;
    void FreeBlocks()
    {
        if (blocks) {
            int n = blocks->count;
            for (int i = 0; i < n; i++) {
                char* b = (*blocks)[i];
                delete[] b;
            }
            Blocks* l = blocks;
            if (l) {
                if (l->data) PORT_DELETE(l->data);
                PORT_DELETE(l);
            }
            blocks = 0;
        }
    }
};
extern "C" void fn_802F6CB0(Mgr* o, int flags)
{
    o->items.Destroy();
    o->FreeBlocks();
    if (flags & 1) PORT_DELETE(o);
}
