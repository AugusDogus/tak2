#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct S { char pad[0x8]; signed char n; char pad2[0x30 - 0x9]; GP(F32) st; float Pop() { return st[n--]; } };
struct T { char pad[0xf0]; GP(S) arr[1]; };
extern "C" int fn_802A7714(T* p, int i, GP(S32)* cnt) {
    S* s = p->arr[i];
    if (s && F(int, F(char*, s, 0x1c), 0x38)) (*cnt)++;
    float z = s->Pop();
    float y = s->Pop();
    float x = s->Pop();
    Vec3f v(x, y, z);
    return 0;
}
