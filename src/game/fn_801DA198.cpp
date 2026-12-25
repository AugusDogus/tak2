#include "port/types.h"
#include "game/vtab.h"
extern "C" {
char* ts_PopActor(void* o, int ch, int stop);
extern S32 lbl_80405708;
}
struct Han { VS5(a) virtual char* Get(); };   // slot 5
// Copies the handle held by the first entry (+0x98) into the second, together with the objects its slot 5 returns; marks the second object with the global mask.
extern "C" void Simple__IgnoreActorForCollision(char* o, int ch)
{
    char* a = ts_PopActor(o, ch, 1);
    char* b = ts_PopActor(o, ch, 0);
    if (a) {
        Han* h = PORT_F(Han*, a, 0x98);
        PORT_F(Han*, b, 0x374) = h;
        if (h) {
            PORT_F(char*, b, 0x28) = h->Get();
            char* r = PORT_F(Han*, b, 0x374)->Get();
            int m = lbl_80405708;
            PORT_F(char*, b, 0x378) = r;
            if (m) PORT_F(S32, r, 0x10c) = PORT_F(S32, r, 0x10c) | m;
        } else {
            PORT_F(S32, b, 0x28) = 0;
            PORT_F(S32, b, 0x378) = 0;
        }
    } else {
        PORT_F(S32, b, 0x374) = 0;
        PORT_F(S32, b, 0x28) = 0;
        PORT_F(S32, b, 0x378) = 0;
    }
}
