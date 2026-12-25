#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" char lbl_80379B90[]; extern "C" char lbl_80379BC0[];
struct S { S32 n; GP(GP(char)) names; GP(char) a; GP(char) b; };
extern "C" void Assert__Destroy(char* s, int flags) {
    F(char*, s, 0x10) = lbl_80379B90;
    if (F(char*, s, 0xc)) delete[] F(char*, s, 0xc);
    if (F(char*, s, 0x8)) delete[] F(char*, s, 0x8);
    for (int i = 0; i < F(int, s, 0); i++) {
        if (F(GP(char)*, s, 4)[i]) delete[] F(GP(char)*, s, 4)[i];
    }
    if (F(GP(char)*, s, 4)) delete[] F(GP(char)*, s, 4);
    F(char*, s, 0x10) = lbl_80379BC0;
    if (flags & 1) delete s;
}
