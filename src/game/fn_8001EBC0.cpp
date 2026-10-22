#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404F64;
char* fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
void* fn_801BB8D8(int);                 // new

}
struct Obj {
    char pad[0x14];
    virtual ~Obj();
};

// Script (object): delete the object.
extern "C" void fn_8001EBC0(char* a, void* b) {
    Obj* o = (Obj*)fn_802AB650(a, b);
    if (o) delete o;
}
