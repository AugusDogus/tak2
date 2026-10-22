#include "port/types.h"
extern "C" void* memset(void*, int, int);
struct Mgr {
    S32 mode;                            // +0x00
    char pad04[0x14 - 4];
    S32 w14;
    char pad18[0x20 - 0x18];
    S32 w20;
    char pad24[4];
    S32 w28;
    char pad2c[0x8c - 0x2c];
    GP(char) entries;                       // +0x8c count x 0xc
    S32 count;                           // +0x90
    S32 w94, w98, w9c, wa0, wa4;
};
extern "C" {
extern Mgr lbl_803D6DE0;
char* fn_801BA0CC(int, int);             // aligned heap allocation
}
// Init: mode 2, n zeroed 12-byte entries.
extern "C" void* fn_8027389C(int n)
{
    memset(&lbl_803D6DE0, 0, 0xa8);
    Mgr* m = &lbl_803D6DE0;
    m->wa4 = 0;
    lbl_803D6DE0.mode = 2;
    m->w94 = 0;
    m->w14 = 0;
    m->w20 = 0;
    m->w28 = 0;
    m->w98 = 0;
    m->w9c = 0;
    m->wa0 = 1;
    m->count = n;
    m->entries = fn_801BA0CC(n * 0xc, 8);
    return memset(m->entries, 0, m->count * 0xc);
}
