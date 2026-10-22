#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* lbl_80404F64;
extern char* lbl_80404EDC;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);

}

// Script (object, check): 1 unless check is set and the object has flag 0x20000000 (+0x108).
extern "C" void fn_8002E168(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    int check = fn_802AB650(a, b) != 0;
    int r = 1;
    if (check) r = (F(unsigned, o, 0x108) & 0x20000000) == 0;
    fn_802AB564(a, b, r);
}
