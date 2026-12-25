#include "port/types.h"
extern "C" {
extern F32 lbl_8037C9E4[];
float ts_PopFloat(void* o, int ch);
int fn_801B6534(char* w, char* pos, F32* v, F32* u, int a, int b, float f);
void ts_PushFloat(void* o, int ch, float v);
}
struct V3 { F32 x, y, z; };
// Sets the owner's block vector (+0x64) to (0, a, 0), runs fn_801B6534 on the +0x538 sub-object with a channel vector (z first), and pushes the sub-object's result (+0x2c).
extern "C" void Mover__BallisticToTarget(char* o, int ch)
{
    V3 v;
    V3* pv = &v;
    float a = ts_PopFloat(o, ch);
    pv->z = ts_PopFloat(o, ch);
    pv->y = ts_PopFloat(o, ch);
    v.x = ts_PopFloat(o, ch);
    char* g = PORT_F(char*, o, 0xc8);
    V3* u = (V3*)(g + 0x64);
    float k = lbl_8037C9E4[0];
    u->x = k;
    u->y = a;
    u->z = k;
    char* w = g + 0x538;
    fn_801B6534(w, g + 0x34, &v.x, &u->x, 0, 0, PORT_F(F32, g, 0x534));
    ts_PushFloat(o, ch, PORT_F(F32, w, 0x2c));
}
