#include "port/types.h"
extern "C" {
extern char lbl_8037A640[], lbl_8037A648[], lbl_8037A650[], lbl_8037A654[], lbl_8037A660[], lbl_8037A668[];
extern char lbl_803D52A8[];              // unit label buffer
int fn_801C6F24(void*, void*);           // converters
int fn_801C6AE0(void*, void*);
int fn_801C6F28(void*, void*);
int fn_801C6F40(void*, void*);
int fn_801C6F58(void*, void*);
int VarRealUnit__Create(void*, const char*, const char*, void*, const char*, void*, void*, int, int, int);
int VarRealUnit__CreateScaled(void*, const char*, const char*, void*, const char*, void*, void*, int, int, int, int);
int sprintf(char*, const char*, ...);   // sprintf
}
typedef int (*Conv)(void*, void*);
extern "C" const float lbl_8037A65C[];   // pi / 180
// Register a float variable with a unit kind (0, 1: plain; 2, 3: angles in degrees).
extern "C" int fn_801C29D8(void* o, const char* e, const char* v, void* p, int kind, int a, int b, int c)
{
    float k2;
    float k3;
    switch (kind) {
    case 0:
        return VarRealUnit__Create(o, e, v, p, lbl_8037A640, (void*)fn_801C6F24, (void*)fn_801C6F24, a, b, c);
    case 1:
        return VarRealUnit__Create(o, e, v, p, lbl_8037A648, (void*)fn_801C6AE0, (void*)fn_801C6AE0, a, b, c);
    case 2:
        k2 = lbl_8037A65C[0];
        return VarRealUnit__CreateScaled(o, e, v, p, lbl_8037A650, (void*)fn_801C6F28, (void*)fn_801C6F40, *(S32*)&k2, a, b, c);
    case 3:
        k3 = lbl_8037A65C[0];
        return VarRealUnit__CreateScaled(o, e, v, p, lbl_8037A654, (void*)fn_801C6F58, (void*)fn_801C6F58, *(S32*)&k3, a, b, c);
    }
    return 0;
}
