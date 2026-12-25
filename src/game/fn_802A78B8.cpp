#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct S {
    char pad[0x8];
    signed char n;
    char pad2[0x30 - 0x9];
    GP(F32) st;
    float Pop() { return st[n--]; }
};
struct T { char pad[0xf0]; GP(S) arr[1]; };
extern "C" int fn_802A78B8(T* p, int i, GP(S32)* cnt)
{
    S* s = p->arr[i];
    if (s && F(int, F(char*, s, 0x1c), 0x38)) (*cnt)++;
    Vec3f v(s->Pop(), 0.0f, 0.0f);
    return 0;
}
