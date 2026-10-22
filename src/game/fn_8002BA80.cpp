#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
char* fn_801D5FBC(void*, void*, int);
char* fn_802AB73C(void*, void*, int*);

}

// Script (object): set flag 0x02000000 (+0x10).
extern "C" void fn_8002BA80(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    F(unsigned, o, 0x10) |= 0x2000000;
}
