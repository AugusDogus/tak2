#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_8037C9C0[];
float fn_8026BB1C(char* h);
void fn_802AB5A4(void* o, int ch, float v);
}
struct Hd { char d[0x14]; VS3(a) virtual float Eval(Vec3f* p); };   // slot 3
// Pushes the owner's handle (+0x410) value at the owner's position divided by its scale (the default when there is no handle).
extern "C" void fn_801DC4D8(char* o, int ch)
{
    char* g = PORT_F(char*, o, 0xc8);
    float v = lbl_8037C9C0[0];
    Hd* h = PORT_F(Hd*, g, 0x410);
    if (h) {
        Vec3f p = PORT_F(Vec3f, g, 0x34);
        float e = h->Eval(&p);
        v = e / fn_8026BB1C((char*)h);
    }
    fn_802AB5A4(o, ch, v);
}
