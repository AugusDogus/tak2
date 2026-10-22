#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92200000,a4=0 PPC_RET=fn_801BB95C=0x93000000 PPC_POKE=0x92100030=0x2,0x92100028=0x20001,0x9210002c=0x10001,0x92100018=0x92101000,0x92100004=0x92107000,0x92101000=0x92102000,0x92101004=0x92103000,0x92101008=0x92104000,0x9210100c=0x92105000,0x92101010=0x92106000,0x92101014=0x30001,0x92102004=0x2000000,0x92103000=0x10000,0x92103004=0x80010002,0x92101018=0x92102100,0x9210101c=0x92103100,0x92101020=0x92104000,0x92101024=0x92105000,0x92101028=0x92106000,0x9210102c=0x30001,0x92102104=0x2000000,0x92103100=0x10000,0x92103104=0x80010002,0x92105000=0x20003,0x9210700c=0x20001,0x92107018=0x5020000,0x92107028=0x20001,0x92107034=0x5020000,0x93000008=0x92300000,0x9300000c=0x92300100,0x92300024=0x10,0x9230002c=0x92310000,0x92300038=0x0,0x92300044=0x0,0x92300048=0x8,0x9230004c=0x10,0x92300124=0x10,0x9230012c=0x92310000,0x92300138=0x0,0x92300144=0x0,0x92300148=0x8,0x9230014c=0x10,0x9220000c=0x92400000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92200000,a4=0x5000 PPC_RET=fn_801BB95C=0x93000000 PPC_POKE=0x92100030=0x2,0x92100028=0x20001,0x9210002c=0x10001,0x92100018=0x92101000,0x92100004=0x92107000,0x92101000=0x92102000,0x92101004=0x92103000,0x92101008=0x92104000,0x9210100c=0x92105000,0x92101010=0x92106000,0x92101014=0x30001,0x92102004=0x2000000,0x92103000=0x10000,0x92103004=0x80010002,0x92101018=0x92102100,0x9210101c=0x92103100,0x92101020=0x92104000,0x92101024=0x92105000,0x92101028=0x92106000,0x9210102c=0x30001,0x92102104=0x2000000,0x92103100=0x10000,0x92103104=0x80010002,0x92105000=0x20003,0x9210700c=0x20001,0x92107018=0x5020000,0x92107028=0x20001,0x92107034=0x5020000,0x93000008=0x92300000,0x9300000c=0x92300100,0x92300024=0x10,0x9230002c=0x92310000,0x92300038=0x0,0x92300044=0x0,0x92300048=0x8,0x9230004c=0x10,0x92300124=0x10,0x9230012c=0x92310000,0x92300138=0x0,0x92300144=0x0,0x92300148=0x8,0x9230014c=0x10,0x9220000c=0x92400000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92200000,a4=0 PPC_RET=fn_801BB95C=0x93000000,fn_802B874C=1,fn_802B8728=5,fn_802B871C=9 PPC_POKE=0x92100030=0x2,0x92100028=0x20001,0x9210002c=0x10001,0x92100018=0x92101000,0x92100004=0x92107000,0x92101000=0x92102000,0x92101004=0x92103000,0x92101008=0x92104000,0x9210100c=0x92105000,0x92101010=0x92106000,0x92101014=0x30001,0x92102004=0x2000000,0x92103000=0x10000,0x92103004=0x80010002,0x92101018=0x92102100,0x9210101c=0x92103100,0x92101020=0x92104000,0x92101024=0x92105000,0x92101028=0x92106000,0x9210102c=0x30001,0x92102104=0x2000000,0x92103100=0x10000,0x92103104=0x80010002,0x92105000=0x20003,0x9210700c=0x20001,0x92107018=0x5020000,0x92107028=0x20001,0x92107034=0x5020000,0x93000008=0x92300000,0x9300000c=0x92300100,0x92300024=0x10,0x9230002c=0x92310000,0x92300038=0x0,0x92300044=0x0,0x92300048=0x8,0x9230004c=0x10,0x92300124=0x10,0x9230012c=0x92310000,0x92300138=0x0,0x92300144=0x0,0x92300148=0x8,0x9230014c=0x10,0x9220000c=0x92400000
// ppcdiff-plain: off random 16-bit counts make the vertex loops run to the step limit; the steered runs build a small model
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
void* fn_801BB95C(int);   // new[]
void fn_802C0BCC(char*);
void fn_802BD850(char*);
void fn_802C0C28(char*, int, int, S32*);   // in a4=8
void fn_802C0C7C(char*);
void fn_802C0E3C(char*);
void fn_802BD944(char*, int);
int fn_802B874C();
int fn_802B8728();
int fn_802B871C();
void fn_802BDD70(char*, int, int, int, int, int, int, int);
void fn_802BDD68(char*, char*);
void fn_802BDA0C(char*, char*, int);
int fn_802AD9D8(char*, int);
int fn_80280FA8(char*, char*, int);
void fn_8027B60C(char*, char*, int);
extern char lbl_80384488[], lbl_803D61C4[];
}
struct S8w { S32 w[8]; };

