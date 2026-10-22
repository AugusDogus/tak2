#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct T { char pad[0xf0]; GP(char) arr[1]; };
extern "C" void fn_802A5DB4(T* p, int i, char v) {
    char* x = p->arr[i];
    if (x) F(char, x, 0x5) = v;
}
