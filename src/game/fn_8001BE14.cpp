#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404F64;              // game globals
extern GP(char) lbl_80404EDC;              // globals 2
extern S32 lbl_803D5298[];
int fn_802AB650(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_802AB73C(void*, void*, S32*);
int fn_8005383C(void*, const char*);    // level index by name

}

// Script (unused name): returns 1.
extern "C" void fn_8001BE14(char* a, void* b) {
    int own = 0;
    char* name = fn_802AB73C(a, b, &own);
    fn_802AB564(a, b, 1);
    if (own && name) delete[] name;
}
