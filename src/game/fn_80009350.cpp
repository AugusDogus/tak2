#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" float lbl_80345974[];
#define VEC_ONE lbl_80345974[0]
#include "math/vec.h"
extern "C" { char* fn_802AB650(void*, void*); }
// Script: store a horizontal push (unit direction caller -> object, scaled) into the object's
// latest contact record (list at +0xa0, 0x6c-byte records, vector at +0x48).
extern "C" void fn_80009350(char* a, void* b) {
    char* o = fn_802AB650(a, b);
    char* self = F(char*, a, 0xc8);
    Vec3f d = F(Vec3f, o, 0x34) - F(Vec3f, self, 0x34);
    d.Normalize();
    d = Vec3f(d.x * 100.0f, 0.0f, d.z * 100.0f);
    char* list = F(char*, F(char*, o, 0xa0), 0x0);
    char* rec = F(char*, list, 0x3c) + (F(int, list, 0x8) - 1) * 0x6c;
    F(Vec3f, rec, 0x48) = d;
}
