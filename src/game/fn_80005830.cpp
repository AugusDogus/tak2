#include "port/types.h"
#include "game/alloc.h"
extern "C" {
char* fn_802AB650(void*, void*);
char* fn_802AB73C(void*, void*, S32*);
int fn_80190E70(const char*);                          // strlen
int fn_80190EDC(const char*, const char*, int);        // strncmp
void fn_802AB564(void*, void*, int);
}
// Script: result = (name of object arg0 starts with string arg1).
extern "C" void fn_80005830(void* a, void* b) {
    char* obj = fn_802AB650(a, b);
    int own;
    char* s = fn_802AB73C(a, b, &own);
    int eq = fn_80190EDC(obj + 0xc, s, fn_80190E70(s)) == 0;
    if (own && s) delete[] s;
    fn_802AB564(a, b, eq);
}
