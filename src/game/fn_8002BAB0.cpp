#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
char* ts_PopActor(void*, void*, int);
char* ts_PopString(void*, void*, S32*);

extern float lbl_8034741C[], lbl_80347420[];
void fn_8008D7F0(char*, Vec3f*);
}

// Script (object): fn_8008D7F0(object, (0, k, 0)).
extern "C" void Exploder__Explode(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    Vec3f v(lbl_8034741C[0], lbl_80347420[0], lbl_8034741C[0]);
    fn_8008D7F0(o, &v);
}
