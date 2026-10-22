#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_804058E4;
void fn_802BC868(void*);
int fn_802C0240(int);
void fn_802BC950(void*);
}
#define W(off) F(int, cur, off)
#define B8(off) F(char, cur, off)
extern "C" char* fn_802BC2C8(char* o, char* A, char* B, int C, int D)
{
    fn_802BC868(o);
    int nrec = 0, chan = 0, tcnt = 0, tcc = 0;
    char* cur = o + 0x40c;
    for (int pass = 0; pass <= 1; pass++) {
        char* src;
        int r23, r15;
        if (pass == 0) {
            src = A;
            r23 = 2;
            r15 = 4;
        } else {
            src = B;
            r23 = 0;
            r15 = 5;
        }
        int cnt = F(unsigned char, src, 4);
        char* sr = src + 6;
        int r22 = 0xa;
        int r25 = 5;
        if (cnt == 0) {
            W(4) = 0xff;
            W(0x14) = 4;
            nrec++;
            W(0) = 0xff;
            W(8) = r15;
            W(0x2c) = r22;
            W(0x50) = r25;
            W(0x5c) = 0;
            W(0x64) = r23;
            W(0xc) = 0;
            W(0x10) = 1;
            W(0x68) = 0;
            W(0x6c) = 0;
            W(0x20) = 0xf;
            W(0x24) = 0xf;
            W(0x28) = 0xf;
            W(0x30) = 0;
            W(0x34) = 0;
            W(0x38) = 0;
            B8(0x3c) = 1;
            W(0x40) = r23;
            W(0x44) = 7;
            W(0x48) = 7;
            W(0x4c) = 7;
            W(0x54) = 0;
            W(0x58) = 0;
            B8(0x60) = 1;
            cur += 0x70;
            continue;
        }
        do {
            if ((F(unsigned char, sr, 7) & 2) && C) {
                W(0xc) = chan;
                W(0x10) = 0;
                W(0x14) = 1;
            } else {
                W(0x14) = tcc + 4;
                W(0xc) = chan;
                tcc++;
                W(0x10) = 1;
            }
            int r29 = 8;
            int ret = fn_802C0240(F(unsigned short, sr, 0));
            if (ret) {
                int c0 = W(0xc), c1 = W(0x10), c2 = W(0x14), c3 = W(0x18), c4 = W(0x1c);
                W(0x2c) = r29;
                W(0x50) = r25;
                r29 = 2;
                W(4) = tcnt;
                r25 = 1;
                tcnt++;
                W(0x7c) = c0;
                W(0x80) = c1;
                W(0x84) = c2;
                W(0x88) = c3;
                W(0x8c) = c4;
                W(0) = chan;
                W(8) = r15;
                W(0x68) = 0;
                W(0x6c) = 0;
                W(0x20) = 0xf;
                W(0x24) = 0xf;
                W(0x28) = 0xf;
                W(0x30) = 0;
                W(0x34) = 0;
                W(0x38) = 0;
                B8(0x3c) = 1;
                W(0x40) = 1;
                W(0x44) = 7;
                W(0x48) = 7;
                W(0x4c) = 7;
                W(0x54) = 0;
                W(0x58) = 0;
                W(0x5c) = 0;
                B8(0x60) = 1;
                W(0x64) = 1;
                nrec++;
                cur += 0x70;
            }
            W(0) = chan;
            W(4) = tcnt;
            W(8) = r15;
            W(0x68) = 0;
            W(0x6c) = 0;
            int kind = F(unsigned char, sr, 2);
            int tail = 0;
            if (kind == 1) {
                W(0x20) = r22;
                W(0x24) = r29;
                W(0x28) = 9;
                W(0x50) = r25;
                W(0x5c) = 0;
                B8(0x60) = kind;
                W(0x2c) = 0xf;
                W(0x30) = 0;
                W(0x34) = 0;
                W(0x38) = 0;
                B8(0x3c) = 1;
                W(0x40) = r23;
                W(0x44) = 7;
                W(0x48) = 7;
                W(0x4c) = 7;
                W(0x54) = 0;
                W(0x58) = 0;
                tail = 3;
            } else if (kind == 2) {
                W(0x2c) = r29;
                W(0x5c) = 0;
                W(0x20) = 0xf;
                W(0x24) = 0xf;
                W(0x28) = 0xf;
                W(0x30) = 0;
                W(0x34) = 0;
                W(0x38) = 0;
                B8(0x3c) = 1;
                W(0x40) = r23;
                W(0x44) = 7;
                W(0x4c) = 7;
                tail = 2;
            } else if (kind == 3) {
                W(0x24) = r29;
                W(0x28) = r22;
                W(0x4c) = r25;
                W(0x5c) = 0;
                W(0x20) = 0xf;
                W(0x2c) = 0xf;
                W(0x30) = 0;
                W(0x34) = 0;
                W(0x38) = 0;
                B8(0x3c) = 1;
                W(0x40) = r23;
                W(0x44) = 7;
                W(0x48) = 4;
                W(0x50) = 7;
                tail = 1;
            } else if (kind == 4) {
                W(0x28) = 0xe;
                W(0x20) = r22;
                W(0x24) = r29;
                W(0x50) = r25;
                W(0x5c) = 0;
                W(0x68) = 0x1d;
                W(0x2c) = 0xf;
                W(0x30) = 0;
                W(0x34) = 0;
                W(0x38) = 0;
                B8(0x3c) = 1;
                W(0x40) = r23;
                W(0x44) = 7;
                W(0x48) = 7;
                W(0x4c) = 7;
                tail = 1;
            } else if (kind == 5) {
                W(0x2c) = r29;
                W(0x50) = 6;
                W(0x5c) = 0;
                W(0x20) = 0xf;
                W(0x24) = 0xf;
                W(0x28) = 0xf;
                W(0x30) = 0;
                W(0x34) = 0;
                W(0x38) = 0;
                B8(0x3c) = 1;
                W(0x40) = r23;
                W(0x6c) = 0x1d;
                W(0x44) = 7;
                W(0x48) = 7;
                W(0x4c) = 7;
                tail = 1;
            } else if (kind == 7) {
                W(0x20) = r22;
                W(0x28) = r29;
                W(0x4c) = r25;
                W(0x50) = kind;
                W(0x5c) = 0;
                W(0x24) = 0xf;
                W(0x2c) = 0xf;
                W(0x30) = 0;
                W(0x34) = 0;
                W(0x38) = 0;
                B8(0x3c) = 1;
                W(0x40) = r23;
                W(0x44) = kind;
                W(0x48) = 4;
                tail = 1;
            }
            if (tail == 3) {
                W(0x64) = r23;
            } else if (tail == 2) {
                W(0x48) = 4;
                W(0x54) = 0;
                W(0x58) = 0;
                B8(0x60) = 1;
            } else if (tail == 1) {
                W(0x54) = 0;
                W(0x58) = 0;
                B8(0x60) = 1;
            }
            nrec++;
            tcnt++;
            chan++;
            cur += 0x70;
            sr += 0x28;
            cnt--;
            if (pass == 0) {
                r22 = 4;
                r25 = 2;
            } else {
                r22 = 0;
                r25 = 0;
            }
        } while (cnt != 0);
    }
    W(0x10) = 1;
    W(0x24) = 0;
    W(4) = 0xff;
    W(8) = 4;
    nrec += 2;
    W(0x14) = 4;
    W(0x20) = 4;
    W(0x28) = 1;
    W(0x30) = 0;
    W(0x34) = 0;
    W(0x38) = 0;
    B8(0x3c) = 1;
    W(0x40) = 0;
    W(0x54) = 0;
    W(0x58) = 0;
    W(0x5c) = 0;
    B8(0x60) = 1;
    W(0x64) = 0;
    W(0) = 0xff;
    W(0xc) = chan;
    W(0x2c) = 0xf;
    W(0x44) = 7;
    W(0x48) = 7;
    W(0x4c) = 7;
    W(0x50) = 2;
    cur += 0x70;
    W(0) = 0xff;
    W(0x10) = 1;
    W(0x68) = 0;
    W(4) = 0xff;
    W(0x14) = 4;
    W(8) = 4;
    W(0x20) = 0xf;
    W(0x24) = 0xf;
    W(0xc) = chan;
    W(0x28) = 0xf;
    B8(0x60) = 1;
    B8(0x3c) = 1;
    W(0x64) = 0;
    W(0x6c) = 0x1c;
    W(0x4c) = 6;
    W(0x50) = 7;
    W(0x2c) = 0;
    W(0x30) = 0;
    W(0x34) = 0;
    W(0x38) = 0;
    W(0x40) = 0;
    W(0x44) = 7;
    W(0x48) = 0;
    W(0x54) = 0;
    W(0x58) = 0;
    W(0x5c) = 0;
    F(char, o, 0x408) = nrec;
    F(char, o, 0x409) = chan;
    F(char, o, 0x40a) = 2;
    F(int, o, 0xb0c) = F(int, lbl_804058E4, 0x34);
    F(int, o, 0xb10) = D;
    fn_802BC950(o);
    return o;
}
