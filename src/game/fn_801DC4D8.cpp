#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_8037C9C0[];
float CPath_GetLength(char* h);
void ts_PushFloat(void* o, int ch, float v);
}
struct Hd { char d[0x14]; VS3(a) virtual float Eval(Vec3f* p); };   // slot 3
// Pushes the owner's handle (+0x410) value at the owner's position divided by its scale (the default when there is no handle).
extern "C" void Floater__GetPathNearestT(char* o, int ch)
{
    char* g = PORT_F(char*, o, 0xc8);
    float v = lbl_8037C9C0[0];
    Hd* h = PORT_F(Hd*, g, 0x410);
    if (h) {
        Vec3f p = PORT_F(Vec3f, g, 0x34);
        float e = h->Eval(&p);
        v = e / CPath_GetLength((char*)h);
    }
    ts_PushFloat(o, ch, v);
}
