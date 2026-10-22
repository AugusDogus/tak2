#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" float lbl_8037A960[];         // 1.0
#define VEC_ONE lbl_8037A960[0]
#include "math/vec.h"
extern "C" {
extern char lbl_8037A944[];              // vector format (first form)
extern char lbl_8037A954[];              // vector format (second form)
int fn_8018E730(const char*, const char*, ...);   // sscanf
}
// Parse a vector (either format); normalized when the variable asks for it.
extern "C" int fn_801C578C(char* v, const char* s)
{
    if (F(int, v, 0) & 1) return 0;
    Vec3f p;
    if (fn_8018E730(s, lbl_8037A944, &p.x, &p.y, &p.z) != 3 &&
        fn_8018E730(s, lbl_8037A954, &p.x, &p.y, &p.z) != 3)
        return 0;
    F(Vec3f*, v, 0x40)->Set(p.x, p.y, p.z);
    if (F(int, v, 0x44)) {
        Vec3f* t = F(Vec3f*, v, 0x40);
        float l = t->Length();
        *t *= VEC_ONE / l;
    }
    return 1;
}
