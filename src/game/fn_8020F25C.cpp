#include "port/types.h"
extern "C" F32 lbl_80406F88;   // one degree
extern "C" float cosf(float);   // cosf
extern "C" float sinf(float);   // sinf
struct Quat { F32 x, y, z, w; 
  void Set(float ax, float ay, float az, float aw) { x = ax; y = ay; z = az; w = aw; } };
// Euler angles in degrees to quaternion.
extern "C" void fn_8020F25C(Quat* q, float a, float b, float c) {
    a *= 0.5f; b *= 0.5f; c *= 0.5f;
    float cx = cosf(a * lbl_80406F88);
    float cy = cosf(b * lbl_80406F88);
    float cz = cosf(c * lbl_80406F88);
    float sx = sinf(a * lbl_80406F88);
    float sy = sinf(b * lbl_80406F88);
    float sz = sinf(c * lbl_80406F88);
    float cc = cy * cz; float ss = sy * sz;
    q->x = sx * cc - cx * ss;
    q->y = cx * sy * cz + sx * cy * sz;
    q->z = cx * cy * sz - sx * sy * cz;
    q->w = cx * cc + sx * ss;
}
