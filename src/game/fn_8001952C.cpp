#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);   // script object argument
extern char lbl_80346790[];             // "thwarkChargeEmitterHandle"
void* fn_8011515C(void*, const char*, int);
int fn_80287308(void*);
void fn_801150F4(void*, const char*, int, int);
void fn_80115318(void*, int);
}

// Script (object, v): for v == 0, restart the object's thwark charge emitter if it has one;
// then fn_80115318(object, v).
extern "C" void fn_8001952C(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    int v = fn_802AB650(a, b);
    if (!v) {
        void* e = fn_8011515C(o, lbl_80346790, 0);
        if (e) {
            fn_80287308(e);
            fn_801150F4(o, lbl_80346790, 0, 0);
        }
    }
    fn_80115318(o, v);
}
