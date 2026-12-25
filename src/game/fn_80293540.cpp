// ppcdiff-run: PPC_ARGS=a1=0x00010007,a2=3,f1=1.0,f2=2.0 PPC_POKE=0x803D66E4=0x81000000,0x81000110=0x00010007
// ppcdiff-run: PPC_ARGS=a1=0x00010007 PPC_POKE=0x803D66E4=0x81000000,0x81000110=0x00010008
// ppcdiff-run: PPC_FEWVALS=2
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
float fn_801CDF9C(float, int);
extern F32 lbl_80406F6C;
extern S32 lbl_80406058;
typedef struct {
    U32 handle;
    char pad[116 - 4];
    F32 f116;
    F32 f120;
    F32 f124;
    char pad2[176 - 128];
    S32 w176;
    char pad3[272 - 180];
} Entry;
typedef struct {
    char pad[0x430];
    GP(Entry) entries;
    char pad2[0x470 - 0x434];
    U16 counter;
} Pool;
extern Pool lbl_803D62B4;
}
extern "C" int fn_80293540(unsigned int arg0, float farg0, float farg1, int arg1) {
    Pool *pool = &lbl_803D62B4;
    Entry *entry = pool->entries + (arg0 >> 16);
    if (entry->handle != arg0) {
        return 0;
    }
    entry->f120 = fn_801CDF9C(lbl_80406F6C, (int)&lbl_80406058);
    entry->f116 = farg0;
    entry->f124 = farg1;
    entry->w176 = arg1;
    return 1;
}
