#include "port/types.h"
extern "C" {
void* memset(void*, int, unsigned int);
void* memcpy(void*, const void*, ...);
void* memmove(void*, const void*, unsigned int);
}
struct IntList {
    GP(S32) data;
    S32 count, cap, grow, clearOnFree;
    void Insert(int i, const int& v) {
        if (count == cap) {
            int oldSize = count * sizeof(int);
            int newSize = (count + grow) * sizeof(int);
            S32* nd = (S32*)new char[newSize];
            if (!nd) return;
            if (data) {
                memcpy(nd, data, oldSize);
                if (data) delete data;
            }
            data = nd;
            cap = cap + grow;
            if (clearOnFree) memset((char*)nd + oldSize, 0, newSize - oldSize);
        }
        S32* d = data;
        S32* at = d + i;
        int tail = count - i;
        if (tail) memmove(at + 1, at, tail * sizeof(int));
        d[i] = v;
        count++;
    }
    void Add(const int& v) { Insert(count, v); }
};
struct O { char pad[0x20]; GP(IntList) l; char pad2[8]; S32 i2c; };
extern "C" int fn_802C4864(O* o, int v) {
    if (o->i2c != 0 || v == 0) return 0;
    IntList* l = o->l;
    int t = v;
    l->Add(t);
    return 1;
}
