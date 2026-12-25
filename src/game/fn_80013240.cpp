#include "port/types.h"
#include "math/vec.h"
extern "C" {
float ts_PopFloat(void*, void*);
char* ts_PopInt(void*, void*);
float CPath_GetLength(void*);
void ts_PushFloat(void*, void*, float);
}
struct Field {
    char pad[0x14];
    virtual void Eval_pad0();
    virtual void Eval_pad1();
    virtual void Eval_pad2();
    virtual float Eval(Vec3f*);
};

// Script (x, y, z, field): field's value at (x, y, z) divided by CPath_GetLength(field).
extern "C" void GetPathTNearestPoint(char* a, void* b) {
    float x = ts_PopFloat(a, b);
    float y = ts_PopFloat(a, b);
    float z = ts_PopFloat(a, b);
    Field* f = (Field*)ts_PopInt(a, b);
    Vec3f p(x, y, z);
    float v = f->Eval(&p);
    ts_PushFloat(a, b, v / CPath_GetLength(f));
}
