#include "port/types.h"
extern "C" const F32 lbl_80406F70;
struct Mover {
    char pad[0x6ac]; S32 x6ac; F32 x6b0, x6b4; S32 x6b8; F32 x6bc, x6c0;
    void Turn(float v, float c)
    {
        x6b8 = 1;
        if (v < -lbl_80406F70) x6bc = -lbl_80406F70;
        else if (v > lbl_80406F70) x6bc = lbl_80406F70;
        else x6bc = v;
        x6c0 = c;
    }
    void Move(float s, float a) { x6ac = 0; x6b0 = s; x6b4 = a; }
};
struct P { char p0[0xf0]; GP(Mover) q; char pf4[0x34]; F32 x128, x12c; char p130[0xc]; F32 x13c; };
extern "C" void fn_8011EFE4(P* p, float a, float b)
{
    p->q->Turn(b * lbl_80406F70, p->x128);
    p->q->Move(-a * p->x12c, p->x13c);
}
