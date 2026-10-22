#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_8037C9C4[], lbl_8037C9C8[];
extern F32 lbl_80406F68;   // pi
float fn_8018C24C(float x, float z);
void fn_802AB5A4(void* o, int ch, float v);
}
struct Hd { char d[0x14]; VS2(a) virtual Vec3f Get(float t); };   // slot 2
// Pushes the heading (atan2 of x / z; +-pi/2 scaled when z is 0) of the vector the owner's sub-object handle returns for its time (+0x1c); 0 when it is zero.
extern "C" void fn_801DC794(char* o, int ch)
{
    char* s = PORT_F(char*, o, 0xc8) + 0x40c;
    Hd* h = PORT_F(Hd*, s, 4);
    Vec3f v = h->Get(PORT_F(F32, s, 0x1c));
    float k = lbl_8037C9C4[0];
    float z = v.z;
    float x = v.x;
    float r = k;
    if (z == k) {
        if (x == k) {
        } else if (x > k) {
            r = lbl_80406F68 * lbl_8037C9C8[0];
        } else {
            r = -lbl_80406F68 * lbl_8037C9C8[0];
        }
    } else {
        r = fn_8018C24C(x, z);
    }
    fn_802AB5A4(o, ch, r);
}
