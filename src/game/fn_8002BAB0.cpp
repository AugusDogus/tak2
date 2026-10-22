#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
char* fn_801D5FBC(void*, void*, int);
char* fn_802AB73C(void*, void*, S32*);

extern float lbl_8034741C[], lbl_80347420[];
void fn_8008D7F0(char*, Vec3f*);
}

// Script (object): fn_8008D7F0(object, (0, k, 0)).
extern "C" void fn_8002BAB0(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    Vec3f v(lbl_8034741C[0], lbl_80347420[0], lbl_8034741C[0]);
    fn_8008D7F0(o, &v);
}
