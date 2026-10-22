#include "port/types.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404EDC;
char* fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);
char* fn_802AB73C(void*, void*, S32*);

}
struct Mover {
    char pad[0x14];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual float At(Vec3f p);   // vtable +0x20
};
extern "C" float fn_8026BB1C(Mover*);

// Script (object, x, y, z): object->At(p) / fn_8026BB1C(object).
extern "C" void fn_8001D5E4(char* a, void* b) {
    Mover* o = (Mover*)fn_802AB650(a, b);
    Vec3f p;
    Vec3f* pp = &p;
    pp->x = fn_802AB6B8(a, b);
    pp->y = fn_802AB6B8(a, b);
    pp->z = fn_802AB6B8(a, b);
    float t = o->At(p);
    fn_802AB5A4(a, b, t / fn_8026BB1C(o));
}
