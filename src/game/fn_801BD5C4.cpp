#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
void* memset(void*, int, unsigned); char* fn_80191044(char*, const char*, int);
void fn_80277234(void*); char* fn_80276090(void*, int); void* fn_802735E8(void*, int, int, int, int, int, int, int);
void* fn_802B85EC(void*, void*, int, int); void* fn_802776E0(void*);
}
struct Buf54 { char b[0x54]; };
struct Rec { S32 a, b, c, d; };
struct Rec6 { S32 a, b, c, d, e, f; };
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92200000,a4=1 PPC_RET=fn_80276090=0x92300000,fn_802735E8=7,fn_802B85EC=0x92500000 PPC_POKE=0x92000004=0x0,0x92000000=0x92010000,0x92100001=0x00000000,0x92010002=0x0,0x92020002=0x00020000,0x92030002=0,0x92300064=0x92400000,0x92400038=0x92410000,0x92410000=0x92420000,0x92410010=0x00050000,0x92420000=0,0x92420010=0x00070000,0x92420006=0x00030000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92200000,a4=1 PPC_RET=fn_80276090=0x92300000,fn_802735E8=7,fn_802B85EC=0x92500000 PPC_POKE=0x92000004=0x0,0x92000008=0x01000000,0x92000000=0x92010000,0x92100001=0x00000000,0x92010002=0x0,0x92020002=0x00020000,0x92030002=0,0x92300064=0x92400000,0x92400038=0x92410000,0x92410000=0x92420000,0x92410010=0x00050000,0x92420000=0,0x92420010=0x00070000,0x92420006=0x00030000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92200000,a4=1 PPC_RET=fn_80276090=0x92300000,fn_802735E8=7,fn_802B85EC=0x92500000 PPC_POKE=0x92000004=0x92010000,0x92000000=0x92010000,0x92100001=0x00000000,0x92010002=0x1020000,0x92020002=0x00020000,0x92030002=0,0x92300064=0x92400000,0x92400038=0x92410000,0x92410000=0x92420000,0x92410010=0x00050000,0x92420000=0,0x92420010=0x00070000,0x92420006=0x00030000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92200000,a4=1 PPC_RET=fn_80276090=0x92300000,fn_802735E8=0,fn_802B85EC=0x92500000 PPC_POKE=0x92000004=0x0,0x92000000=0x92010000,0x92100001=0x20000000,0x92010002=0x0,0x92020002=0x00020000,0x92030002=0,0x92300064=0x0,0x92400038=0x92410000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92200000,a4=1 PPC_RET=fn_80276090=0x92300000,fn_802735E8=5,fn_802B85EC=0x92500000 PPC_POKE=0x92000004=0x92010000,0x92000000=0x92010000,0x92100001=0x00000000,0x92010002=0x0,0x92020002=0x00020000,0x92030002=0,0x92010000=0x92030000,0x92010004=0x92020000,0x92010008=0x92040000,0x92010008=0x3f800000,0x9201000c=0x3f800000,0x92300064=0x92400000,0x92400038=0x92410000,0x92410000=0x92420000,0x92410010=0x00050000,0x92420000=0,0x92420010=0x00070000,0x92420006=0x00030000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92200000,a4=1 PPC_RET=fn_80276090=0x92300000,fn_802735E8=9,fn_802B85EC=0x92500000 PPC_POKE=0x92000004=0x92010000,0x92000000=0x92010000,0x92100001=0x00000000,0x92010002=0x0,0x92020002=0x00020000,0x92030002=0,0x92010000=0x92030000,0x92010004=0x92020000,0x92010008=0x92040000,0x92010008=0x00000000,0x9201000c=0x3f800000,0x92300064=0x92400000,0x92400038=0x92410000,0x92410000=0x92420000,0x92410010=0x00050000,0x92420000=0,0x92420010=0x00070000,0x92420006=0x00030000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92200000,a4=1 PPC_RET=fn_80276090=0x92300000,fn_802735E8=0,fn_802B85EC=0x92500000 PPC_POKE=0x92000004=0x92010000,0x92000000=0x92010000,0x92100001=0x00000000,0x92010002=0x0,0x92020002=0x00020000,0x92030002=0,0x92010000=0x92030000,0x92010004=0x92020000,0x92010008=0x92040000,0x92010008=0x00000000,0x9201000c=0x00000000,0x92300064=0x0,0x92400038=0x92410000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92200000,a4=1 PPC_RET=fn_80276090=0x92300000,fn_802735E8=0,fn_802B85EC=0x92500000 PPC_POKE=0x92000004=0x0,0x92000000=0x92010000,0x92100001=0x00000000,0x92010002=0x0,0x92020002=0x00020000,0x92030002=0,0x92300064=0x92400000,0x92400038=0x92410000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92200000,a4=1 PPC_RET=fn_80276090=0x92300000,fn_802735E8=7,fn_802B85EC=0x92500000 PPC_POKE=0x92000004=0x0,0x92000000=0x92010000,0x92100001=0x00000000,0x92010002=0x0,0x92020002=0x00020000,0x92030002=0,0x92300064=0x92400000,0x92400038=0x92410000
// Initialise an object from its definition: level-of-detail model pick, identity transform, bone/anim
// setup. Returns 1.
extern "C" int fn_801BD5C4(char* def, char* obj, char* aux, int clear) {
    int cnt;
    char* m;
    if (clear) {
        memset(obj, 0, 0xb0);
        memset(aux, 0, 0x40);
    }
    F(GP(char), obj, 0x94) = aux;
    F(S16, obj, 2) = 0;
    if (F(S32, def, 4)) {
        F(S32, obj, 0x78) = F(S32, def, 4);
        F(S16, obj, 2) = 4;
    } else {
        F(S32, obj, 0x78) = F(S32, def, 0);
    }
    const float zero = 0.0f;
    const float one = 1.0f;
    F(F32, obj, 0xac) = zero;
    F(S32, F(GP(char), obj, 0x94), 0) = 0;
    F(F32, obj, 0x8c) = one;
    if (F(U8, obj, 1) & 0x20) {
        m = 0;
    } else if (!(F(U16, obj, 2) & 4)) {
        m = F(GP(char), obj, 0x78);
    } else {
        char* M = F(GP(char), obj, 0x78);
        if (!(zero >= F(F32, M, 8))) m = F(GP(char), M, 0);
        else if (!(zero >= F(F32, M, 0xc))) m = F(GP(char), M, 4);
        else m = F(GP(char), M, 8);
    }
    if (F(U16, m, 2) & 2) F(U16, obj, 2) = F(U16, obj, 2) | 8;
    fn_80191044(F(GP(char), obj, 0x94) + 0x20, m + 0x30, 0x20);
    cnt = 2;
    fn_80277234(obj);
    F(S32, F(GP(char), obj, 0x94), 0x14) = 0;
    F(S32, F(GP(char), obj, 0x94), 0x18) = 0;
    {
        int off = 0;
        do {
            F(S32, F(GP(char), obj, 0x94) + 4, off) = 0;
            off += 4;
        } while (--cnt);
    }
    F32* mat = &F(F32, obj, 0x10);
    mat[0] = one;
    mat[0x3c / 4 + 0] = one;
    mat[0x38 / 4] = zero;
    mat[1] = zero; mat[2] = zero; mat[3] = zero; mat[4] = zero;
    mat[5] = one;
    mat[6] = zero; mat[7] = zero; mat[8] = zero; mat[9] = zero;
    mat[10] = one;
    mat[11] = zero; mat[12] = zero; mat[13] = zero;
    char* R = fn_80276090(obj, 0);
    F(Rec, obj, 0x50) = *(Rec*)(R + 4);
    F(Rec6, obj, 0x60) = *(Rec6*)(R + 0x14);
    F(S32, obj, 0x90) = cnt;
    if (F(S32, R, 0x64)) {
        unsigned r = (unsigned)fn_802735E8(R, 1, 0, 0, 0, 0, 0, 0);
        if (r) {
            char* rec = F(GP(char), R, 0x64);
            unsigned short idx = r;
            char* n = F(GP(char), rec, 0x38);
            while (n && F(U16, n, 0x10) != idx) n = F(GP(char), n, 0);
            if (n) {
                F(GP(void), obj, 0x90) = fn_802B85EC(rec, n, 0, 0x7fff);
                if (F(GP(void), obj, 0x90)) {
                    F(S16, F(GP(char), obj, 0x90), 8) = 0;
                    F(S16, F(GP(char), obj, 0x90), 0xa) = F(S16, n, 6);
                }
            }
        }
    }
    F(GP(void), obj, 0xa0) = fn_802776E0(new Buf54);
    if (F(U16, F(GP(char), obj, 0x78), 2) & 0x100) {
        F(U16, obj, 0x9a) = F(U16, obj, 0x9a) | 7;
        F(F32, obj, 0xa4) = one;
    }
    return 1;
}
