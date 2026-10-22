#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8037A964[];              // vector format
int fn_8018E650(char*, const char*, ...);   // sprintf
}
struct Vec3 { F32 x, y, z; };
// Format the vector variable (both branches identical in the original).
extern "C" char* fn_801C58E4(char* v, char* buf)
{
    if (F(int, v, 0) & 2) return 0;
    if (F(int, v, 0x44)) {
        Vec3* t = F(Vec3*, v, 0x40);
        fn_8018E650(buf, lbl_8037A964, (double)t->x, (double)t->y, (double)t->z);   // "[%g %g %g]": doubles through ...
    } else {
        Vec3* t = F(Vec3*, v, 0x40);
        fn_8018E650(buf, lbl_8037A964, (double)t->x, (double)t->y, (double)t->z);   // "[%g %g %g]": doubles through ...
    }
    return buf;
}
