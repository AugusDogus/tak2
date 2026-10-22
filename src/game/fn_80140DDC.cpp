#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" { extern GP(void) lbl_8040513C; extern F32 lbl_80362E98[]; char* fn_80149DD0(void* t, int k, int b); }
extern "C" float fn_80140DDC(GP(char)* a, int b) {
    char* r = fn_80149DD0(lbl_8040513C, F(int, *a, 0x14), b);
    float f;
    if (!r) f = lbl_80362E98[0];
    else f = F(float, r, 0x10);
    return f;
}
