#include "port/types.h"
extern "C" F32 lbl_80406F88;
extern "C" F32 lbl_80406F70;
extern "C" F32 lbl_803D5278[];
struct Vehicle {
    char p0[0x6ac];
    S32 f6ac;
    F32 f6b0, f6b4;
    S32 f6b8;
    F32 f6bc, f6c0;
    void SetSteer(float v, float e)
    {
        f6b8 = 1;
        if (!(v >= -lbl_80406F70)) f6bc = -lbl_80406F70;
        else if (!(v <= lbl_80406F70)) f6bc = lbl_80406F70;
        else f6bc = v;
        f6c0 = e;
    }
    void SetGas(float v, float e) { f6ac = 0; f6b0 = v; f6b4 = e; }
};
struct Ride {
    char p0[0xf0];
    GP(Vehicle) veh;
    char pf4[0x40];
    F32 f134;
    F32 f138, f13c, f140;
    char p144[0x10];
    F32 f154;
    char p158[0xc];
    F32 f164;
    char p168[0x18];
    F32 f180;
    char p184[0xc];
    F32 f190;
};
extern "C" void fn_80157B38(Ride* p, float a, float b)
{
    float v = p->f164 * lbl_80406F88 + b * (p->f134 * lbl_80406F88) + p->f190 * lbl_803D5278[0] * p->f180;
    p->veh->SetSteer(v, p->f13c);
    p->veh->SetGas(-a * p->f140, p->f154);
}
