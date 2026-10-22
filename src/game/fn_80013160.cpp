#include "port/types.h"
#include "math/vec.h"
extern "C" {
float fn_802AB6B8(void*, void*);
char* fn_802AB73C(void*, void*, S32*);
int fn_8026C034(void);
int fn_8026C1CC(int, const char*);
int fn_8026C52C(int, Vec3f*, int);
void fn_802AB564(void*, void*, int);
}

// Script (x, y, z, name): fn_8026C52C at (x, y, z) for the entry called name.
extern "C" void fn_80013160(char* a, void* b) {
    float x = fn_802AB6B8(a, b);
    float y = fn_802AB6B8(a, b);
    float z = fn_802AB6B8(a, b);
    int own;
    char* name = fn_802AB73C(a, b, &own);
    Vec3f p(x, y, z);
    int x0 = fn_8026C034();
    fn_802AB564(a, b, fn_8026C52C(x0, &p, fn_8026C1CC(fn_8026C034(), name)));
    if (own && name) delete[] name;
}
