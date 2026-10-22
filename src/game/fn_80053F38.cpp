#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Small { S32 a, b; };
extern "C" {
extern Small lbl_80405B78;
void fn_8027509C(void*, int, int);
}

extern "C" Small* fn_80053F38(char* h) {
    fn_8027509C(&lbl_80405B78, F(int, h, 0x54b4), 0);
    return &lbl_80405B78;
}
