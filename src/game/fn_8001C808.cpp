#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404EDC;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);
struct TypeId { U32 value, mask; };

extern char lbl_8034692C[];
void fn_80055000(void*, const char*, int);
}

// Script (n): fn_80055000(globals + 0x15c, string, n).
extern "C" void fn_8001C808(char* a, void* b) {
    char* p = lbl_80404EDC + 0x15c;
    fn_80055000(p, lbl_8034692C, fn_802AB650(a, b));
}