// Model instance constructor: this = (vtable, model m, owner a); builds the per-mesh vertex buffers (this+0x14) and strip objects
// (this+0x18) from the model's mesh table (m+0x18, 0x18-byte records, m[0x32] of them), the per-material entry table (this+0xc,
// 0x24 bytes each, item lists in this+0x10) and the three lookup arrays (+0x1c/+0x20/+0x24).
extern "C" char* fn_8027937C(char* self, char* m, char* a, int b, int c) {
    F(char*, self, 8) = a;
    F(char*, self, 0) = lbl_80384488;
    F(char*, self, 4) = m;
    int n = F(unsigned short, m, 0x32);
    char* p = (char*)fn_801BB95C(n * 4 + 8);
    char* arr1 = p + 8;
    F(int, arr1, -8) = n;
    {
        char* e = arr1;
        int cnt = n - 1;
        if (n != 0) do { fn_802C0BCC(e); e += 4; } while (cnt-- != 0);
    }
    F(char*, self, 0x14) = arr1;
    m = F(char*, self, 4);
    n = F(unsigned short, m, 0x32);
    p = (char*)fn_801BB95C(n * 0x1c + 8);
    char* arr2 = p + 8;
    F(int, arr2, -8) = n;
    {
        char* e = arr2;
        int cnt = n - 1;
        if (n != 0) do { fn_802BD850(e); e += 0x1c; } while (cnt-- != 0);
    }
    F(char*, self, 0x18) = arr2;
    int total = 0;
    for (unsigned k = 0; k < F(unsigned short, F(char*, self, 4), 0x32); ) {
        m = F(char*, self, 4);
        char* rec = F(char*, m, 0x18) + k * 0x18;
        char* shape = F(char*, rec, 0);
        unsigned cntv = F(unsigned short, rec, 0x14);
        unsigned ncomp = F(unsigned char, shape, 4);
        total += cntv;
        PORT_TEMP0(S8w, kinds);
        for (int j = 0; j < 8; j++) kinds.w[j] = ((unsigned)j < ncomp) ? 2 : 0;
        char* vbs = F(char*, self, 0x14) + k * 4;
        fn_802C0C28(vbs, cntv, 3, kinds.w);
        fn_802C0C7C(F(char*, self, 0x14) + k * 4);
        for (unsigned v = 0; v < cntv; ) {
            char* o = F(char*, F(char*, self, 0x14), k * 4);
            F(int, F(char*, o, 0x2c), v * F(int, o, 0x24) + F(int, o, 0x38)) = -1;
            int r6 = v * ncomp * 8;
            for (unsigned cc = 0; cc < ncomp; cc++) {
                char* o2 = F(char*, F(char*, self, 0x14), k * 4);
                char* rec2 = F(char*, F(char*, self, 4), 0x18) + k * 0x18;
                int off = F(int, o2, 0x44 + cc * 4);
                char* src = F(char*, rec2, 8) + r6;
                char* dst = F(char*, o2, 0x2c) + (v * F(int, o2, 0x24) + off);
                F(int, dst, 0) = F(int, src, 0);
                F(int, dst, 4) = F(int, src, 4);
                r6 += 8;
            }
            v++;
        }
        fn_802C0E3C(F(char*, self, 0x14) + k * 4);
        fn_802BD944(F(char*, self, 0x18) + k * 0x1c, 0);
        m = F(char*, self, 4);
        char* sub = F(char*, self, 0x18) + k * 0x1c;
        F(int, sub, 8) = F(int, m, 0x24);
        F(int, sub, 4) = F(int, m, 0x20);
        int off = 6;
        for (unsigned cc = 0; cc < ncomp; cc++) {
            char* sh = F(char*, F(char*, F(char*, self, 4), 0x18), k * 0x18);
            int v1 = F(short, sh, off);
            char* ent = sh + off;
            if (fn_802B874C() != 0) {
                int v2 = F(short, sh, off);
                if (v2 == fn_802B8728()) v1 = (short)fn_802B871C();
            }
            fn_802BDD70(F(char*, self, 0x18) + k * 0x1c, cc, v1, F(unsigned char, ent, 2), F(unsigned char, ent, 4), F(unsigned char, ent, 5), F(unsigned char, ent, 6), F(unsigned char, ent, 3));
            off += 0x28;
        }
        fn_802BDD68(F(char*, self, 0x18) + k * 0x1c, F(char*, self, 0x14) + k * 4);
        m = F(char*, self, 4);
        int prev = 0;
        for (unsigned s = 0; s < F(unsigned short, F(char*, m, 0x18) + k * 0x18, 0x16); ) {
            char* r = F(char*, m, 0x18) + k * 0x18;
            char* idx = F(char*, r, 0x10) + prev * 2;
            int end = F(unsigned short, F(char*, r, 0xc), s * 2);
            s++;
            fn_802BDA0C(F(char*, self, 0x18) + k * 0x1c, idx, (unsigned short)(end - prev));
            prev = end;
            m = F(char*, self, 4);
        }
        k++;
    }
    F(char*, self, 0x10) = (char*)fn_801BB95C(total * 8);
    m = F(char*, self, 4);
    unsigned nm = F(unsigned short, m, 0x28);
    F(char*, self, 0xc) = (char*)fn_801BB95C(nm * 0x24);
    int idx = 0;
    for (unsigned j = 0; j < F(unsigned short, F(char*, self, 4), 0x28); j++) {
        char* ent = F(char*, self, 0xc) + j * 0x24;
        F(char*, ent, 0) = F(char*, self, 0x10) + idx * 8;
        char* r3 = F(char*, F(char*, self, 4), 4) + j * 0x1c;
        idx += F(unsigned short, r3, 0xc) + F(unsigned short, r3, 0xe);
        if ((F(unsigned char, r3, 0x19) & 2) && F(unsigned char, r3, 0x18) != 0xff && F(char*, F(char*, self, 8), 0xc) != 0) {
            int t = fn_802AD9D8(F(char*, F(char*, self, 8), 0xc), F(unsigned char, r3, 0x18));
            F(int, F(char*, self, 0xc) + j * 0x24, 0x20) = t;
        } else {
            F(int, F(char*, self, 0xc) + j * 0x24, 0x20) = 0;
        }
    }
    for (int pass = 0; pass < 2; pass++) {
        for (unsigned k = 0; k < F(unsigned short, F(char*, self, 4), 0x32); ) {
            char* mm = F(char*, self, 4);
            int base = k * 0x18;
            for (unsigned v = 0; v < F(unsigned short, F(char*, mm, 0x18) + base, 0x14); v++) {
                char* r = F(char*, F(char*, self, 4), 0x18) + base;
                unsigned val = F(unsigned short, F(char*, r, 4), v * 2);
                bool hi = (val & 0x8000) != 0;
                if (hi == (pass == 1)) {
                    unsigned ix = hi ? (val & 0x7fff) : val;
                    char* tab = F(char*, self, 0xc);
                    char* e0 = F(char*, tab, ix * 0x24);
                    F(char*, e0, 0) = F(char*, self, 0x14) + k * 4;
                    e0 = F(char*, F(char*, self, 0xc), ix * 0x24);
                    F(int, e0, 4) = v;
                    e0 = F(char*, F(char*, self, 0xc), ix * 0x24);
                    F(char*, F(char*, self, 0xc), ix * 0x24) = e0 + 8;
                }
            }
            k++;
        }
    }
    for (unsigned j = 0; j < F(unsigned short, F(char*, self, 4), 0x28); j++) {
        char* r3 = F(char*, F(char*, self, 4), 4) + j * 0x1c;
        char* ent = F(char*, self, 0xc) + j * 0x24;
        F(char*, ent, 0) = F(char*, ent, 0) - (F(unsigned short, r3, 0xc) + F(unsigned short, r3, 0xe)) * 8;
    }
    m = F(char*, self, 4);
    unsigned n1 = F(unsigned short, m, 0x2a);
    char* q = 0;
    if (n1) q = (char*)fn_801BB95C(n1 * 4);
    F(char*, self, 0x1c) = q;
    unsigned n2 = F(unsigned short, F(char*, self, 4), 0x2c);
    q = 0;
    if (n2) q = (char*)fn_801BB95C(n2 * 4);
    F(char*, self, 0x20) = q;
    unsigned n3 = F(unsigned short, F(char*, self, 4), 0x2e);
    q = 0;
    if (n3) q = (char*)fn_801BB95C(n3 * 4);
    F(char*, self, 0x24) = q;
    F(unsigned char, self, 0x4c) = 3;
    F(int, self, 0x44) = fn_80280FA8(self, F(char*, self, 4) + 0x38, c);
    fn_8027B60C(self, F(char*, F(char*, self, 4), 4), 0);
    for (unsigned j = 0; j < F(unsigned short, F(char*, self, 4), 0x28); j++)
        fn_8027B60C(self, F(char*, F(char*, self, 4), 4) + j * 0x1c, 1);
    if (b != 0) F(int, self, 0x48) = b;
    else F(char*, self, 0x48) = lbl_803D61C4;
    return self;
}
