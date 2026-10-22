#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);
char* fn_802AB73C(void*, void*, S32*);
void* fn_801BB8D8(int);
void fn_801BBA44(void*);
extern GP(char) lbl_80405780;
extern char lbl_80345F34[];
int fn_801CE3A8(void*, const char*, int);

void fn_800B64AC(char*, int);
}

// Script (object, value): fn_800B64AC(object, value).
extern "C" void fn_80024D58(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    fn_800B64AC(o, fn_802AB650(a, b));
}
