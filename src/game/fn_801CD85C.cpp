#include "port/types.h"
extern "C" { extern F32 lbl_8037B230[]; }
#include "math/vec.h"
// The smallest squared length of point p transformed by each used slot matrix (rows at +0, +0x10, +0x20, translation at +0x30).
extern "C" float fn_801CD85C(char* o, Vec3f* p)
{
    float best = lbl_8037B230[0];
    int n = PORT_F(S32, o, 0x3c);
    S32* t = (S32*)(o + 0x40);
    if (n > 0) {
        for (int i = 0; i < n; i++) {
            char* e = (char*)*t++;
            if (e == 0) continue;
            Vec3f v;
            v.x = p->x * PORT_F(F32, e, 0x00) + p->y * PORT_F(F32, e, 0x10) + p->z * PORT_F(F32, e, 0x20) + PORT_F(F32, e, 0x30);
            v.y = p->x * PORT_F(F32, e, 0x04) + p->y * PORT_F(F32, e, 0x14) + p->z * PORT_F(F32, e, 0x24) + PORT_F(F32, e, 0x34);
            v.z = p->x * PORT_F(F32, e, 0x08) + p->y * PORT_F(F32, e, 0x18) + p->z * PORT_F(F32, e, 0x28) + PORT_F(F32, e, 0x38);
            float sq = (v * v).Ref().Sum();
            if (sq > best || sq == best) continue;
            best = sq;
        }
    }
    return best;
}
