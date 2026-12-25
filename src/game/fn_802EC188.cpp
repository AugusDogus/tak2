// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
void* memcpy(void*, const void*, U32);
void* memmove(void*, const void*, U32);
void* memset(void*, int, U32);
void* fn_801BB95C(unsigned int);
void fn_801BB9E0(void*);
}
template <class T> struct Array {
    GP(T) data;
    S32 count, cap, grow, clear;
    void Insert(int at, const T& v)
    {
        if (count == cap) {
            unsigned oldSize = count * sizeof(T);
            unsigned newSize = (count + grow) * sizeof(T);
            T* p = (T*)fn_801BB95C(newSize);
            if (p == 0) return;
            if (data) {
                memcpy(p, data, oldSize);
                if (data) fn_801BB9E0(data);
            }
            data = p;
            cap = cap + grow;
            if (clear) memset((char*)p + oldSize, 0, newSize - oldSize);
        }
        T* d = data;
        T* slot = d + at;
        int tail = count - at;
        if (tail) memmove(slot + 1, slot, tail * sizeof(T));
        d[at] = v;
        count++;
    }
    int Add(const T& v) { Insert(count, v); return count - 1; }
};
struct Model {
    S32 a, b;
    void Set(int x, int y) { a = x; b = y; }
    Model& operator=(const Model& o) { Set(o.a, o.b); return *this; }
};
extern "C" Model* fn_801CB364(int, int, int, int);
extern "C" int fn_802EC188(Array<Model>* models, int a, int b)
{
    Model* p = fn_801CB364(a, b, 0, 0);
    if (p == 0) return 0;
    Model m = *p;
    return models->Add(m);
}
