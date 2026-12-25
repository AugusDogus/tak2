#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "game/array.h"
extern "C" { extern char lbl_80345558[]; void* ts_PopInt(void*, void*); int ts_GetVarInt(void*, int, const char*); }
template <class T> static inline T& At(Array<T>& a, int i) { return a.data[i]; }
// Script: dst = [ property(src[i]) % 100 for each object in src ].
extern "C" void AnmlTmpl__CreateCollLayerList(void* a, void* b) {
    Array<GP(char)>* src = (Array<GP(char)>*)ts_PopInt(a, b);
    Array<int>* dst = (Array<int>*)ts_PopInt(a, b);
    dst->Clear();
    int n = src->count;
    for (int i = 0; i < n; i++) {
        int v = ts_GetVarInt(F(void*, At(*src, i), 0x80), 3, lbl_80345558) % 100;
        dst->Add(v);
    }
}
