// ppcdiff-plain: off random start indices (o+0x44) far outside 0..4 make the copy loop write outside the 8 matrices at stack-layout-dependent addresses; steered to valid indices below
// ppcdiff-run: PPC_RET=fn_802FC418=0x81000000 PPC_POKE=a1+0x40=1,a1+0x394=0,0x81000010=0x82000000,0x82000000=0x83000000,0x83000000=0x84000000,0x83000004=0x84000100,0x83000008=0x84000200,0x82000004=3,a1+0x44=0
// ppcdiff-run: PPC_RET=fn_802FC418=0x81000000 PPC_POKE=a1+0x40=1,a1+0x394=0,0x81000010=0x82000000,0x82000000=0x83000000,0x83000000=0x84000000,0x83000004=0x84000100,0x83000008=0x84000200,0x82000004=3,a1+0x44=4
// ppcdiff-run: PPC_RET=fn_802FC418=0x81000000 PPC_POKE=a1+0x40=1,a1+0x394=0,0x81000010=0x82000000,0x82000000=0x83000000,0x83000000=0x84000000,0x83000004=0x84000100,0x83000008=0x84000200,0x82000004=2,a1+0x44=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_RET=fn_802FC418=0x81000000 PPC_POKE=a1+0x40=1,a1+0x394=0,0x81000010=0x82000000,0x82000000=0x83000000,0x83000000=0x84000000,0x83000004=0x84000100,0x83000008=0x84000200,0x82000004=0,a1+0x44=2
// ppcdiff-run: PPC_POKE=a1+0x40=-1,a1+0x394=0,a1+0x44=3
// ppcdiff-run: PPC_POKE=a1+0x394=2
#include "port/types.h"
// ppcdiff-plain: off random start indices (o+0x44) far outside 0..4 make the copy loop write outside the 8 matrices at stack-layout-dependent addresses; steered to valid indices below
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
extern const F32 lbl_8038A0F8[];
extern const F32 lbl_8038A0FC[];
extern GP(char) lbl_804060DC;
extern char lbl_803D5FB8[];
char* fn_802FC418(void*, int);
void fn_802B7F40(void*, int);
void fn_802B7F34(void*, int);
void fn_802BE8CC(void*, int);
void fn_802BE39C(void*, void*, void*, float*, int);  // in a4=128
}
extern "C" void fn_802E5F48(char* o, int unused, void* arg)
{
    int idx = F(S32, o, 0x40);
    char* ent = 0;
    int extra = 0;
    if (idx != -1) {
        ent = fn_802FC418(lbl_804060DC, idx);
        extra = F(S32, F(GP(char), ent, 0x10), 4);
    }
    if (F(U32, o, 0x394) & 2)
        return;
    fn_802B7F40(F(GP(void), o, 0x48), 0);
    char* sub = o + 0xb0;
    PORT_TEMP0(F32, M[8][16]);   // passed by address
    float one = lbl_8038A0F8[0];
    float zero = lbl_8038A0FC[0];
    for (int i = 0; i < 8; i++) {
        for (int k = 0; k < 16; k++)
            M[i][k] = zero;
        M[i][0] = one;
        M[i][5] = one;
        M[i][10] = one;
        M[i][15] = one;
    }
    if (extra) {
        int start = F(S32, o, 0x44);
        int end = start + extra;
        if (end > 5)
            end = 5;
        int j = 0;
        for (int i = start; i < end;) {
            char* lst = F(GP(char), ent, 0x10);
            int n = F(S32, lst, 4);
            if (j < 0) {
                do {
                    j += n;
                } while (j < 0);
            }
            if (j >= n) {
                do {
                    j -= n;
                } while (j >= n);
            }
            F32* src = F(GP(F32), F(GP(char), lst, 0), j * 4);
            i = i + 1;
            j = j + 1;
            for (int k = 0; k < 16; k++)
                M[i - 1][k] = src[k];
        }
        fn_802BE8CC(sub, end);
    } else {
        fn_802BE8CC(sub, F(S32, o, 0x44));
    }
    fn_802BE39C(sub, arg, lbl_803D5FB8, &M[0][0], 0);
    fn_802B7F34(F(GP(void), o, 0x48), 0);
}
