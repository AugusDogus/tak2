#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) gWorld;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);
char* ts_PopString(void*, void*, S32*);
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
extern "C" void Final__TGAIListAdd(char* a, void* b) {
    EntryList* l = PORT_PTR(EntryList, ts_PopInt(a, b));
    int i0 = ts_PopInt(a, b);
    int i1 = ts_PopInt(a, b);
    int i2 = ts_PopInt(a, b);
    float f0 = ts_PopFloat(a, b);
    float f1 = ts_PopFloat(a, b);
    float f2 = ts_PopFloat(a, b);
    Entry e;
    e.a = i0;
    e.b = i1;
    e.c = i2;
    e.x = f0;
    e.y = f1;
    e.z = f2;
    l->Add(e);
}
