#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
extern GP(char) lbl_8040572C;              // cameras (0xe0 bytes each)
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);
char* fn_8021467C(void*, int);           // camera mode object by id

}

// Script (object): clear flag 0x02000000 (+0x10).
extern "C" void fn_8002BA50(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    F(unsigned, o, 0x10) &= ~0x2000000;
}
