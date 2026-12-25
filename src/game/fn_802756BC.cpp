// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
void fn_80275914(int);
void Database__DiscardBufferBytes(int);
void * memcpy(void *, const void *, unsigned int);
extern GP(unsigned char) lbl_803D6DF8[];
extern char lbl_803D6E2C[];
extern S32 lbl_80406070;
typedef struct L { U16 s8_; U16 s10_; U32 pad; U32 s16_; U32 s20_; } L;

int Database__ReadObjectHeader(GP(unsigned char) *arg0) {
    L l;
    unsigned char *p8; unsigned char *p10; unsigned char *p16; unsigned char *p20;
    unsigned char *h; unsigned short f; unsigned int n;
    h = lbl_803D6DF8[0];
    if (lbl_80406070 != 0) {
        p8 = (unsigned char *)&l.s8_; p10 = (unsigned char *)&l.s10_; p16 = (unsigned char *)&l.s16_; p20 = (unsigned char *)&l.s20_;
        l.s8_ = *(U16 *)(h + 0);
        *(unsigned char *)&l.s10_ = p8[1];
        p10[1] = *(unsigned char *)&l.s8_;
        *(U16 *)(h + 0) = l.s10_;
        l.s8_ = *(U16 *)(h + 2);
        *(unsigned char *)&l.s10_ = p8[1];
        p10[1] = *(unsigned char *)&l.s8_;
        *(U16 *)(h + 2) = l.s10_;
        l.s16_ = *(U32 *)(h + 4);
        *(unsigned char *)&l.s20_ = p16[3];
        p20[1] = p16[2];
        p20[2] = p16[1];
        p20[3] = *(unsigned char *)&l.s16_;
        *(U32 *)(h + 4) = l.s20_;
        l.s8_ = *(U16 *)(h + 8);
        *(unsigned char *)&l.s10_ = p8[1];
        p10[1] = *(unsigned char *)&l.s8_;
        *(U16 *)(h + 8) = l.s10_;
    }
    f = *(U16 *)(h + 2);
    if (f & 8) {
        n = (f & 2) ? 0x40 : 0x20;
    } else {
        n = (f & 2) ? 0x2A : 0xA;
    }
    memcpy(lbl_803D6E2C, h, n);
    if (!(*(S32 *)(lbl_803D6E2C - 0x4C) & 4) || (n & 0xA)) {
        Database__DiscardBufferBytes((int)n);
    } else {
        fn_80275914((int)n);
    }
    *arg0 = lbl_803D6DF8[0];
    return 1;
}
}
