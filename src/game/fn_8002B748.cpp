#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
extern GP(char) lbl_8040572C;              // cameras (0xe0 bytes each)
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);
char* fn_8021467C(void*, int);           // camera mode object by id

extern TypeId lbl_803C5D2C[];
}
struct Blend {
    char pad[0xa0];
    virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3(); virtual void p4();
    virtual void p5(); virtual void p6(); virtual void p7(); virtual void p8(); virtual void p9();
    virtual void p10(); virtual void p11(); virtual void p12(); virtual void p13(); virtual void p14();
    virtual void SetB(float);   // +0x80
    virtual void SetA(float);   // +0x88
};

// Script (object, value, both): set a type 5D2C object's blend value (unless -1000): through its
// blender when it has one (+0x4b0; both also sets the second channel), else +0x4dc.
extern "C" void fn_8002B748(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    float v = fn_802AB6B8(a, b);
    int both = fn_802AB650(a, b);
    if ((F(unsigned, o, 0) & lbl_803C5D2C[0].mask) == lbl_803C5D2C[0].value && v != -1000.0f) {
        if (F(int, o, 0x4b0)) {
            ((Blend*)(o + 0x40c))->SetB(v);
            if (both) ((Blend*)(o + 0x40c))->SetA(v);
        } else {
            F(float, o, 0x4dc) = v;
        }
    }
}
