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
extern "C" void Final__TGAIListGet(char* a, void* b) {
    EntryList* l = PORT_PTR(EntryList, ts_PopInt(a, b));
    Entry& e = l->Get(ts_PopInt(a, b));
    ts_PushInt(a, b, e.a);
    ts_PushInt(a, b, e.b);
    ts_PushInt(a, b, e.c);
    ts_PushFloat(a, b, e.x);
    ts_PushFloat(a, b, e.y);
    ts_PushFloat(a, b, e.z);
}
