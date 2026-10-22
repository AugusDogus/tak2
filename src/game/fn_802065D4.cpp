#include "port/types.h"
extern "C" {
extern F32 lbl_8037DBE8[], lbl_8037DBEC[];
extern F32 lbl_80406F68;   // pi
float fn_8018C24C(float x, float z);   // atan2
void fn_80205D20(void* o, float y, float a, float b, float c);
}
// Heading from the object to the point to the object (x/z), then forwards it with the two arguments.
extern "C" void fn_802065D4(char* o, float a, float b, F32* p)
{
    float dz = p[2] - PORT_F(F32, o, 0x3c);
    float dx = p[0] - PORT_F(F32, o, 0x34);
    float yaw;
    if (dz == lbl_8037DBE8[0]) {
        if (dx == lbl_8037DBE8[0]) yaw = lbl_8037DBE8[0];
        else if (dx > lbl_8037DBE8[0]) yaw = lbl_80406F68 * lbl_8037DBEC[0];
        else yaw = -lbl_80406F68 * lbl_8037DBEC[0];
    } else {
        yaw = fn_8018C24C(dx, dz);
    }
    fn_80205D20(o, yaw, a, b, lbl_8037DBE8[0]);
}
