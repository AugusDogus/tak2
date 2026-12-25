// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
void* memset(void*, int, unsigned int);
char *MemAlloc(unsigned int, unsigned int);
typedef struct { S32 f0; char pad4[16]; S32 f20; char pad24[8]; S32 m32; char pad36[4]; S32 f40; char pad44[96]; GP(char) ptr140; S32 f144; S32 f148; S32 f152; S32 f156; S32 f160; S32 f164; } DBMgr;
extern DBMgr lbl_803D6DE0;
void DBFileMgr__Initialize(int arg0) {
    int n = arg0;
    memset((char *)&lbl_803D6DE0, 0, 168U);
    lbl_803D6DE0.f0 = 2;
    lbl_803D6DE0.f148 = 0;
    lbl_803D6DE0.f20 = 0;
    lbl_803D6DE0.m32 = 0;
    lbl_803D6DE0.f40 = 0;
    lbl_803D6DE0.f152 = 0;
    lbl_803D6DE0.f156 = 0;
    lbl_803D6DE0.f164 = 0;
    lbl_803D6DE0.f160 = 1;
    lbl_803D6DE0.f144 = n;
    lbl_803D6DE0.ptr140 = MemAlloc(n * 12, 8);
    memset(lbl_803D6DE0.ptr140, 0, lbl_803D6DE0.f144 * 12);
}
}
