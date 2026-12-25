#include "port/types.h"
extern "C" {
void* memset(void*, int, unsigned int);
void* memcpy(void*, const void*, ...);
void* memmove(void*, const void*, unsigned int);
}
struct X;
struct PList {
    GP(GP(X)) data;
    S32 count, cap, grow, clearOnFree;
    int Insert(int i, X* const& v) {
        if (count == cap) {
            int oldSize = count * 4 /* guest pointer size */;
            int newSize = (count + grow) * 4 /* guest pointer size */;
            GP(X)* nd = (GP(X)*)new char[newSize];
            if (!nd) return 0;
            if (data) {
                memcpy(nd, data, oldSize);
                if (data) delete data;
            }
            data = nd;
            cap = cap + grow;
            if (clearOnFree) memset((char*)nd + oldSize, 0, newSize - oldSize);
        }
        GP(X)* d = data;
        GP(X)* at = d + i;
        int tail = count - i;
        if (tail) memmove(at + 1, at, tail * 4 /* guest pointer size */);
        d[i] = v;
        count++;
        return 1;
    }
    int Add(X* const& v) { return Insert(count, v); }
};
struct O { char pad[0x1c]; GP(PList) l; };
extern "C" {
int fn_802F702C(O*, int);
X* fn_802F6648(void*, O*, int, float);
void LevelObjectList__DestroyAll(X*, int);
void* __builtin_new(unsigned);
}
extern "C" int fn_802F6EB4(O* o, int a, float f) {
    int r = fn_802F702C(o, a);
    if (r >= 0) return r;
    X* x = fn_802F6648(__builtin_new(0x50), o, a, f);
    if (!x) return -1;
    PList* l = o->l;
    X* v = x;
    if (!l->Add(v)) {
        if (x) LevelObjectList__DestroyAll(x, 3);
        return -1;
    }
    return o->l->count - 1;
}
