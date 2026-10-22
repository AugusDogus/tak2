#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct T { char pad[0xf0]; GP(char) arr[1]; };
extern "C" int fn_802A757C(T* p, int i, GP(S32)* n) {
    char* x = p->arr[i];
    if (x && F(int, F(char*, x, 0x1c), 0x38)) (*n)++;
    return 0;
}
