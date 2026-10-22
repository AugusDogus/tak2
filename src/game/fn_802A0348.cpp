#include "port/types.h"
extern "C" {
extern GP(char) lbl_803D6FAC[];
void fn_8029F1D4(void* set);   // r3 = self, untouched since entry (PORT proto_asm 2026-10-06)
char* fn_802B7F54(char*);
int fn_8029FFE4(int);
int fn_802A0024(int);
void fn_802A0274(void*, float, float, float, float, int); // out a1=8
void fn_802A00A0(void*, int); // out a1=8
int fn_8029FEEC(int);
int fn_8029F2E4(int, int, int, int, void*, void*, void*, int);
}
extern "C" int fn_802A0348(float x0, float y0, float sx, float sy, void* self, int idx, int a, int b, int col, int alpha)
{
    unsigned char bytes[16];
    char out1[0x20];
    char out2[0x20];
    int r = 0;
    fn_8029F1D4(self);
    int base = idx * 16;
    int n = *(U16*)(fn_802B7F54(lbl_803D6FAC[0]) + base + 0xe);
    do {
        n--;
        for (int i = 0; i < 4; i++) {
            bytes[i * 4] = (col >> 16) & 0xff;
            bytes[i * 4 + 1] = (col >> 8) & 0xff;
            bytes[i * 4 + 2] = col;
            bytes[i * 4 + 3] = alpha;
        }
        float px = (float)fn_8029FFE4(idx) * sx;
        float py = (float)fn_802A0024(idx);
        fn_802A0274(out1, x0 + px, py * sy + y0, sx, sy, idx);
        fn_802A00A0(out2, idx);
        int f = fn_8029FEEC(idx);
        int cur = idx;
        idx = idx + 1;
        r = fn_8029F2E4(f, a, b, 0x100, out1, out2, bytes, cur);
    } while (n >= 0);
    return r;
}
