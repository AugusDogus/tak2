#include "port/types.h"
struct V3 { S32 x, y, z; };
static inline int& I(char* b, int off) { return *(S32*)(b + off); }
static inline float& Fl(char* b, int off) { return *(F32*)(b + off); }
extern "C" void WorldLighting__SetLight(char* o, unsigned i, int a, int b, V3* p, V3* q, float f1, float f2) {
    if (i <= 4) {
        int off = i * 0x28;
        I(o + 0x48, off) = a;
        I(o + 0x4c, off) = b;
        char* e = (char*)off + (int)o;
        *(V3*)(e + 0x50) = *p;
        *(V3*)(e + 0x5c) = *q;
        Fl(o + 0x68, off) = f1;
        Fl(o + 0x6c, off) = f2;
    }
}
