#include "port/types.h"
struct W { char d[0x60];
    virtual ~W();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual int A();
    virtual void B(int);
};
extern "C" {
extern F32 lbl_80405790;
extern F32 lbl_80381BC8[];
extern F32 lbl_80381BCC[];
void AISetDSPSampleRate(int);
}
extern "C" int SoundDriver__SetSampleRate(W* o, int rate)
{
    switch (rate) {
    default:
        return 0;
    case 0x7d00:
        lbl_80405790 = lbl_80381BC8[0];
        AISetDSPSampleRate(0);
        break;
    case 0xbb80:
        lbl_80405790 = lbl_80381BCC[0];
        AISetDSPSampleRate(1);
        break;
    }
    int v = o->A();
    *(S32*)((char*)o + 8) = v;
    o->B(v);
    return 1;
}
