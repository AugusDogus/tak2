#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
#define VTHIS(o, vo, d) ((char*)(o) + F(S16, F(GP(char), o, vo), d))
#define VFN(R, args, o, vo, d) PORT_FNAT(R, args, F(GP(char), o, vo), (d) + 4)
extern "C" {
extern GP(char) lbl_80405750;
extern S32 lbl_803C5CAC[];
extern const F32 lbl_8037C8BC[];
extern const F32 lbl_8037C8C0[];
extern const F32 lbl_8037C8C4[];
extern const F32 lbl_8037C8C8[];
extern const F32 lbl_8037C8CC[];
extern F32 lbl_80405908;
extern float fn_802AB6B8(void*, void*);
extern void fn_802AB5A4(void*, void*, float);
extern void fn_80004020(void*, int);
extern S32 lbl_80405BBC, lbl_80405BC8, lbl_80405BEC, lbl_80405BF4, lbl_80406FC4;
extern S32 lbl_80406FD4, lbl_80406FBC, lbl_80406FD0, lbl_80406FAC, lbl_80406FD8, lbl_80406FC0, lbl_80406FCC;
extern char lbl_80344E68[], lbl_80384B20[], lbl_80344E50[];
void fn_8021D378(void*, void*, void*, void*);  // in a4=36

}
static inline void Release(char* n)
{
    if (n) {
        if (F(GP(char), n, 0)) {
            VFN(void, (char*, int), n, 0x10, 8)(VTHIS(n, 0x10, 8), 2);
            char* l = F(GP(char), n, 0);
            if (F(S32, n, 0xc) == F(S32, l, 0xc)) {
                F(S32, l, 0x10) = F(S32, n, 4);
                int p = F(S32, n, 4);
                if (p == -1)
                    F(S32, l, 0xc) = 0;
                else {
                    char* t = F(GP(char), l, 0) + p;
                    int h = F(S32, t, 0xc);
                    F(S32, l, 0xc) = h;
                    F(S32, t, 8) = h;
                }
            } else {
                char* t = F(GP(char), l, 0) + F(S32, n, 8);
                F(S32, t, 4) = F(S32, n, 4);
                if (F(S32, n, 4) != -1)
                    F(S32, F(GP(char), l, 0) + F(S32, n, 4), 8) = F(S32, n, 8);
            }
        } else
            VFN(void, (char*, int), n, 0x10, 8)(VTHIS(n, 0x10, 8), 3);
    }
}
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGFILL=1 PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_RETFSEQ=fn_802AB6B8=0x3f800000/0x40000000/0xc0400000 PPC_AFTER=fn_8021D378:a2+0x14=0;fn_8021D378:a4+0x94=0x41200000 PPC_POKE=0x920000c8=1,0x80405750=0x92200000,0x92200004=0x92400000,0x9220000c=0x1000,0x92200034=0x92300000,0x9230000c=0x0,0x92300010=0xffffffff
// ppcdiff-run: PPC_ARGFILL=1 PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_RETFSEQ=fn_802AB6B8=0x3f800000/0x40000000/0xc0400000 PPC_AFTER=fn_8021D378:a2+0x14=0;fn_8021D378:a4+0x94=0x41200000 PPC_POKE=0x920000c8=1,0x80405750=0x92200000,0x92200004=0x92400000,0x9220000c=0x1000,0x92200034=0x92300000,0x9230000c=0x18,0x92300010=0x0
// ppcdiff-run: PPC_ARGFILL=1 PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_RETFSEQ=fn_802AB6B8=0x3f800000/0x40000000/0xc0400000 PPC_AFTER=fn_8021D378:a2+0x14=0;fn_8021D378:a4+0x94=0x41200000 PPC_POKE=0x920000c8=1,0x80405750=0x92200000,0x92200004=0x92400000,0x9220000c=0x10,0x92200034=0x92300000,0x9230000c=0x0,0x92300010=0xffffffff
// ppcdiff-run: PPC_ARGFILL=1 PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_RETFSEQ=fn_802AB6B8=0x3f800000/0x40000000/0xc0400000 PPC_AFTER=fn_8021D378:a2+0x14=0;fn_8021D378:a4+0x94=0x41200000 PPC_POKE=0x920000c8=1,0x80405750=0x92200000,0x92200004=0x92400000,0x9220000c=0x1000,0x92200034=0x92300000,0x9230000c=0x30,0x92300010=0x18
// ppcdiff-run: PPC_ARGFILL=1 PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_RETFSEQ=fn_802AB6B8=0x3f800000/0x40000000/0xc0400000 PPC_AFTER=fn_8021D378:a2+0x14=1;fn_8021D378:a4+0x94=0x41200000 PPC_POKE=0x920000c8=1,0x80405750=0x92200000,0x92200004=0x92400000,0x9220000c=0x1000,0x92200034=0x92300000,0x9230000c=0x0,0x92300010=0xffffffff
// ppcdiff-run: PPC_ARGFILL=1 PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_RETFSEQ=fn_802AB6B8=0x3f800000/0x40000000/0xc0400000 PPC_AFTER=fn_8021D378:a2+0x14=1;fn_8021D378:a4+0x94=0x41200000 PPC_POKE=0x920000c8=1,0x80405750=0x92200000,0x92200004=0x92400000,0x9220000c=0x1000,0x92200034=0x92300000,0x9230000c=0x18,0x92300010=0x0
// ppcdiff-run: PPC_ARGFILL=1 PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_RETFSEQ=fn_802AB6B8=0x3f800000/0x40000000/0xc0400000 PPC_AFTER=fn_8021D378:a2+0x14=1;fn_8021D378:a4+0x94=0x41200000 PPC_POKE=0x920000c8=1,0x80405750=0x92200000,0x92200004=0x92400000,0x9220000c=0x10,0x92200034=0x92300000,0x9230000c=0x0,0x92300010=0xffffffff
// ppcdiff-run: PPC_ARGFILL=1 PPC_SEEDSTUB=1 PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_RETFSEQ=fn_802AB6B8=0x3f800000/0x40000000/0xc0400000 PPC_AFTER=fn_8021D378:a2+0x14=1;fn_8021D378:a4+0x94=0x41200000 PPC_POKE=0x920000c8=1,0x80405750=0x92200000,0x92200004=0x92400000,0x9220000c=0x1000,0x92200034=0x92300000,0x9230000c=0x30,0x92300010=0x18
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000 PPC_POKE=0x920000c8=0
extern "C" void fn_801D68F0(char* o, void* b)
{
    float z = fn_802AB6B8(o, b);
    float y = fn_802AB6B8(o, b);
    float x = fn_802AB6B8(o, b);
    float v[3];
    v[0] = x;
    v[1] = y;
    v[2] = z;
    if (F(S32, o, 0xc8)) {
        PORT_TEMP0(S32, R[48]);
        float k = lbl_8037C8BC[0];
        int c0 = lbl_803C5CAC[0], c1 = lbl_803C5CAC[1], c2 = lbl_803C5CAC[2], c3 = lbl_803C5CAC[3];
        R[0] = c0; R[1] = c1; R[2] = c2; R[3] = c3;
        R[4] = lbl_80405BBC | lbl_80405BC8;
        R[5] = lbl_80405BF4;
        R[6] = lbl_80405BBC; R[7] = lbl_80405BBC; R[8] = lbl_80405BBC;
        R[9] = 0; R[10] = 0;
        F(GP(char), R, 0x2c) = (char*)R + 0x5c;
        F(GP(char), R, 0x30) = lbl_80384B20;
        R[13] = 1;
        F(GP(char), R, 0x38) = lbl_80344E68;
        F(GP(char), R, 0x3c) = (char*)R + 0x5c;
        R[16] = 0; R[17] = 0; R[18] = 0; R[19] = 0; R[20] = 0; R[21] = 0;
        R[22] = -1;
        R[23] = 1;
        F(F32, R, 0x60) = v[0];
        F(F32, R, 0x64) = v[1] + lbl_8037C8C8[0];
        F(F32, R, 0x68) = v[2];
        F(F32, R, 0x6c) = k;
        F(F32, R, 0x70) = lbl_8037C8C4[0];
        F(F32, R, 0x74) = k;
        int m = ((lbl_80406FBC & lbl_80406FD4) & ~lbl_80406FD0) | (lbl_80406FAC & lbl_80406FD0);
        m = m & ~lbl_80406FD8;
        F(S32, R, 0x78) = m | (lbl_80406FC4 & lbl_80406FD8);
        F(F32, R, 0x7c) = k;
        F(F32, R, 0x80) = lbl_80405908;
        F(S32, R, 0x8c) = 0;
        char* G = lbl_80405750;
        char* S = G + 4;
        char* t = F(GP(char), S, 0x30);
        int s8 = F(S32, S, 8);
        F(S32, S, 0xc) = F(S32, t, 0xc);
        int t10 = F(S32, t, 0x10);
        F(S32, S, 0x14) = s8;
        F(S32, S, 0x10) = t10;
        char* p;
        if (S) {
            int pos = F(S32, S, 0xc);
            if ((unsigned)(pos + 0x18) < F(U32, S, 0x14)) {
                p = F(GP(char), G, 4) + pos;
                F(S32, p, 4) = F(S32, S, 0x10);
                F(S32, S, 0x10) = F(S32, S, 0xc);
                F(S32, S, 0xc) = pos + 0x18;
                F(S32, p, 8) = pos + 0x18;
                F(S32, p, 0xc) = F(S32, S, 0xc);
            } else
                p = 0;
            if (p) {
                F(S32, p, 0x14) = 0;
                F(GP(char), p, 0x10) = lbl_80344E50;
                F(GP(char), p, 0) = S;
            }
        } else {
            p = (char*)operator new(0x18);
            F(GP(char), p, 0) = S;
            F(GP(char), p, 0x14) = S;
            F(GP(char), p, 0x10) = lbl_80344E50;
        }
        if (p) {
            fn_8021D378(G, p, S, R);
            if (F(S32, p, 0x14) == 0) {
                Release(p);
                p = 0;
            }
        }
        float out;
        if (p)
            out = F(F32, R, 0x94);
        else
            out = lbl_8037C8CC[0];
        v[1] = out;
        fn_80004020(R, 2);
    }
    fn_802AB5A4(o, b, v[1]);
}
