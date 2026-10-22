#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);   // script object argument
extern char lbl_803D5340[];             // message dispatcher
void fn_801CA81C(void*, int, void*, void*, void*);
}

struct Group { S32 n; GP(GP(char)) items; };

// Script (msg, group): send msg to every object in the group.
extern "C" void fn_8001B458(char* a, void* b) {
    int msg = fn_802AB650(a, b);
    Group* g = PORT_PTR(Group, fn_802AB650(a, b));
    for (int i = 0; i < g->n; i++) {
        if (g->items[i]) fn_801CA81C(lbl_803D5340, msg, 0, 0, g->items[i]);
    }
}
