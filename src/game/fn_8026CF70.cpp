#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
extern "C" {
extern S32 lbl_804057B0;
void Profiler_Start(int g);
void Profiler_Stop(int g);
float fn_8026DCDC(void* o, float t);
int fn_8026DE20(void* o, float x);   // f1 = the previous call's float result (protoscan LEFTOVER, 2026-10-07)
}
// Position of the key at time t (the key index cached at +0x50 for the last time at +0x40).
extern "C" Vec3f SplinePath__GetTangentAtDistance(char* o, float t)
{
    Profiler_Start(lbl_804057B0);
    float k = fn_8026DCDC(o, t);
    if (PORT_F(F32, o, 0x40) != k) {
        int i = fn_8026DE20(o, k);
        PORT_F(F32, o, 0x40) = k;
        PORT_F(S32, o, 0x50) = i;
    }
    Profiler_Stop(lbl_804057B0);
    char* e = (char*)(PORT_F(S32, o, 0x50) * 0x1c);
    e += (int)PORT_F(char*, o, 0x24);
    return PORT_F(Vec3f, e, 8);
}
