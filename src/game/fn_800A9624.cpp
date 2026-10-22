// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern char lbl_803D5340[];              // message hub
void fn_801CA6EC(void*, int, int, void*, void*);   // post a message (the third word is a value here)
}
// Reports the rope link's (s) swing value (+0x470 -> *value) and the world height of its tip (*height): the tip
// is the anchor offset (+0x424) plus the axis (+0x418) times the length (+0x460), crossed with the local axis
// +0x70, pushed along the axis by +0x468 and transformed by the link's matrix (+0x40, position +0x64). The
// height (truncated) is also posted as message 0x2013a from the link's brain (+0x194).
extern "C" void fn_800A9624(char* s, F32* value, F32* height)
{
    *value = F(F32, s, 0x470);
    F32* a = (F32*)(s + 0x418);
    F32* b = (F32*)(s + 0x424);
    F32* n = (F32*)(s + 0x70);
    F32* m = (F32*)(s + 0x40);
    float len = F(F32, s, 0x460);
    float px = b[0] + a[0] * len, py = b[1] + a[1] * len, pz = b[2] + a[2] * len;
    float cx = n[1] * pz - py * n[2];
    float cy = px * n[2] - n[0] * pz;
    float cz = n[0] * py - px * n[1];
    float k = F(F32, s, 0x468);
    float qx = cx + a[0] * k, qy = cy + a[1] * k, qz = cz + a[2] * k;
    float wy = qz * m[7] + (qx * m[1] + qy * m[4]) + F(F32, s, 0x68);
    *height = wy;
    fn_801CA6EC(lbl_803D5340, 0x2013a, (int)wy, s, s + 0x194);
}
