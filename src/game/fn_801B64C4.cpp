#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct I3 { S32 a, b, c; };
extern "C" void fn_801B64C4(char* s, I3* a, I3* b, float f) {
    F(I3, s, 0xc) = *a;
    F(I3, s, 0x18) = *b;
    F(Vec3f, s, 0x30).Set(0.0f, 0.0f, 0.0f);
    F(float, s, 0x28) = 0.0f;
    F(float, s, 0x24) = f;
    F(int, s, 0x0) = 1;
    F(int, s, 0x8) = 0;
    F(int, s, 0x4) = 0;
}
