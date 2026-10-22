#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_804058E4;               // render state (+0x10 current texture, +0x20 lock)
extern char lbl_804058E8;
F32* fn_8000FBA0(F32* d, const F32* s);   // 4x4 matrix copy out a1=16 in a2=16
void fn_802BE8DC(char* p, char* mesh, int x);
void fn_802B1920(int, int);
int fn_802B1C34(int);
void fn_802B23A0(int);
void fn_802BA2C4(int);
void fn_802BA170(void);
void fn_802BA254(void);
void fn_802B973C(F32*);                // load position matrix in a1=16
void fn_802BD6CC(char*, int, char*);
void fn_8031FD50(int, int, int);         // set vertex array pointer
void fn_802BFDA8(int, int, int, int);
void fn_802BFEB4(int, int, int);
void fn_802C00C0(int, int, int);
void fn_80323820(char*, int);
}

struct M4 { F32 m[16]; };

// o = a * b for affine 4x4 matrices (translation row 3).
static inline void RowA(F32* o, const F32* a, const F32* b) {
    o[0] = a[0] * b[0] + a[1] * b[4] + a[2] * b[8];
    o[1] = a[0] * b[1] + a[1] * b[5] + a[2] * b[9];
    o[2] = a[0] * b[2] + a[1] * b[6] + a[2] * b[10];
    o[3] = 0.0f;
}
static inline void RowT(F32* o, const F32* a, const F32* b) {
    o[0] = a[0] * b[0] + a[1] * b[4] + a[2] * b[8] + b[12];
    o[1] = a[0] * b[1] + a[1] * b[5] + a[2] * b[9] + b[13];
    o[2] = a[0] * b[2] + a[1] * b[6] + a[2] * b[10] + b[14];
    o[3] = 1.0f;
}
#define MULA(o, a, b) do { RowA((o), (a), (b)); RowA((o) + 4, (a) + 4, (b)); RowA((o) + 8, (a) + 8, (b)); RowT((o) + 12, (a) + 12, (b)); } while (0)

// Draw a model instance: world matrix = a * b is loaded, the vertex arrays are set from the mesh
// (+0x2c base, +0x84 stride * n) and every material slice with a texture is drawn with its own
// matrix c[i] and state; marks the mesh as drawn (+0x88).
extern "C" void fn_802BE39C(char* o, F32* a, F32* b, F32* c, int n) {
    char* mesh = F(char*, F(char*, o, 0), 0);
    char* p = F(char*, o, 0x14);
    if (F(int, p, 4) == 0 || F(int, o, 0) == 0) return;
    if (F(int, p, 0x80) == 0) fn_802BE8DC(p, mesh, F(int, o, 0xc));
    M4 T;
    MULA(T.m, a, b);
    M4 R;
    fn_8000FBA0(R.m, T.m);
    M4 Y = R;
    M4 Z = Y;
    fn_802B1920(2, 2);
    fn_802B23A0(0);
    fn_802BA2C4(2);
    fn_802BA170();
    fn_802BA2C4(1);
    fn_802BA170();
    fn_802B973C(Z.m);
    int k = 0;
    if (fn_802B1C34(0x17) == 1 && (F(unsigned, mesh, 0) & 2)) k = 2;
    if (F(unsigned, mesh, 0) & 1) k |= 1;
    fn_802BD6CC(lbl_804058E4, k, &lbl_804058E8);
    fn_8031FD50(9, F(int, mesh, 0x2c) + n * F(int, mesh, 0x84), F(unsigned char, mesh, 0x87));
    fn_8031FD50(0xa, F(int, mesh, 0x2c) + n * F(int, mesh, 0x84) + F(int, mesh, 0x40), F(unsigned char, mesh, 0x87));
    fn_8031FD50(0xb, F(int, mesh, 0x2c) + n * F(int, mesh, 0x84) + F(int, mesh, 0x38), F(unsigned char, mesh, 0x87));
    unsigned cnt = F(int, o, 0x10);
    if (cnt == (unsigned)-1) cnt = F(unsigned, mesh, 0x34);
    F32* cm = c;
    for (unsigned i = 0; i < cnt; i++, cm += 16) {
        if (F(int, mesh, 4 + i * 4) == 0) continue;
        int hw = F(short, p, 0x50 + i * 2);
        if (hw == 0) continue;
        fn_8031FD50(0xd, F(int, mesh, 0x2c) + n * F(int, mesh, 0x84) + F(int, mesh, 0x44 + i * 4), F(unsigned char, mesh, 0x87));
        fn_802B23A0(0);
        fn_802BA2C4(2);
        fn_802B973C(cm);
        fn_802B1920(3, F(unsigned char, p, 0x78 + i));
        fn_802BFDA8(F(unsigned short, p, 0x50 + i * 2), F(unsigned char, p, 0x60 + i), F(unsigned char, p, 0x68 + i), 0);
        fn_802BFEB4(F(unsigned short, p, 0x50 + i * 2), F(unsigned char, p, 0x70 + i), 0);
        fn_802C00C0(F(unsigned short, p, 0x50 + i * 2), 0, 0);
        char* s = lbl_804058E4;
        char* tex = F(char*, p, 0x30 + i * 4);
        if (F(int, s, 0x20) == 0 && F(char*, s, 0x10) != tex) {
            fn_80323820(tex, F(int, tex, 0xb14));
            F(char*, s, 0x10) = tex;
        }
        fn_80323820(F(char*, p, 0x80), F(int, p, 0x84));
        F(int, mesh, 0x88) = 1;
    }
    fn_802B23A0(0);
    fn_802BA2C4(2);
    fn_802BA254();
    fn_802BA2C4(1);
    fn_802BA254();
}
