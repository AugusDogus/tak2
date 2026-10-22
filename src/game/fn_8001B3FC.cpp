#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
char* fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);   // script object argument
extern S32 lbl_80404E00;                // live group entries
}

struct Group { S32 n; GP(GP(char)) items; };

// Script (group): free a group made by fn_8001B2AC.
extern "C" void fn_8001B3FC(char* a, void* b) {
    Group* g = (Group*)fn_802AB650(a, b);
    if (g) {
        if (g->items) delete[] g->items;
        lbl_80404E00 -= 1 + g->n;
        delete g;
    }
}
