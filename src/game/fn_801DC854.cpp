// ppcdiff-run: PPC_RET=fn_802AB650=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_SEEDSTUB=1
#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_8037C9CC[], lbl_8037C9D0[];
extern F32 lbl_80406F68;   // pi
float fn_802AB6B8(void* o, int ch);
char* fn_802AB650(void* o, int ch);
void fn_8026DCDC(char* h, float f);
float fn_8018C24C(float x, float z);
float fn_8018CF54(float x);
void fn_802AB5A4(void* o, int ch, float v);
}
struct Hd { char d[0x14]; VS2(a) virtual Vec3f Get(); };   // slot 2
// Applies the channel float to the handle and pushes an angle of the vector it returns: the yaw (x / z) when the flag is set, else the pitch (-y over the horizontal length).
extern "C" void fn_801DC854(char* o, int ch)
{
    int flag = fn_802AB650(o, ch) != 0;
    float f = fn_802AB6B8(o, ch);
    Hd* h = (Hd*)fn_802AB650(o, ch);
    fn_8026DCDC((char*)h, f);
    Vec3f v = h->Get();
    float r;
    if (flag) {
        float z = v.z;
        float x = v.x;
        float k = lbl_8037C9CC[0];
        if (z == k) {
            if (x == k) {
                r = k;
                goto done;
            }
            if (x > k) goto pos;
            goto neg;
        }
        r = fn_8018C24C(x, z);
        goto done;
    } else {
        Vec3f* pv = &v;
        float ny = -pv->y;
        float s = fn_8018CF54(v.x * v.x + pv->z * pv->z);
        float k = lbl_8037C9CC[0];
        if (s == k) {
            if (ny == k) {
                r = k;
                goto done;
            }
            if (ny <= k) goto neg;
            goto pos;
        }
        r = fn_8018C24C(ny, s);
        goto done;
    }
pos:
    r = lbl_80406F68 * lbl_8037C9D0[0];
    goto done;
neg:
    r = -lbl_80406F68 * lbl_8037C9D0[0];
done:
    fn_802AB5A4(o, ch, r);
}
