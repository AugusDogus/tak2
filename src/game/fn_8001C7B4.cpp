#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404EDC;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);
struct TypeId { U32 value, mask; };

}

// Script (flag): music manager field 0x54 = !flag.
extern "C" void fn_8001C7B4(char* a, void* b) {
    int on = fn_802AB650(a, b) != 0;
    if (on) F(int, F(char*, lbl_80404EDC, 0x54a4), 0x54) = 0;
    else F(int, F(char*, lbl_80404EDC, 0x54a4), 0x54) = 1;
}
