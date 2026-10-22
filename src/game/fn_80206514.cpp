// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x9200003c=0x40000000,0x92100008=0x40000000,0x92000034=0x3f800000,0x92100000=0x40400000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x9200003c=0x40000000,0x92100008=0x40000000,0x92000034=0x40400000,0x92100000=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x9200003c=0x40000000,0x92100008=0x40000000,0x92000034=0x40400000,0x92100000=0x40400000
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2
#include "port/types.h"
extern "C" {
extern F32 lbl_8037DBE0[], lbl_8037DBE4[];
extern F32 lbl_80406F68;   // pi
float fn_8018C24C(float x, float z);   // atan2
void fn_80205B5C(void* o, float y, float a, float b);
}
// Heading from the point to the point to the object (x/z), then forwards it with the two arguments.
extern "C" void fn_80206514(char* o, float a, float b, F32* p)
{
    float dz = PORT_F(F32, o, 0x3c) - p[2];
    float dx = PORT_F(F32, o, 0x34) - p[0];
    float yaw;
    if (dz == lbl_8037DBE0[0]) {
        if (dx == lbl_8037DBE0[0]) yaw = lbl_8037DBE0[0];
        else if (dx > lbl_8037DBE0[0]) yaw = lbl_80406F68 * lbl_8037DBE4[0];
        else yaw = -lbl_80406F68 * lbl_8037DBE4[0];
    } else {
        yaw = fn_8018C24C(dx, dz);
    }
    fn_80205B5C(o, yaw, a, b);
}
