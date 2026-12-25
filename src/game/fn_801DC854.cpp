#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_80406F68;   // pi
float ts_PopFloat(void* o, int ch);
char* ts_PopInt(void* o, int ch);
void fn_8026DCDC(char* h, float f);
float atan2f(float x, float z);
void ts_PushFloat(void* o, int ch, float v);
}
struct Hd { char d[0x14]; VS2(a) virtual Vec3f Get(); };   // slot 2
static inline float Heading(float x, float z)
{
    float r;
    if (z == 0.0f) {
        if (x == 0.0f) r = 0.0f;
        else if (!(x <= 0.0f)) r = lbl_80406F68 * 0.5f;
        else r = -lbl_80406F68 * 0.5f;
    } else r = atan2f(x, z);
    return r;
}
static inline float Pitch(const Vec3f& v) { return Heading(-v.y, sqrtf(v.x * v.x + v.z * v.z)); }
// Applies the channel float to the handle and pushes an angle of the vector it returns: the yaw (x / z) when the flag is set, else the pitch (-y over the horizontal length).
extern "C" void Floater__GetPathHeadingOrPitchFromDistance(char* o, int ch)
{
    int flag = ts_PopInt(o, ch) != 0;
    float f = ts_PopFloat(o, ch);
    Hd* h = (Hd*)ts_PopInt(o, ch);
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
            r = atan2f(x, z);
        }
    } else {
        r = Pitch(v);
    }
    ts_PushFloat(o, ch, r);
}
