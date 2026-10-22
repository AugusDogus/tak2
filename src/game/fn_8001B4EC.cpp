#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404F64;              // game globals (+0x3dc players, +0x3e4 count)
char* fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);   // script object argument

}

struct Group { S32 n; GP(GP(char)) items; };

// Script (group, object): remove the object from the group (clears its slots).
extern "C" void fn_8001B4EC(char* a, void* b) {
    Group* g = (Group*)fn_802AB650(a, b);
    char* o = fn_801D5FBC(a, b, 0);
    if (g) {
        for (int i = 0; i < g->n; i++) {
            if (g->items[i] == o) g->items[i] = 0;
        }
    }
}
