#include "port/types.h"
extern "C" {
char* fn_801D5FBC(void*, void*, int);  // script object argument
char* fn_802AB73C(void*, void*, S32*);
int fn_802AB650(void*, void*);
void fn_8023B958(void* actor, const char* name, unsigned char* node);
void fn_8023BD50(void* actor, int node, int hidden);
}

// Script (object, node name, on): show (on == 1) or hide a node of the object.
extern "C" void fn_80010840(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    int own;
    char* name = fn_802AB73C(a, b, &own);
    int on = fn_802AB650(a, b) == 1;
    unsigned char node;
    fn_8023B958(o, name, &node);
    fn_8023BD50(o, node, !on);
    if (own && name) delete[] name;
}
