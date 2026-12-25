#include "port/types.h"
extern "C" F32 lbl_80406F88;   // one degree
extern "C" float fn_8018D25C(float);   // cosf
extern "C" float fn_8018D424(float);   // sinf
struct Quat { F32 x, y, z, w; 
  void Set(float ax, float ay, float az, float aw) { x = ax; y = ay; z = az; w = aw; } };
// Euler angles in degrees to quaternion.
extern "C" void fn_8020F25C(Quat* q, float a, float b, float c) {
    a *= 0.5f; b *= 0.5f; c *= 0.5f;
    float cx = fn_8018D25C(a * lbl_80406F88);
    float cy = fn_8018D25C(b * lbl_80406F88);
    float cz = fn_8018D25C(c * lbl_80406F88);
    float sx = fn_8018D424(a * lbl_80406F88);
    float sy = fn_8018D424(b * lbl_80406F88);
    float sz = fn_8018D424(c * lbl_80406F88);
    float cc = cy * cz; float ss = sy * sz;
    q->x = sx * cc - cx * ss;
    q->y = cx * sy * cz + sx * cy * sz;
    q->z = cx * cy * sz - sx * sy * cz;
    q->w = cx * cc + sx * ss;
}
