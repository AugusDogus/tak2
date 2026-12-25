// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
typedef struct { char pad[472]; S32 value; char name[64]; char tail[12]; } Entry;
int strlen(const char*);
char *strncpy(char*, char*, unsigned int);
extern GP(void) gProfilerRecords;
extern GP(int) lbl_80405660;
extern S32 lbl_80405664;
extern S32 lbl_80405668;
extern S32 lbl_80405678;
extern S32 lbl_80405F64;
}
// Register profiler category `idx` with a name and flags; 0 if taken or out of range.
extern "C" int Profiler_SetName(int idx, char *name, int value) {
    int off;
    int next;
    int cnt;
    S32 *pCount;
    if (gProfilerRecords == 0) {
        return 0;
    }
    if (idx >= lbl_80405664) {
        return 0;
    }
    off = idx * 552;
    if (strlen((char*)gProfilerRecords + off + 476) != 0) {
        return 0;
    }
    strncpy((char*)gProfilerRecords + off + 476, name, 64);
    next = idx + 1;
    pCount = &lbl_80405F64;
    ((Entry*)(off + (int)gProfilerRecords))->value = value;
    cnt = *pCount;
    lbl_80405660[cnt] = idx;
    cnt++;
    *pCount = cnt;
    if (next > lbl_80405668) {
        lbl_80405668 = next;
    }
    lbl_80405678 = 1;
    return 1;
}
