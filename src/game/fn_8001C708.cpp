#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404EDC;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);
struct TypeId { U32 value, mask; };

int fn_80099988(int, int, int, int);
}

// Script (a, b, c, d): push fn_80099988(a, b, c, d).
extern "C" void fn_8001C708(char* a, void* b) {
    int p0 = fn_802AB650(a, b);
    int p1 = fn_802AB650(a, b);
    int p2 = fn_802AB650(a, b);
    int p3 = fn_802AB650(a, b);
    fn_802AB564(a, b, fn_80099988(p0, p1, p2, p3));
}
