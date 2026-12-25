// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
float fn_801CDF9C(int, float);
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
extern Pool gParticleSystem;
}
extern "C" int Emitter__SetSpinParams(unsigned int arg0, float farg0, float farg1, int arg1) {
    Pool *pool = &gParticleSystem;
    Entry *entry = pool->entries + (arg0 >> 16);
    if (entry->handle != arg0) {
        return 0;
    }
    entry->f120 = fn_801CDF9C((int)&lbl_80406058, lbl_80406F6C);
    entry->f116 = farg0;
    entry->f124 = farg1;
    entry->w176 = arg1;
    return 1;
}
