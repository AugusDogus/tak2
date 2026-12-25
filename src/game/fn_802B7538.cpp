#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
extern "C" {
extern S32 lbl_80406090;
float fn_8018D424(float);
float fn_8018D25C(float);
}
struct M4 {
    F32 m[16];
    void SetIdentity()
    {
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f; m[3] = 0.0f;
        m[4] = 0.0f; m[5] = 1.0f; m[6] = 0.0f; m[7] = 0.0f;
        m[8] = 0.0f; m[9] = 0.0f; m[10] = 1.0f; m[11] = 0.0f;
        m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f; m[15] = 1.0f;
    }
    void SetRotZ(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0] = c; m[1] = s; m[2] = 0.0f; m[3] = 0.0f;
        m[4] = -s; m[5] = c; m[6] = 0.0f; m[7] = 0.0f;
        m[8] = 0.0f; m[9] = 0.0f; m[10] = 1.0f; m[11] = 0.0f;
        m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f; m[15] = 1.0f;
    }
};
extern "C" M4 lbl_803DA4B4;
struct O { char pad[0x18]; F32 f18, f1c, f20; };
extern "C" M4* fn_802B7538(O* o)
{
    if (lbl_80406090 == 0) lbl_80406090 = 1;
    if (o->f20 == 0.0f) lbl_803DA4B4.SetIdentity();
    else lbl_803DA4B4.SetRotZ(o->f20);
    lbl_803DA4B4.m[12] = o->f18;
    lbl_803DA4B4.m[13] = o->f1c;
    return &lbl_803DA4B4;
}
