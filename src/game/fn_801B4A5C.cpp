#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct E { S32 a; F32 b, c; };
struct S { char pad[0x2c]; GP(E) arr;
    void Resize(int n) {
        if (arr) delete[] arr;
        arr = new E[n];
        for (int i = 0; i < n; i++) { arr[i].a = 0; arr[i].b = 0.0f; arr[i].c = 1.0f; }
    }
};
extern "C" void SurfSurf__AllocateCells(S* s, int n) { s->Resize(n); }
