#include "port/types.h"
struct E { char pad[4]; unsigned char fl; char pad1[7]; int* pc; int cnt; };
struct O { char pad[0xc8]; unsigned* s; char pad2[0xf0 - 0xcc]; E* e[1]; };
typedef int (*Fn)(O*, int, int**);
extern "C" {
extern U32 kClass_Simple[];
extern char lbl_80384170[];
extern GP(void) gConsole;
extern Fn lbl_803A9094[];
void Profiler_Start(int);
void Profiler_Stop(int);
int sprintf(char*, char*, ...);
void CmdCon__PrintNotify(void*, char*, ...);
}
extern "C" void ts_Advance(O* o, int idx, int dt)
{
    if (dt) {
        int z = o->e[idx]->fl & 8;
        if (!z) {
            if (o->e[idx]->pc) {
                o->e[idx]->cnt = o->e[idx]->cnt - dt;
                if (o->e[idx]->cnt <= 0) {
                    Profiler_Start(0xe);
                    o->e[idx]->cnt = z;
                    if ((o->e[idx]->fl & 5) != 0) {
                        char* p = 0;
                        U32* s = o->s;
                        if (s && (s[0] & kClass_Simple[1]) == kClass_Simple[0])
                            p = (char*)s + 0x1b8;
                        if (!p)
                            p = (char*)o + 0xd0;
                        char buf[0xc8];
                        sprintf(buf, lbl_80384170, p, o->e[idx]->pc);
                        CmdCon__PrintNotify(gConsole, buf);
                    }
                    int r;
                    do {
                        S32* pc = o->e[idx]->pc;
                        int op = *pc;
                        o->e[idx]->pc = pc + 1;
                        r = lbl_803A9094[op](o, idx, &o->e[idx]->pc);
                    } while (r != 1);
                    Profiler_Stop(0xe);
                }
            }
        }
    }
}
