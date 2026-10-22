#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404EDC;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_802AB73C(void*, void*, S32*);
struct LevelInfo { char pad[0x8]; GP(const char) name; char pad2[0x14]; U32 flags; char pad3[0x10]; };
extern LevelInfo lbl_80399440[];

void fn_801BBA44(void*);
void fn_801C0BFC(char*, Vec3f*, int);
}

// Script (name, x, y, z): fn_801C0BFC(name, (x, y, z), 0). Note: the original frees an owned
// name before passing it on.
extern "C" void fn_80021788(char* a, void* b) {
    int own;
    char* name = fn_802AB73C(a, b, &own);
    float x = fn_802AB6B8(a, b);
    float y = fn_802AB6B8(a, b);
    float z = fn_802AB6B8(a, b);
    Vec3f p(x, y, z);
    if (own && name) delete[] name;
    fn_801C0BFC(name, &p, 0);
}
