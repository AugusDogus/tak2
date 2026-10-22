#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* lbl_8040572C;              // cameras (0xe0 bytes each)
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);
char* fn_802AB73C(void*, void*, int*);
char* fn_8021467C(void*, int);           // camera mode object by id

extern float lbl_803473C8[];
extern char lbl_803473AC[], lbl_803473BC[];
void fn_802AB988(void*, int, const char*, float);
void fn_80104B8C(void*, float, float);
}

// Script (object, a, b, c): store a and b as the object's script variables (when nonzero) and
// fn_80104B8C(camera 0 mode 13, a, c).
extern "C" void fn_8002AD28(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    float x = fn_802AB6B8(a, b);
    float y = fn_802AB6B8(a, b);
    float z = fn_802AB6B8(a, b);
    if (x != -1000.0f) fn_802AB988(F(void*, o, 0x80), 3, lbl_803473AC, x);
    if (y != -1000.0f) fn_802AB988(F(void*, o, 0x80), 3, lbl_803473BC, y);
    fn_80104B8C(fn_8021467C(lbl_8040572C + 0x70, 0xd), x, z);
}
