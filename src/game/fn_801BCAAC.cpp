// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
typedef struct Sec { S32 h1[15]; S32 h2[100]; char pad[476 - 60 - 400]; char name[552 - 476]; } Sec;
void DebugPrintf(char *, ...);
void CmdCon__Print(void *, char *, ...);
void Profiler_Stop(int);
void Profiler_Start(int);
extern char lbl_8037A0C0[];
extern char lbl_8037A0D8[];
extern char lbl_8037A0F0[];
extern char lbl_8037A0FC[];
extern GP(char) lbl_803A6B34[];
extern GP(Sec) gProfilerRecords;
extern GP(S32) lbl_80405660;
extern S32 lbl_80405668;
extern S32 lbl_8040566C;
extern S32 lbl_80405670;
extern S32 lbl_80405674;
extern S32 lbl_80405678;
extern GP(void) gConsole;
extern S32 lbl_80405F64;
extern S32 gProfilerRunning;
extern S32 gProfilerDepth;

void Profiler_Print(void) {
    int i;
    int n;
    int k;
    int j;
    if (gProfilerRecords != 0) {
        if (lbl_80405678 != 0) {
            i = 0;
            DebugPrintf(lbl_8037A0C0);
            CmdCon__Print(gConsole, lbl_8037A0D8);
            for (; i < lbl_80405F64; i++) {
                DebugPrintf(lbl_8037A0F0, lbl_803A6B34[i % 6], gProfilerRecords[lbl_80405660[i]].name);
                CmdCon__Print(gConsole, lbl_8037A0FC, lbl_803A6B34[i % 6], gProfilerRecords[lbl_80405660[i]].name);
            }
            lbl_80405678 = 0;
        }
        if (gProfilerRunning != 0) {
            Profiler_Stop(0);
            n = lbl_80405668;
            if (n > 0) {
                char *dst = (char *) gProfilerRecords + 60 + lbl_80405670 * 4;
                char *src = (char *) gProfilerRecords + lbl_8040566C * 4;
                for (i = n; i != 0; i--) {
                    *(S32 *) dst = *(S32 *) src;
                    src += 552;
                    dst += 552;
                }
            }
            lbl_80405670++;
            if (lbl_80405670 > 99) {
                lbl_80405670 = 0;
                lbl_80405674 = 1;
            }
        }
        gProfilerRunning = 1;
        lbl_8040566C++;
        if (lbl_8040566C > 14) {
            lbl_8040566C = 0;
        }
        n = lbl_80405668;
        if (n > 0) {
            char *p = (char *) gProfilerRecords + lbl_8040566C * 4;
            for (i = n; i != 0; i--) {
                *(S32 *) p = 0;
                p += 552;
            }
        }
        gProfilerDepth = 0;
        Profiler_Start(0);
    }
}
}
