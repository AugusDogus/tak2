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
    static int Wrap(int i, int n) {
        while (i < 0) i += n;
        while (i >= n) i -= n;
        return i;
    }
    Entry& Get(int i) {
        i = Wrap(i, count);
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

// Script (list, i): push entry i (wrapped) of a script entry list.
extern "C" void fn_8002D090(char* a, void* b) {
    EntryList* l = PORT_PTR(EntryList, fn_802AB650(a, b));
    Entry& e = l->Get(fn_802AB650(a, b));
    fn_802AB564(a, b, e.a);
    fn_802AB564(a, b, e.b);
    fn_802AB564(a, b, e.c);
    fn_802AB5A4(a, b, e.x);
    fn_802AB5A4(a, b, e.y);
    fn_802AB5A4(a, b, e.z);
}
