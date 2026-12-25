// ppcdiff-run: PPC_RET=fn_802AB650=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_SEEDSTUB=1
#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_80406F68;   // pi
float fn_802AB6B8(void* o, int ch);
char* fn_802AB650(void* o, int ch);
void fn_8026DCDC(char* h, float f);
float fn_8018C24C(float x, float z);
void fn_802AB5A4(void* o, int ch, float v);
}
struct Hd { char d[0x14]; VS2(a) virtual Vec3f Get(); };   // slot 2
static inline float Heading(float x, float z)
{
    float r;
    if (z == 0.0f) {
        if (x == 0.0f) r = 0.0f;
        else if (!(x <= 0.0f)) r = lbl_80406F68 * 0.5f;
        else r = -lbl_80406F68 * 0.5f;
    } else r = fn_8018C24C(x, z);
    return r;
}
static inline float Pitch(const Vec3f& v) { return Heading(-v.y, fn_8018CF54(v.x * v.x + v.z * v.z)); }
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
        float x = v.x, z = v.z;
        if (z == 0.0f) {
            if (x == 0.0f) r = 0.0f;
            else if (!(x <= 0.0f)) r = lbl_80406F68 * 0.5f;
            else r = -lbl_80406F68 * 0.5f;
        } else {
            r = fn_8018C24C(x, z);
        }
    } else {
        r = Pitch(v);
    }
    fn_802AB5A4(o, ch, r);
}
