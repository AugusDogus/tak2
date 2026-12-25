#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct S { char pad[0xf0]; GP(char) arr[1]; };
extern "C" int AnimScript__OpDropReturn(S* self, int idx, S32* count) {
    char* e = self->arr[idx];
    if (e != 0 && F(int, F(char*, e, 0x1c), 0x38) != 0) *count += 4;
    F(unsigned char, e, 0x9) -= 0x1;
    return 0;
}
