#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
void fn_80187EE8(char*, float, float, float, float, float);
void fn_80187F20(char*, int, float, float, float);
void fn_80187F40(char*, int, float, float, float);
void fn_80187FB8(char*, float, float, float);
void fn_80187E80(char*, float);
void fn_80187ED0(char*, int);
void fn_80187ED8(char*, int);
void fn_80187EE0(char*, int);
void fn_80187E24(char*);
}

struct V3 { F32 x, y, z; void Set(float a, float b, float c) { x = a; y = b; z = c; } };
struct M3 { F32 m[9]; void Identity() { m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f; m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f; m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f; } };

// ppcdiff-run: PPC_ARGS=a1=0x92000000
// Constructor of the view object (+4): its 100 trivially constructed entries, zero offset vector, identity basis, then the
// default projection / range / clip / fog settings.
extern "C" char* fn_80184254(char* o) {
    char* v = o + 4;
    { int n = 100; do { } while (--n); }
    F(S32, v, 0x48) = 0;
    ((V3*)(v + 0x4c))->Set(0.0f, 0.0f, 0.0f);
    ((M3*)(v + 0x58))->Identity();
    fn_80187EE8(v, 1.0f, 1.0f, 1.0f, 1.0f, -1.0f);
    fn_80187F20(v, 0, 1.0f, 1.0f, 0.0f);
    fn_80187F40(v, 0, 0.0f, 2.0f, 1.0f);
    fn_80187FB8(v, -1.0f, 1.0f, -1.0f);
    fn_80187E80(v, 0.0f);
    fn_80187ED0(v, 0);
    fn_80187ED8(v, 0);
    fn_80187EE0(v, 0);
    fn_80187E24(v);
    F(S32, v, 0x22c) = 0;
    return o;
}
