#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a5=0,f1=1.0
// ppcdiff-run: PPC_ARGS=a5=0,f1=0.017453292
// ppcdiff-run: PPC_ARGS=a5=0,f1=2.5
// ppcdiff-run: PPC_ARGS=a5=1,f1=1.0
// ppcdiff-run: PPC_ARGS=a5=1,f1=0.017453292
// ppcdiff-run: PPC_ARGS=a5=1,f1=2.5
#include "port/types.h"   // portified here; *(int*)&local / *(float*)&local stay plain (host-native reinterpretation of a local)
// ppcdiff-run: PPC_CMPVALS=1
extern "C" {
extern char lbl_8037A640[], lbl_8037A648[], lbl_8037A650[], lbl_8037A654[], lbl_8037A660[], lbl_8037A668[];
extern char lbl_803D52A8[];              // unit label buffer
int fn_801C6F24(void*, void*);           // converters
int fn_801C6AE0(void*, void*);
int fn_801C6F28(void*, void*);
int fn_801C6F40(void*, void*);
int fn_801C6F58(void*, void*);
int fn_801C2CD4(void*, const char*, const char*, void*, const char*, void*, void*, int, int, int);
int fn_801C2DC8(void*, const char*, const char*, void*, const char*, void*, void*, int, int, int, int);
void fn_8018E650(char*, const char*, ...);   // sprintf
}
typedef int (*Conv)(void*, void*);
extern "C" const float lbl_8037A66C[];   // 1.0
extern "C" const float lbl_8037A670[];   // pi / 180
// Register a float variable shown with a scale (1, degrees, or any other with a printed label).
extern "C" int fn_801C2AE0(void* o, const char* e, const char* v, void* p, int alt, int a, int b, int c,
                           float scale)
{
    if (scale == lbl_8037A66C[0]) {
        if (alt) return fn_801C2CD4(o, e, v, p, lbl_8037A648, (void*)fn_801C6AE0, (void*)fn_801C6AE0, a, b, c);
        return fn_801C2CD4(o, e, v, p, lbl_8037A640, (void*)fn_801C6F24, (void*)fn_801C6F24, a, b, c);
    }
    int r;
    if (scale == lbl_8037A670[0]) {
        if (alt) r = fn_801C2DC8(o, e, v, p, lbl_8037A654, (void*)fn_801C6F58, (void*)fn_801C6F58, *(int*)&scale, a, b, c);
        else r = fn_801C2DC8(o, e, v, p, lbl_8037A650, (void*)fn_801C6F28, (void*)fn_801C6F40, *(int*)&scale, a, b, c);
    } else if (!alt) {
        fn_8018E650(lbl_803D52A8, lbl_8037A668, scale);
        r = fn_801C2DC8(o, e, v, p, lbl_803D52A8, (void*)fn_801C6F28, (void*)fn_801C6F40, *(int*)&scale, a, b, c);
    } else {
        fn_8018E650(lbl_803D52A8, lbl_8037A660, scale);
        r = fn_801C2DC8(o, e, v, p, lbl_803D52A8, (void*)fn_801C6F58, (void*)fn_801C6F58, *(int*)&scale, a, b, c);
    }
    return r;
}
