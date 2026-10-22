#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_FEWVALS=2 PPC_AFTER=fn_8021D378:a2+0x14=0x91B00000;fn_8021D378:a4+0x88=0x91A00000 PPC_POKE=a1+0x20c=1,a1+0x210=1,a1+0x214=1,a1+0x2a0=0,a1+0x2ac=0,a1+0x2a4=0,a1+0x2b0=0,a1+0x2a8=0,a1+0x2b4=0,a1+0x218=1,a1+0x2b8=0,a1+0x2bc=0,a1+0x2c0=0,a1+0x224=1,a1+0x2e8=0x3f800000,a1+0x2ec=0x3f800000,a1+0x2f0=0x3f800000,a1+0x2c4=0,a1+0x2dc=0,a1+0x2c8=0,a1+0x2e0=0,a1+0x2cc=0,a1+0x2e4=0,a1+0x22c=1,a1+0x230=1,a1+0x234=1,a1+0x2f4=0x3f800000,a1+0x304=0x3f800000,a1+0x238=1,a1+0x80=0x91500000,0x9150008c=0,a1+0x300=0,a1+0x204=1,0x80405750=0x91800000,0x91800004=0x91900000,0x91800034=0x91810000,0x91800014=0x100000,0x91810010=0,0x9181000c=0,0x80406FD8=0,0x80406FC4=0,0x80406FC8=1,a1+0xb0=1,0x91A00014=0,0x91A00034=0,0x91B0001c=0,0x91B00028=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_CMPVALS=1 PPC_AFTER=fn_8021D378:a2+0x14=0x91B00000;fn_8021D378:a4+0x88=0x91A00000 PPC_POKE=a1+0x20c=1,a1+0x210=1,a1+0x214=1,a1+0x2a0=0,a1+0x2ac=0,a1+0x2a4=0,a1+0x2b0=0,a1+0x2a8=0,a1+0x2b4=0,a1+0x218=1,a1+0x2b8=0,a1+0x2bc=0,a1+0x2c0=0,a1+0x224=1,a1+0x2e8=0x3f800000,a1+0x2ec=0x3f800000,a1+0x2f0=0x3f800000,a1+0x2c4=0,a1+0x2dc=0,a1+0x2c8=0,a1+0x2e0=0,a1+0x2cc=0,a1+0x2e4=0,a1+0x22c=1,a1+0x230=1,a1+0x234=1,a1+0x2f4=0x3f800000,a1+0x304=0x3f800000,a1+0x238=1,a1+0x80=0x91500000,0x9150008c=0,a1+0x300=0,a1+0x204=1,0x80405750=0x91800000,0x91800004=0x91900000,0x91800034=0x91810000,0x91800014=0x100000,0x91810010=0,0x9181000c=0,0x80406FD8=0,0x80406FC4=0,0x80406FC8=1,a1+0xb0=3,0x91A00014=4,0x91A00034=0,0x91B0001c=0,0x91B00028=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_AFTER=fn_8021D378:a2+0x14=0x91B00000;fn_8021D378:a4+0x88=0x91A00000 PPC_POKE=a1+0x20c=1,a1+0x210=1,a1+0x214=1,a1+0x2a0=0,a1+0x2ac=0,a1+0x2a4=0,a1+0x2b0=0,a1+0x2a8=0,a1+0x2b4=0,a1+0x218=1,a1+0x2b8=0,a1+0x2bc=0,a1+0x2c0=0,a1+0x224=1,a1+0x2e8=0x3f800000,a1+0x2ec=0x3f800000,a1+0x2f0=0x3f800000,a1+0x2c4=0,a1+0x2dc=0,a1+0x2c8=0,a1+0x2e0=0,a1+0x2cc=0,a1+0x2e4=0,a1+0x22c=1,a1+0x230=1,a1+0x234=1,a1+0x2f4=0x3f800000,a1+0x304=0x3f800000,a1+0x238=1,a1+0x80=0x91500000,0x9150008c=0,a1+0x300=0,a1+0x204=1,0x80405750=0x91800000,0x91800004=0x91900000,0x91800034=0x91810000,0x91800014=0x100000,0x91810010=0,0x9181000c=0,0x80406FD8=0,0x80406FC4=0,0x80406FC8=1,a1+0xb0=1,0x91A00014=1,0x91A00034=0,0x91B0001c=0,0x91B00028=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_AFTER=fn_8021D378:a2+0x14=0x91B00000;fn_8021D378:a4+0x88=0x91A00000 PPC_POKE=a1+0x20c=1,a1+0x210=1,a1+0x214=1,a1+0x2a0=0,a1+0x2ac=0,a1+0x2a4=0,a1+0x2b0=0,a1+0x2a8=0,a1+0x2b4=0,a1+0x218=1,a1+0x2b8=0,a1+0x2bc=0,a1+0x2c0=0,a1+0x224=1,a1+0x2e8=0x3f800000,a1+0x2ec=0x3f800000,a1+0x2f0=0x3f800000,a1+0x2c4=0,a1+0x2dc=0,a1+0x2c8=0,a1+0x2e0=0,a1+0x2cc=0,a1+0x2e4=0,a1+0x22c=1,a1+0x230=1,a1+0x234=1,a1+0x2f4=0x3f800000,a1+0x304=0x3f800000,a1+0x238=1,a1+0x80=0x91500000,0x9150008c=0,a1+0x300=0,a1+0x204=1,0x80405750=0x91800000,0x91800004=0x91900000,0x91800034=0x91810000,0x91800014=0x100000,0x91810010=0,0x9181000c=0,0x80406FD8=0,0x80406FC4=0,0x80406FC8=1,a1+0xb0=3,0x91A00014=1,0x91A00034=0,0x91B0001c=0,0x91B00028=0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_AFTER=fn_8021D378:a2+0x14=0x91B00000;fn_8021D378:a4+0x88=0x91A00000 PPC_POKE=a1+0x20c=1,a1+0x210=1,a1+0x214=1,a1+0x2a0=0,a1+0x2ac=0,a1+0x2a4=0,a1+0x2b0=0,a1+0x2a8=0,a1+0x2b4=0,a1+0x218=1,a1+0x2b8=0,a1+0x2bc=0,a1+0x2c0=0,a1+0x224=1,a1+0x2e8=0x3f800000,a1+0x2ec=0x3f800000,a1+0x2f0=0x3f800000,a1+0x2c4=0,a1+0x2dc=0,a1+0x2c8=0,a1+0x2e0=0,a1+0x2cc=0,a1+0x2e4=0,a1+0x22c=1,a1+0x230=1,a1+0x234=1,a1+0x2f4=0x3f800000,a1+0x304=0x3f800000,a1+0x238=1,a1+0x80=0x91500000,0x9150008c=0,a1+0x300=0,a1+0x204=1,0x80405750=0x91800000,0x91800004=0x91900000,0x91800034=0x91810000,0x91800014=0x100000,0x91810010=0,0x9181000c=0,0x80406FD8=0,0x80406FC4=0,0x80406FC8=1,a1+0xb0=3,0x91A00014=0,0x91A00034=0,0x91B0001c=0,0x91B00028=0
// ppcdiff-run: PPC_SEEDSTUB=1  PPC_POKE=a1+0x20c=1,a1+0x210=1,a1+0x214=1,a1+0x2a0=0,a1+0x2ac=0,a1+0x2a4=0,a1+0x2b0=0,a1+0x2a8=0,a1+0x2b4=0,a1+0x218=1,a1+0x2b8=0,a1+0x2bc=0,a1+0x2c0=0,a1+0x224=1,a1+0x2e8=0x3f800000,a1+0x2ec=0x3f800000,a1+0x2f0=0x3f800000,a1+0x2c4=0,a1+0x2dc=0,a1+0x2c8=0,a1+0x2e0=0,a1+0x2cc=0,a1+0x2e4=0,a1+0x22c=1,a1+0x230=1,a1+0x234=1,a1+0x2f4=0x3f800000,a1+0x304=0x3f800000,a1+0x238=1,a1+0x80=0x91500000,0x9150008c=0,a1+0x300=0,a1+0x204=1,0x80405750=0x91800000,0x91800004=0x91900000,0x91800034=0x91810000,0x91800014=0x100000,0x91810010=0,0x9181000c=0,0x80406FD8=0,0x80406FC4=0,0x80406FC8=1,a1+0xb0=1,0x91A00014=0,0x91A00034=0,0x91B0001c=0,0x91B00028=0
// ppcdiff-run: PPC_SEEDSTUB=1  PPC_POKE=a1+0x20c=1,a1+0x210=1,a1+0x214=1,a1+0x2a0=0,a1+0x2ac=0,a1+0x2a4=0,a1+0x2b0=0,a1+0x2a8=0,a1+0x2b4=0,a1+0x218=1,a1+0x2b8=0,a1+0x2bc=0,a1+0x2c0=0,a1+0x224=1,a1+0x2e8=0x3f800000,a1+0x2ec=0x3f800000,a1+0x2f0=0x3f800000,a1+0x2c4=0,a1+0x2dc=0,a1+0x2c8=0,a1+0x2e0=0,a1+0x2cc=0,a1+0x2e4=0,a1+0x22c=1,a1+0x230=1,a1+0x234=1,a1+0x2f4=0x3f800000,a1+0x304=0x3f800000,a1+0x238=1,a1+0x80=0x91500000,0x9150008c=0,a1+0x300=0,a1+0x204=1,0x80405750=0x91800000,0x91800004=0x91900000,0x91800034=0x91810000,0x91800014=0x100000,0x91810010=0,0x9181000c=0,0x80406FD8=0,0x80406FC4=0,0x80406FC8=1,a1+0xb0=3,0x91A00014=0,0x91A00034=0,0x91B0001c=0,0x91B00028=0
#include "game/vtab.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct L { GP(char) base; char pad[8]; S32 head; S32 tail; };
struct NB { char pad[0x10]; virtual void D(int); };
struct N : NB { };
extern "C" {
extern GP(char) lbl_80405750;
extern S32 lbl_803C5CAC[];
extern F32 lbl_80405908, lbl_80405900;
extern const F32 lbl_8037DCAC[];
extern const F32 lbl_8037DCB0[];
extern const F32 lbl_8037DCB4[];
extern const F32 lbl_8037DCB8[];
extern S32 lbl_803C5C6C[];
extern S32 lbl_80406FC8;
void fn_80208090(void*);
void fn_8023AF58(void*, float);   // f1 = the 0 just stored (PORT proto_asm 2026-10-06)
void fn_8023C578(void*, int);
void fn_8023C384(void*, int);
void fn_8023BFA4(void*);
struct Sl { char pad[0x18]; virtual void Q0(); virtual void Q1(int a, int b, void* o); };
extern void fn_80004020(void*, int);
extern S32 lbl_80405BBC, lbl_80405BC8, lbl_80405BEC, lbl_80405BF4, lbl_80406FC4;
extern S32 lbl_80406FD4, lbl_80406FBC, lbl_80406FD0, lbl_80406FAC, lbl_80406FD8, lbl_80406FC0, lbl_80406FCC;
extern char lbl_80344E68[], lbl_80384B20[], lbl_80344E50[];
void fn_8021D378(void*, void*, void*, void*);  // in a4=36

}
static inline void Release(char* n)
{
    if (n) {
        if (F(L*, n, 0)) {
            ((N*)n)->D(2);
            L* l = F(L*, n, 0);
            if (F(int, n, 0xc) == l->head) {
                l->tail = F(int, n, 4);
                int p = F(int, n, 4);
                if (p == -1)
                    l->head = 0;
                else {
                    char* t = l->base + p;
                    int h = F(int, t, 0xc);
                    l->head = h;
                    F(int, t, 8) = h;
                }
            } else {
                char* t = l->base + F(int, n, 8);
                F(int, t, 4) = F(int, n, 4);
                if (F(int, n, 4) != -1)
                    F(int, l->base + F(int, n, 4), 8) = F(int, n, 8);
            }
        } else
            ((N*)n)->D(3);
    }
}
static inline int Query(S32* R, int reset, GP(char)* pout)
{
    char* G = lbl_80405750;
    char* S = G + 4;
    if (reset) {
        char* t = F(char*, S, 0x30);
        int s8 = F(int, S, 8);
        F(int, S, 0xc) = F(int, t, 0xc);
        int t10 = F(int, t, 0x10);
        F(int, S, 0x14) = s8;
        F(int, S, 0x10) = t10;
    }
    char* p;
    if (S) {
        int pos = F(int, S, 0xc);
        if ((unsigned)(pos + 0x18) < F(unsigned, S, 0x14)) {
            p = F(char*, G, 4) + pos;
            F(int, p, 4) = F(int, S, 0x10);
            F(int, S, 0x10) = F(int, S, 0xc);
            F(int, S, 0xc) = pos + 0x18;
            F(int, p, 8) = pos + 0x18;
            F(int, p, 0xc) = F(int, S, 0xc);
        } else
            p = 0;
        if (p) {
            F(int, p, 0x14) = 0;
            F(char*, p, 0x10) = lbl_80344E50;
            F(char*, p, 0) = S;
        }
    } else {
        p = (char*)operator new(0x18);
        F(char*, p, 0) = S;
        F(char*, p, 0x14) = S;
        F(char*, p, 0x10) = lbl_80344E50;
    }
    int r = 0;
    if (p) {
        fn_8021D378(G, p, S, R);
        if (F(int, p, 0x14) == 0) {
            Release(p);
            p = 0;
        }
        r = p != 0;
    }
    *pout = p;
    return r;
}
static inline int Chk(char* o, float a, float b, float lim) { return 0; }
extern "C" void fn_80209BA4(char* o)
{
    if (!F(int, o, 0x250))
        return;
    if (F(int, o, 0x20c)) {
        if (__builtin_fabsf(F(float, o, 0x2a0) - F(float, o, 0x2ac)) < lbl_8037DCAC[0]) {
            F(int, o, 0x20c) = 0;
            F(float, o, 0x70) = lbl_8037DCB0[0];
        }
    }
    if (F(int, o, 0x210)) {
        if (__builtin_fabsf(F(float, o, 0x2a4) - F(float, o, 0x2b0)) < lbl_8037DCAC[0]) {
            F(int, o, 0x210) = 0;
            F(float, o, 0x74) = lbl_8037DCB0[0];
        }
    }
    if (F(int, o, 0x214)) {
        if (__builtin_fabsf(F(float, o, 0x2a8) - F(float, o, 0x2b4)) < lbl_8037DCAC[0]) {
            F(int, o, 0x214) = 0;
            F(float, o, 0x78) = lbl_8037DCB0[0];
        }
    }
    if (F(int, o, 0x218)) {
        int nz = 0;
        if (F(float, o, 0x2b8) != lbl_8037DCB0[0] || F(float, o, 0x2bc) != lbl_8037DCB0[0] || F(float, o, 0x2c0) != lbl_8037DCB0[0])
            nz = 1;
        F(int, o, 0x218) = nz;
    }
    if (F(int, o, 0x224)) {
        fn_80208090(o);
        if (F(float, o, 0x2e8) != lbl_8037DCB0[0]) {
            if (__builtin_fabsf(F(float, o, 0x2c4) - F(float, o, 0x2dc)) < lbl_8037DCAC[0]) {
                F(float, o, 0x2e8) = lbl_8037DCB0[0];
                if (F(int, o, 0x22c))
                    fn_8023AF58(o, lbl_8037DCB0[0]);
            }
        }
        if (F(float, o, 0x2ec) != lbl_8037DCB0[0]) {
            if (__builtin_fabsf(F(float, o, 0x2c8) - F(float, o, 0x2e0)) < lbl_8037DCAC[0]) {
                F(float, o, 0x2ec) = lbl_8037DCB0[0];
                if (F(int, o, 0x230))
                    fn_8023AF58(o, lbl_8037DCB0[0]);
            }
        }
        if (F(float, o, 0x2f0) != lbl_8037DCB0[0]) {
            if (__builtin_fabsf(F(float, o, 0x2cc) - F(float, o, 0x2e4)) < lbl_8037DCAC[0]) {
                F(float, o, 0x2f0) = lbl_8037DCB0[0];
                if (F(int, o, 0x234))
                    fn_8023AF58(o, lbl_8037DCB0[0]);
            }
        }
        int nz = 0;
        if (F(float, o, 0x2e8) != lbl_8037DCB0[0] || F(float, o, 0x2ec) != lbl_8037DCB0[0] || F(float, o, 0x2f0) != lbl_8037DCB0[0])
            nz = 1;
        F(int, o, 0x224) = nz;
        int nz2 = 0;
        if (F(float, o, 0x2f4) != lbl_8037DCB0[0] || F(float, o, 0x2f8) != lbl_8037DCB0[0] || F(float, o, 0x2fc) != lbl_8037DCB0[0])
            nz2 = 1;
        F(int, o, 0x228) = nz2;
    }
    if (F(float, o, 0x304) != lbl_8037DCB0[0]) {
        char* G = F(char*, o, 0x80);
        if (__builtin_fabsf(F(float, G, 0x8c) - F(float, o, 0x300)) < lbl_8037DCAC[0]) {
            F(float, o, 0x304) = lbl_8037DCB0[0];
            if (F(int, o, 0x238))
                fn_8023AF58(o, lbl_8037DCB0[0]);
        }
    }
    if (F(int, o, 0xb0) == 1 || F(int, o, 0xb0) == 3) {
        PORT_TEMP0(S32, R[48]);   // record handed to guest code; its self-pointers are guest addresses
        R[0] = lbl_803C5CAC[0]; R[1] = lbl_803C5CAC[1]; R[2] = lbl_803C5CAC[2]; R[3] = lbl_803C5CAC[3];
        R[4] = lbl_80405BBC | lbl_80405BC8;
        R[5] = lbl_80405BF4;
        R[6] = lbl_80405BBC; R[7] = lbl_80405BBC; R[8] = lbl_80405BBC;
        R[9] = 0; R[10] = 0;
        R[11] = (int)PORT_ADDR((char*)R + 0x5c);
        R[12] = (int)PORT_ADDR(lbl_80384B20);
        R[13] = 1;
        R[14] = (int)PORT_ADDR(lbl_80344E68);
        R[15] = (int)PORT_ADDR((char*)R + 0x5c);
        R[16] = 0; R[17] = 0; R[18] = 0; R[19] = 0; R[20] = 0; R[21] = 0;
        R[22] = -1;
        R[23] = 1;
        float zero = lbl_8037DCB0[0];
        F(float, R, 0x60) = F(float, o, 0x34);
        F(float, R, 0x64) = F(float, o, 0x38) + lbl_8037DCB4[0];
        F(float, R, 0x68) = F(float, o, 0x3c);
        F(float, R, 0x6c) = zero;
        F(float, R, 0x70) = lbl_8037DCB8[0];
        F(float, R, 0x74) = zero;
        int m = ((lbl_80406FBC & lbl_80406FD4) & ~lbl_80406FD0) | (lbl_80406FAC & lbl_80406FD0);
        m = m & ~lbl_80406FD8;
        m = m | (lbl_80406FC4 & lbl_80406FD8);
        F(int, R, 0x78) = m;
        F(float, R, 0x7c) = zero;
        F(float, R, 0x80) = lbl_80405908;
        F(int, R, 0x8c) = 0;
        GP(char) p;   // out-parameter of Query (a guest pointer)
        if (Query(R, 1, &p)) {
            int id;
            int k = F(int, R, 0x78) & lbl_80406FD8;
            if (k == lbl_80406FC4 || k == lbl_80406FC8) {
                char* h = F(char*, R, 0x88);
                switch (F(int, h, 0x14)) {
                case 0: {
                    char* pp = h + 0x34;
                    if (F(int, h, 0x34) == 0)
                        pp = 0;
                    id = F(unsigned short, F(char*, pp, 0), 4);
                    break;
                }
                case 1: {
                    char* found = 0;
                    for (char* o3 = F(char*, p, 0x14); o3; o3 = F(char*, o3, 0x28)) {
                        for (char* mm = F(char*, o3, 0x1c); mm; mm = F(char*, mm, 0x28)) {
                            if (F(char*, mm, 0x1c) == h) {
                                found = o3;
                                goto done;
                            }
                        }
                    }
                done:
                    char* ow = F(char*, found, 0x18);
                    if ((F(int, ow, 0) & lbl_803C5C6C[1]) == lbl_803C5C6C[0])
                        id = F(unsigned short, F(char*, h, 0x1c), 0x58);
                    else
                        id = 0xffff;
                    break;
                }
                default:
                    id = 0xffff;
                    break;
                }
            } else
                id = 0xffff;
            fn_8023C578(o, id & 0xffff);
            if (F(int, o, 0xb0) == 3)
                fn_8023C384(o, 4);
        } else {
            fn_8023C578(o, 0xffff);
        }
        fn_80004020(R, 2);
    }
    fn_8023BFA4(o);
    int idx = F(int, o, 0x204);
    if (idx >= 0)
        ((Sl*)(o + 0x194))->Q1(idx, 0, o);
}
