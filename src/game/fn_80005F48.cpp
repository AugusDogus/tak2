#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" { extern float lbl_80345564[]; char* ts_PopInt(void*, void*); void fn_801E3D78(void*, int); void ts_PushInt(void*, void*, int); }
// Script: if object arg0 has no driver (+0x4b8), stop it (zero velocity). Returns the driver.
extern "C" void Level__MoverMovingToPos(void* a, void* b) {
    char* o = ts_PopInt(a, b);
    int d = F(int, o, 0x4b8);
    if (!d) {
        fn_801E3D78(o, 1);
        F(Vec3f, o, 0x64) = Vec3f(lbl_80345564[0], lbl_80345564[0], lbl_80345564[0]);
    }
    ts_PushInt(a, b, d);
}
