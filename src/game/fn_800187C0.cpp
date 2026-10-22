#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404F64;              // game globals (+0x3dc players, +0x3e4 count)
char* fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);   // script object argument

}

struct Field {
    char pad[0x14];
    virtual void Eval_pad0();
    virtual void Eval_pad1();
    virtual void Eval_pad2();
    virtual float Eval(Vec3f*);
};

// Script (object, field): the field's value at the object's position.
extern "C" void fn_800187C0(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    Field* f = (Field*)fn_802AB650(a, b);
    Vec3f p = F(Vec3f, o, 0x34);
    fn_802AB5A4(a, b, f->Eval(&p));
}
