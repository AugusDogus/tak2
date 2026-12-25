// ppcdiff-plain: off random start indices (o+0x44) far outside 0..4 make the copy loop write outside the 8 matrices at stack-layout-dependent addresses; steered to valid indices below
// ppcdiff-run: PPC_RET=fn_802FC418=0x81000000 PPC_POKE=a1+0x40=1,a1+0x394=0,0x81000010=0x82000000,0x82000000=0x83000000,0x83000000=0x84000000,0x83000004=0x84000100,0x83000008=0x84000200,0x82000004=3,a1+0x44=0
// ppcdiff-run: PPC_RET=fn_802FC418=0x81000000 PPC_POKE=a1+0x40=1,a1+0x394=0,0x81000010=0x82000000,0x82000000=0x83000000,0x83000000=0x84000000,0x83000004=0x84000100,0x83000008=0x84000200,0x82000004=3,a1+0x44=4
// ppcdiff-run: PPC_RET=fn_802FC418=0x81000000 PPC_POKE=a1+0x40=1,a1+0x394=0,0x81000010=0x82000000,0x82000000=0x83000000,0x83000000=0x84000000,0x83000004=0x84000100,0x83000008=0x84000200,0x82000004=2,a1+0x44=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_RET=fn_802FC418=0x81000000 PPC_POKE=a1+0x40=1,a1+0x394=0,0x81000010=0x82000000,0x82000000=0x83000000,0x83000000=0x84000000,0x83000004=0x84000100,0x83000008=0x84000200,0x82000004=0,a1+0x44=2
// ppcdiff-run: PPC_POKE=a1+0x40=-1,a1+0x394=0,a1+0x44=3
// ppcdiff-run: PPC_POKE=a1+0x394=2
#include "port/types.h"
struct M4 {
    F32 m[4][4];
    M4() {}
    M4& operator=(const M4& o)
    {
        m[0][0] = o.m[0][0]; m[0][1] = o.m[0][1]; m[0][2] = o.m[0][2]; m[0][3] = o.m[0][3];
        m[1][0] = o.m[1][0]; m[1][1] = o.m[1][1]; m[1][2] = o.m[1][2]; m[1][3] = o.m[1][3];
        m[2][0] = o.m[2][0]; m[2][1] = o.m[2][1]; m[2][2] = o.m[2][2]; m[2][3] = o.m[2][3];
        m[3][0] = o.m[3][0]; m[3][1] = o.m[3][1]; m[3][2] = o.m[3][2]; m[3][3] = o.m[3][3];
        return *this;
    }
    void SetIdentity()
    {
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
};
struct M4x8 { M4 m[8]; };
// Ring of texture matrices, one per animation frame.
struct MtxRing {
    GP(GP(M4)) items; S32 n;
    GP(M4)& operator[](int k) { return items[k]; }
    int Wrap(int k) const { int c = n; while (k < 0) k += c; while (k >= c) k -= c; return k; }
    GP(M4)& At(int k) { k = Wrap(k); return (*this)[k]; }
};
struct TexAnim { char pad[0x10]; GP(MtxRing) mats; };
struct Surface {
    char pad[0x40]; S32 anim; S32 nTex; GP(void) state; char pad4c[0xb0 - 0x4c]; S32 vb;
    char padb4[0x394 - 0xb4]; U32 flags;
};
extern "C" {
extern GP(char) lbl_804060DC;
extern char lbl_803D5FB8[];
TexAnim* fn_802FC418(void*, int);
void fn_802B7F40(void*, int);
void fn_802B7F34(void*, int);
void fn_802BE8CC(void*, int);
void fn_802BE39C(void*, void*, void*, M4*, int);  // in a4=128
}
extern "C" void fn_802E5F48(Surface* o, int unused, void* arg)
{
    TexAnim* a;
    int extra = 0;
    if (o->anim != -1) {
        a = fn_802FC418(lbl_804060DC, o->anim);
        extra = a->mats->n;
    }
    if (o->flags & 2) return;
    fn_802B7F40(o->state, 0);
    M4 spare;  // never used, but retail reserves its 64 bytes
    PORT_TEMP0(M4x8, M);
    M.m[0].SetIdentity(); M.m[1].SetIdentity(); M.m[2].SetIdentity(); M.m[3].SetIdentity();
    M.m[4].SetIdentity(); M.m[5].SetIdentity(); M.m[6].SetIdentity(); M.m[7].SetIdentity();
    if (extra) {
        int j = 0;
        int end = o->nTex + extra;
        if (end > 5) end = 5;
        for (int i = o->nTex; i < end; i++) {
            M.m[i] = *a->mats->At(j);
            j++;
        }
        fn_802BE8CC(&o->vb, end);
    } else {
        fn_802BE8CC(&o->vb, o->nTex);
    }
    fn_802BE39C(&o->vb, arg, lbl_803D5FB8, M.m, 0);
    fn_802B7F34(o->state, 0);
}
