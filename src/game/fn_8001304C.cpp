#include "port/types.h"
extern "C" {
char* fn_802AB73C(void*, void*, S32*);
int fn_802AB650(void*, void*);
int fn_8026C034(void);
int fn_8026C1CC(int, const char*);
int fn_8026C3A4(int, const char*, int);
void fn_802AB564(void*, void*, int);
}

// Script (name1, name2, unused int): fn_8026C3A4 lookup of name1 under name2's entry. Both
// strings share one own flag, as in the original.
extern "C" void fn_8001304C(char* a, void* b) {
    int own;
    char* s1 = fn_802AB73C(a, b, &own);
    char* s2 = fn_802AB73C(a, b, &own);
    fn_802AB650(a, b);
    int x = fn_8026C034();
    int r = fn_8026C3A4(x, s1, fn_8026C1CC(fn_8026C034(), s2));
    if (own) {
        if (s1) delete[] s1;
        if (s2) delete[] s2;
    }
    fn_802AB564(a, b, r);
}
