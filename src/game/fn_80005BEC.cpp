#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "game/array.h"
extern "C" { extern char lbl_80345558[]; void* fn_802AB650(void*, void*); int fn_802ABAD4(void*, int, const char*); }
template <class T> static inline T& At(Array<T>& a, int i) { return a.data[i]; }
// Script: dst = [ property(src[i]) % 100 for each object in src ].
extern "C" void fn_80005BEC(void* a, void* b) {
    Array<GP(char)>* src = (Array<GP(char)>*)fn_802AB650(a, b);
    Array<int>* dst = (Array<int>*)fn_802AB650(a, b);
    dst->Clear();
    int n = src->count;
    for (int i = 0; i < n; i++) {
        int v = fn_802ABAD4(F(void*, At(*src, i), 0x80), 3, lbl_80345558) % 100;
        dst->Add(v);
    }
}
