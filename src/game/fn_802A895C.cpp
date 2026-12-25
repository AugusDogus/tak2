#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
// A script thread: its value stack holds 4-byte cells, float or int, with one type byte per cell.
struct S {
    char pad[0x8];
    signed char n;
    char pad2[0x30 - 0x9];
    GP(F32) st;
    GP(char) ty;
};
struct T { char pad[0xf0]; GP(S) arr[1]; };
extern "C" int fn_802A895C(T* p, int i, GP(S32)* cnt)
{
    S* s = p->arr[i];
    if (s && F(int, F(char*, s, 0x1c), 0x38)) (*cnt)++;
    if (s->ty[s->n] == 4) {
        F32* q = PORT_PTR(F32, *(S32*)&s->st[s->n]);
        if (q) delete[] q;
    }
    s->st[s->n--] = 0.0f;
    return 0;
}
