#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404F64;              // game globals (+0x3dc players, +0x3e4 count)
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);   // script object argument

}

struct Obj {
    char pad[0x30];
    virtual void Show_pad0();
    virtual void Show_pad1();
    virtual void Show_pad2();
    virtual void Show_pad3();
    virtual void Show_pad4();
    virtual void Show_pad5();
    virtual void Show_pad6();
    virtual void Show_pad7();
    virtual void Show_pad8();
    virtual void Show_pad9();
    virtual void Show_pad10();
    virtual void Show(int);
};

// Script (object, v): object->Show(v == 1).
extern "C" void fn_80018A04(char* a, void* b) {
    Obj* o = (Obj*)fn_801D5FBC(a, b, 0);
    if (fn_802AB650(a, b) == 1) o->Show(1);
    else o->Show(0);
}
