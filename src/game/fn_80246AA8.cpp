// ppcdiff-plain: off random list pointers form cycles (endless walks); steered lists below
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0x85000000 PPC_RET=fn_8023DEF8=0x84000000 PPC_POKE=0x8100003c=0x82000000,0x82000000=0x83000000,0x82000010=0,0x83000000=0x89000000,0x83000014=0,0x81000024=0,0x81000030=0,0x84000000=0x86000000,0x86000174=0x3f800000,0x86000178=0x3f800000,0x8600017c=0x3f800000,0x86000180=0x3f800000,0x81000014=0x87000000,0x81000018=0x87000000,0x8100001c=0x87000000,0x81000020=0x87000000,0x87000000=0x88000000,0x87000034=0,0x87000038=0,0x8700002c=0,0x87000030=0,0x88000174=0x40400000,0x88000178=0x40400000,0x8800017c=0xc0400000,0x88000180=0x40400000,0x85000010=-1
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0x85000000 PPC_RET=fn_8023DEF8=0x84000000 PPC_POKE=0x8100003c=0x82000000,0x82000000=0x83000000,0x82000010=0,0x83000000=0x89000000,0x83000014=0,0x81000024=0,0x81000030=0,0x84000000=0x86000000,0x86000174=0x3f800000,0x86000178=0x3f800000,0x8600017c=0x3f800000,0x86000180=0x3f800000,0x81000014=0,0x81000018=0,0x85000010=0
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0x85000000 PPC_RET=fn_8023DEF8=0x84000000 PPC_POKE=0x8100003c=0x82000000,0x82000000=0x83000000,0x82000010=0,0x83000000=0x89000000,0x83000014=0,0x81000024=0,0x81000030=0,0x84000000=0x86000000,0x86000174=0x3f800000,0x86000178=0x3f800000,0x8600017c=0x3f800000,0x86000180=0x3f800000,0x81000014=0x87000000,0x81000018=0x87000000,0x8100001c=0x87000000,0x81000020=0x87000000,0x87000000=0x88000000,0x87000034=0,0x87000038=0,0x8700002c=0,0x87000030=0,0x88000174=0x40400000,0x88000178=0x40400000,0x8800017c=0x40400000,0x88000180=0x40400000,0x85000010=-1
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0x85000000 PPC_RET=fn_8023DEF8=0x84000000 PPC_POKE=0x8100003c=0x82000000,0x82000000=0x83000000,0x82000010=0,0x83000000=0x89000000,0x83000014=0,0x81000024=0,0x81000030=0,0x84000000=0x86000000,0x86000174=0x3f800000,0x86000178=0x3f800000,0x8600017c=0x3f800000,0x86000180=0x3f800000,0x81000014=0x87000000,0x81000018=0x87000000,0x8100001c=0x87000000,0x81000020=0x87000000,0x87000000=0x88000000,0x87000034=0,0x87000038=0,0x8700002c=0,0x87000030=0,0x88000174=0,0x88000178=0,0x8800017c=0,0x88000180=0,0x85000010=0
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0x85000000 PPC_RET=fn_8023DEF8=0x84000000 PPC_POKE=0x8100003c=0x82000000,0x82000000=0x83000000,0x82000010=0,0x83000000=0x89000000,0x83000014=0,0x81000024=0,0x81000030=0,0x84000000=0x86000000,0x86000174=0x3f800000,0x86000178=0x3f800000,0x8600017c=0x3f800000,0x86000180=0x3f800000,0x81000014=0x87000000,0x81000018=0x87000000,0x8100001c=0x87000000,0x81000020=0x87000000,0x87000000=0x88000000,0x87000034=0,0x87000038=0,0x8700002c=0,0x87000030=0,0x88000174=0x40400000,0x88000178=0x40400000,0x8800017c=0x40400000,0x88000180=0x40400000,0x87000034=0x87000100,0x87000038=0x87000100,0x87000100=0x88000100,0x87000134=0,0x87000138=0,0x8700012c=0x87000000,0x87000130=0x87000000,0x88000274=0,0x88000278=0,0x8800027c=0,0x88000280=0
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0x85000000 PPC_RET=fn_8023DEF8=0x84000000 PPC_POKE=0x8100003c=0x82000000,0x82000000=0x83000000,0x82000010=0,0x83000000=0x89000000,0x83000014=0,0x81000024=0,0x81000030=0,0x84000000=0x86000000,0x86000174=0x3f800000,0x86000178=0x3f800000,0x8600017c=0x3f800000,0x86000180=0x3f800000,0x83000000=0x85000000
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0x85000000 PPC_RET=fn_8023DEF8=0x84000000 PPC_POKE=0x8100003c=0x82000000,0x82000000=0x83000000,0x82000010=0,0x83000000=0x89000000,0x83000014=0,0x81000024=0,0x81000030=0,0x84000000=0x86000000,0x86000174=0x3f800000,0x86000178=0x3f800000,0x8600017c=0x3f800000,0x86000180=0x3f800000,0x81000024=0x8a000000,0x8a000000=0x85000000
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0x85000000 PPC_RET=fn_8023DEF8=0x84000000 PPC_POKE=0x8100003c=0x82000000,0x82000000=0x83000000,0x82000010=0,0x83000000=0x89000000,0x83000014=0,0x81000024=0,0x81000030=0,0x84000000=0x86000000,0x86000174=0x3f800000,0x86000178=0x3f800000,0x8600017c=0x3f800000,0x86000180=0x3f800000,0x81000030=0x8a000000,0x8a000000=0x89000000,0x8a000014=0x8a000100,0x8a000100=0x85000000
#include "port/types.h"
// ppcdiff-plain: off random list pointers form cycles (endless walks); steered lists below
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
extern const F32 lbl_803808BC[], lbl_803808C0[], lbl_803808C4[];
extern U32 lbl_80405BD0[1];
char* fn_8023DEF8(void*, void*);
void fn_80248484(void);
}
static inline int InList(char* head, char* n)
{
    for (char* q = head; q; q = F(GP(char), q, 0x14))
        if (F(GP(char), q, 0) == n)
            return 1;
    return 0;
}
typedef GFN(void, Cb, (void));
extern "C" void fn_80246AA8(char* o, char* n)
{
    for (char* p = F(GP(char), o, 0x3c); p; p = F(GP(char), p, 0x10)) {
        int found = 0;
        for (char* q = F(GP(char), p, 0); q; q = F(GP(char), q, 0x14))
            if (F(GP(char), q, 0) == n) {
                found = 1;
                break;
            }
        if (found)
            return;
    }
    if (InList(F(GP(char), o, 0x24), n))
        return;
    if (InList(F(GP(char), o, 0x30), n))
        return;
    char* E;
    int cat = 1;
    if (!(F(U32, n, 0x10) & lbl_80405BD0[0]))
        cat = 0;
    if (cat)
        E = fn_8023DEF8(o + 0x30, n);
    else
        E = fn_8023DEF8(o + 0x24, n);
    F(Cb, E, 0x4c) = fn_80248484;   // callback stored in the guest record
    F(GP(char), E, 0x50) = o;
    const F32* hf = lbl_803808BC;
    const F32* c1 = lbl_803808C0;
    const F32* c2 = lbl_803808C4;
    for (unsigned a = 0; a <= 1; ) {
        int off = a * 4;
        char* head = F(GP(char), o, 0x14 + off);
        if (!head) {
            F(GP(char), o, 0x1c + off) = E;
            F(GP(char), o, 0x14 + off) = E;
            F(S32, E, 0x34 + off) = 0;
            F(S32, E, 0x2c + off) = 0;
            a++;
            continue;
        }
        char* eo = F(GP(char), E, 0);
        char* cur = head;
        float h = hf[0];
        float lo = c1[0];
        float hi = c2[0];
        int a0 = a == 0;
        a++;
        for (;;) {
            char* oo = F(GP(char), cur, 0);
            float k0, k1, k2, k3;
            if (a0) {
                k0 = F(F32, eo, 0x174);
                k1 = F(F32, eo, 0x17c);
                k2 = F(F32, oo, 0x174);
                k3 = F(F32, oo, 0x17c);
            } else {
                k0 = F(F32, eo, 0x178);
                k1 = F(F32, eo, 0x180);
                k3 = F(F32, oo, 0x180);
                k2 = F(F32, oo, 0x178);
            }
            float s0 = (k0 + k1) * h;
            float diff = (k2 + k3) * h - s0;
            int c;
            if (!(diff <= lo))
                c = 1;
            else {
                c = 0;
                if (!(diff >= hi))
                    c = -1;
            }
            if (c > 0) {
                cur = F(GP(char), cur, 0x34 + off);
                if (cur)
                    continue;
            }
            break;
        }
        if (!cur) {
            if (F(GP(char), o, 0x14 + off) == 0) {
                F(GP(char), o, 0x1c + off) = E;
                F(GP(char), o, 0x14 + off) = E;
                F(S32, E, 0x34 + off) = 0;
                F(S32, E, 0x2c + off) = 0;
            } else {
                F(S32, E, 0x34 + off) = 0;
                F(S32, E, 0x2c + off) = F(S32, o, 0x1c + off);
                F(GP(char), F(GP(char), o, 0x1c + off), 0x34 + off) = E;
                F(GP(char), o, 0x1c + off) = E;
            }
        } else {
            char* prev = F(GP(char), cur, 0x2c + off);
            if (prev)
                F(GP(char), prev, 0x34 + off) = E;
            else
                F(GP(char), o, 0x14 + off) = E;
            F(GP(char), E, 0x2c + off) = F(GP(char), cur, 0x2c + off);
            F(GP(char), E, 0x34 + off) = cur;
            F(GP(char), cur, 0x2c + off) = E;
        }
    }
    F(GP(char), n, 0x184) = E;
}
