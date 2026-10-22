#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "game/array.h"
#include "math/vec.h"
// Bit-flag value type (user copy ctor => results go through stack temporaries).
struct Flags {
    U32 v;
    Flags(unsigned x) : v(x) {}
    Flags(const Flags& o) : v(o.v) {}
    Flags operator|(const Flags& o) const { return Flags(v | o.v); }
    Flags operator&(const Flags& o) const { return Flags(v & o.v); }
};
extern "C" {
extern Flags lbl_80405BF0, lbl_80405BE4;
extern char lbl_8034555C[], lbl_803D53E4[];
char* fn_802AB73C(void*, void*, S32*);
int fn_80190C20(const char*, const char*);              // strcmp
int fn_801CBF50(void*, Array<GP(char)>*, const char*, int); // find all objects by name
char* fn_80099AD4(void*, int, Vec3f*, int);              // effect constructor
void fn_8020B34C(void*);                                 // start effect
}
// Script: spawn effect 0xd at every object named arg0.
extern "C" void fn_80006AE4(void* a, void* b) {
    int own;
    char* name = fn_802AB73C(a, b, &own);
    int n = 0;
    Array<GP(char)>* objs = new Array<GP(char)>(8);
    if (name && fn_80190C20(name, lbl_8034555C)) n = fn_801CBF50(lbl_803D53E4, objs, name, 0);
    for (int i = 0; i < n; i++) {
        Vec3f pos = F(Vec3f, objs->data[i], 0x0);
        char* fx = fn_80099AD4(::operator new(0x648), 0xd, &pos, -2);
        Flags mask(0x04000012);
        F(Flags, fx, 0x37c) = (lbl_80405BF0 | lbl_80405BE4) & mask;
        fn_8020B34C(fx);
    }
    delete objs;
    if (own && name) delete[] name;
}
