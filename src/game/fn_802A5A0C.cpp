// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0,a3=5 PPC_RETSEQ=fn_802A65E8=0/1 PPC_POKE=0x920000f0=0x92100000,0x92100004=0x01000000,0x9210000c=0x92200000,0x92100010=3,0x92200000=0,0x92200004=1,0x920000c8=0x92300000,0x92300000=0x1255,0x803c5d1c=0x55,0x803c5d20=0xff
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0,a3=5 PPC_RETSEQ=fn_802A65E8=0/1 PPC_POKE=0x920000f0=0x92100000,0x92100004=0x04000000,0x9210000c=0x92200000,0x92100010=3,0x92200000=0,0x92200004=1,0x920000c8=0x92300000,0x92300000=0x1256,0x803c5d1c=0x55,0x803c5d20=0xff
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0,a3=5 PPC_RETSEQ=fn_802A65E8=0/1 PPC_POKE=0x920000f0=0x92100000,0x92100004=0x04000000,0x9210000c=0x92200000,0x92100010=3,0x92200000=0,0x92200004=1,0x920000c8=0x0,0x92300000=0x0,0x803c5d1c=0x55,0x803c5d20=0xff
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0,a3=5 PPC_RETSEQ=fn_802A65E8=0/1 PPC_POKE=0x920000f0=0x92100000,0x92100004=0x02000000,0x9210000c=0x92200000,0x92100010=3,0x92200000=0,0x92200004=1,0x920000c8=0x0,0x92300000=0x0,0x803c5d1c=0x55,0x803c5d20=0xff
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0,a3=5 PPC_RETSEQ=fn_802A65E8=0/1 PPC_POKE=0x920000f0=0x92100000,0x92100004=0x02000000,0x9210000c=0x92200000,0x92100010=30,0x92200000=0,0x92200004=1,0x920000c8=0x0,0x92300000=0x0,0x803c5d1c=0x55,0x803c5d20=0xff
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0,a3=5 PPC_RETSEQ=fn_802A65E8=0/1 PPC_POKE=0x920000f0=0x92100000,0x92100004=0x08000000,0x9210000c=0x92200000,0x92100010=3,0x92200000=0,0x92200004=1,0x920000c8=0x0,0x92300000=0x0,0x803c5d1c=0x55,0x803c5d20=0xff
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0,a3=0 PPC_RETSEQ=fn_802A65E8=0/1 PPC_POKE=0x920000f0=0x92100000,0x92100004=0x02000000,0x9210000c=0x92200000,0x92100010=3,0x92200000=0,0x92200004=1,0x920000c8=0x0,0x92300000=0x0,0x803c5d1c=0x55,0x803c5d20=0xff
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0,a3=5 PPC_POKE=0x920000f0=0x92100000,0x92100004=0,0x9210000c=0
#include "port/types.h"
struct E { char pad[4]; unsigned char fl; char pad1[7]; int* pc; int cnt; };
struct O { char pad[0xc8]; unsigned* s; char pad2[0xf0 - 0xcc]; E* e[1]; };
typedef int (*Fn)(O*, int, int**);
extern "C" {
extern U32 lbl_803C5D1C[];
extern char lbl_80384170[];
extern GP(void) lbl_804056A0;
extern Fn lbl_803A9094[];
void fn_801BCD70(int);
void fn_801BCE44(int);
int fn_8018E650(char*, char*, ...);
void fn_801C1B80(void*, char*, ...);
}
extern "C" void fn_802A5A0C(O* o, int idx, int dt)
{
    if (dt) {
        int z = o->e[idx]->fl & 8;
        if (!z) {
            if (o->e[idx]->pc) {
                o->e[idx]->cnt = o->e[idx]->cnt - dt;
                if (o->e[idx]->cnt <= 0) {
                    fn_801BCD70(0xe);
                    o->e[idx]->cnt = z;
                    if ((o->e[idx]->fl & 5) != 0) {
                        char* p = 0;
                        U32* s = o->s;
                        if (s && (s[0] & lbl_803C5D1C[1]) == lbl_803C5D1C[0])
                            p = (char*)s + 0x1b8;
                        if (!p)
                            p = (char*)o + 0xd0;
                        char buf[0xc8];
                        fn_8018E650(buf, lbl_80384170, p, o->e[idx]->pc);
                        fn_801C1B80(lbl_804056A0, buf);
                    }
                    int r;
                    do {
                        S32* pc = o->e[idx]->pc;
                        int op = *pc;
                        o->e[idx]->pc = pc + 1;
                        r = lbl_803A9094[op](o, idx, &o->e[idx]->pc);
                    } while (r != 1);
                    fn_801BCE44(0xe);
                }
            }
        }
    }
}
