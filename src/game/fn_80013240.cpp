#include "port/types.h"
#include "math/vec.h"
extern "C" {
float fn_802AB6B8(void*, void*);
char* fn_802AB650(void*, void*);
float fn_8026BB1C(void*);
void fn_802AB5A4(void*, void*, float);
}
struct Field {
    char pad[0x14];
    virtual void Eval_pad0();
    virtual void Eval_pad1();
    virtual void Eval_pad2();
    virtual float Eval(Vec3f*);
};

// Script (x, y, z, field): field's value at (x, y, z) divided by fn_8026BB1C(field).
extern "C" void fn_80013240(char* a, void* b) {
    float x = fn_802AB6B8(a, b);
    float y = fn_802AB6B8(a, b);
    float z = fn_802AB6B8(a, b);
    Field* f = (Field*)fn_802AB650(a, b);
    Vec3f p(x, y, z);
    float v = f->Eval(&p);
    fn_802AB5A4(a, b, v / fn_8026BB1C(f));
}
