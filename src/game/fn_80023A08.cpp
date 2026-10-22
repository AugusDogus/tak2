#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);
void* fn_801BB8D8(int);                 // new

}

// Script (object): 1 if there is no object or its flag +0x5e0 is set.
extern "C" void fn_80023A08(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 1);
    if (o) {
        if (F(int, o, 0x5e0)) fn_802AB564(a, b, 1);
        else fn_802AB564(a, b, 0);
    } else {
        fn_802AB564(a, b, 1);
    }
}
