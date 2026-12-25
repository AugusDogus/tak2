#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
// A script thread: its value stack holds 4-byte cells, float or int, with one type byte per cell.
struct S {
    char pad[0x8];
    signed char n;
    char pad2[0x30 - 0x9];
    GP(F32) st;
    F32* Top() { return &st[n]; }
    void SetTop(float f) { st[n] = f; }
    F32* Pop() { F32* q = &st[n]; n--; return q; }
};
struct T { char pad[0xf0]; GP(S) arr[1]; };
extern "C" int fn_802A9340(T* p, int i, GP(S32)* cnt)
{
    S* s = p->arr[i];
    if (s && F(int, F(char*, s, 0x1c), 0x38)) (*cnt)++;
    int b = *(S32*)s->Pop();
    int v = *(S32*)s->Top() ^ b;
    s->SetTop(*(float*)&v);
    return 0;
}
