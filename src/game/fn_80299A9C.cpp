#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_803D6BE0[];
extern char lbl_803D6C54[];
extern F32 lbl_803D5B94[];
extern F32 lbl_803D5BC4[];
extern S32 lbl_80406030, lbl_80406034;
extern const F32 lbl_80383D44[];
extern const F32 lbl_80383D48[];
extern const F32 lbl_80383D4C[];
extern const F32 lbl_80383D50[];
extern const F32 lbl_80383D54[];
extern const F32 lbl_80383D58[];
extern char lbl_803A8EE4[];
int fn_8020CB54(int, int);
char* fn_8029ABE0(int);
int fn_8029F2E4(int, int, int, int, F32*, int, char*, int);
void fn_8029F760(int, int, int, int, void*);
void fn_802F8128(int, int, int, float);
void fn_8002E950(void*, int, float, float);
void fn_802F8F3C(int, int, int, int, void*, float, float, float, float, float, float, float);
int fn_801BC6C4(void);
}
extern "C" void fn_80299A9C(unsigned flags, S32* pa, S32* pb, int a6, int a7, int id, float f28, float f31, float f27)
{
    int a = *pa;
    int b = *pb;
    int idx = 0;
    if (id) {
        idx = 1;
        int cnt = F(int, lbl_803D6BE0, 0x70);
        if (idx < cnt && id != F(int, lbl_803D6BE0, 0x9c)) {
            char* q = lbl_803D6BE0 + 0x9c;
            do {
                idx++;
                if (idx >= cnt)
                    break;
                q += 0x28;
            } while (id != F(int, q, 0));
        }
        if (idx == F(int, lbl_803D6BE0, 0x70)) {
            if (idx == 5)
                return;
            F(int, lbl_803D6BE0 + 0x74, idx * 0x28) = id;
            F(int, lbl_803D6BE0, 0x70) = F(int, lbl_803D6BE0, 0x70) + 1;
        }
    }
    char* e = lbl_803D6C54 + idx * 0x28;
    F(unsigned, e, 4) = flags;
    if ((flags & 7) == 5) {
        F(unsigned, e, 4) = flags & ~7u;
        int r = fn_8020CB54(0, 4);
        F(unsigned, e, 4) = F(unsigned, e, 4) | r;
    }
    if (F(int, e, 0x18) == 0) {
        if (lbl_80406030 == 0) {
            float z = lbl_80383D44[0];
            float one = lbl_80383D48[0];
            F32* c = lbl_803D5B94;
            c[0] = z; c[1] = z; c[2] = z;
            c[3] = one;
            lbl_80406030 = 1;
            c[4] = z; c[5] = z;
            c[6] = one; c[7] = one; c[8] = z;
            c[9] = z; c[11] = z; c[10] = one;
        }
        F32* corners;
        char* dst = e + 0x1c;
        if (!id) {
            corners = lbl_803D5B94;
        } else {
            if (lbl_80406034 == 0)
                lbl_80406034 = 1;
            char* obj = fn_8029ABE0(id);
            F32* v = (F32*)(obj + 0x78);
            float z = lbl_80383D44[0];
            F32* c = lbl_803D5BC4;
            c[0] = v[0]; c[1] = v[1]; c[2] = z;
            c[3] = v[0] + v[2]; c[4] = v[1]; c[5] = z;
            c[6] = v[0] + v[2]; c[7] = v[1] + v[3]; c[8] = z;
            c[9] = v[0]; c[10] = v[1] + v[3]; c[11] = z;
            corners = c;
        }
        int h = fn_8029F2E4(0x12345678, 0, (unsigned short)(-0x201 - idx), a6 ? 0x800 : 0, corners, 0, lbl_803A8EE4, -1);
        F(int, e, 0x18) = h;
        fn_8029F760(h, 0, 0, 0, dst);
        if (F(int, e, 0x18) == 0)
            return;
    }
    if (flags & 0x10) {
        float f30 = lbl_80383D44[0];
        float f29 = f30;
        if (flags & 0x40)
            f30 = f28;
        else
            f29 = f28;
        fn_802F8128(0x14, 0xf, 0, f31);
        char* p = (char*)operator new(0x14);
        F(int, p, 0xc) = 0;
        fn_8002E950(p, 1, lbl_80383D4C[0], f27);
        fn_802F8F3C(0, 0, 1, 0, p, lbl_80383D50[0], lbl_80383D50[0], lbl_80383D44[0], lbl_80383D50[0], f29, lbl_80383D44[0], f30);
        p = (char*)operator new(0x14);
        F(int, p, 0xc) = 0;
        fn_8002E950(p, 1, lbl_80383D4C[0], f27);
        fn_802F8F3C(1, 0, 1, 0, p, lbl_80383D50[0], lbl_80383D50[0], lbl_80383D44[0], lbl_80383D50[0], f29, lbl_80383D44[0], f30);
    }
    if (f28 == lbl_80383D44[0])
        f28 = lbl_80383D54[0];
    F(float, e, 8) = f28;
    F(float, e, 0xc) = lbl_80383D44[0];
    if (F(unsigned, e, 4) & 0x40)
        F(float, e, 0xc) = lbl_80383D58[0];
    F(int, e, 0x10) = a;
    F(int, e, 0x14) = b;
    int t = fn_801BC6C4();
    F(int, e, 0x20) = t;
    F(unsigned, e, 4) = F(unsigned, e, 4) | 0x100;
    F(int, e, 0x24) = a7;
}
