#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404F64;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);
char* fn_802AB73C(void*, void*, S32*);
void* memset(void*, int, unsigned int);
void* memcpy(void*, const void*, ...);
void* memmove(void*, const void*, unsigned int);

}
struct Entry { S32 a, b, c; F32 x, y, z; };
struct EntryList {
    GP(Entry) data;
    S32 count, cap, grow, clearOnFree, f14;
    Entry& Get(int i) {
        while (i < 0) i += count;
        while (i >= count) i -= count;
        return data[i];
    }
    void Insert(int i, const Entry& v) {
        if (count == cap) {
            int oldSize = count * sizeof(Entry);
            int newSize = (count + grow) * sizeof(Entry);
            Entry* nd = (Entry*)new char[newSize];
            if (!nd) return;
            if (data) {
                memcpy(nd, data, oldSize);
                if (data) delete data;
            }
            data = nd;
            cap = cap + grow;
            if (clearOnFree) memset((char*)nd + oldSize, 0, newSize - oldSize);
        }
        Entry* d = data;
        Entry* at = d + i;
        int tail = count - i;
        if (tail) memmove(at + 1, at, tail * sizeof(Entry));
        d[i] = v;
        count++;
    }
    void Add(const Entry& v) { Insert(count, v); }
    ~EntryList() {
        if (clearOnFree && data) memset(data, 0, cap * sizeof(Entry));
        count = 0;
        if (data) delete data;
    }
};

// Script (list, a, b, c, x, y, z): append an entry to a script entry list.
extern "C" void fn_8002CEE4(char* a, void* b) {
    EntryList* l = PORT_PTR(EntryList, fn_802AB650(a, b));
    int i0 = fn_802AB650(a, b);
    int i1 = fn_802AB650(a, b);
    int i2 = fn_802AB650(a, b);
    float f0 = fn_802AB6B8(a, b);
    float f1 = fn_802AB6B8(a, b);
    float f2 = fn_802AB6B8(a, b);
    Entry e;
    e.a = i0;
    e.b = i1;
    e.c = i2;
    e.x = f0;
    e.y = f1;
    e.z = f2;
    l->Add(e);
}
