#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);   // script object argument

}

// Script (object, on): object +0x214 = (on != 0).
extern "C" void fn_8001B1FC(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 1);
    int on = fn_802AB650(a, b);
    if (o) {
        if (!on) F(int, o, 0x214) = on;
        else F(int, o, 0x214) = 1;
    }
}
