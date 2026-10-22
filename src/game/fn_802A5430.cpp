#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void* fn_801BA0CC(int size, int align);
void* memset(void*, int, unsigned);
extern S32 lbl_803A92C4[];
extern S32 lbl_803D7120[];
}
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1,a3=0x92100000 PPC_RETSEQ=fn_801BA0CC=0x92200000,fn_801BB95C=0x92300000 PPC_POKE=0x92100010=2,0x92100014=3,0x92100028=0x92110000,0x9211000c=0x3f800000,0x92110010=0,0x92110010=0x0,0x92110020=0x3f900000,0x92110024=1,0x92110024=0x55,0x92110034=0x3fa00000,0x92110038=0,0x92110038=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1,a3=0x92100000 PPC_RETSEQ=fn_801BA0CC=0x92200000,fn_801BB95C=0x92300000 PPC_POKE=0x92100010=0,0x92100014=0,0x92100028=0x92110000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1,a3=0x92100000 PPC_RETSEQ=fn_801BA0CC=0x92200000,fn_801BB95C=0x92300000 PPC_POKE=0x92100010=0,0x92100014=2,0x92100028=0x92110000,0x9211000c=0x3f800000,0x92110010=0,0x92110010=0x0,0x92110020=0x3f900000,0x92110024=1,0x92110024=0x55
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1,a3=0x92100000 PPC_RETSEQ=fn_801BA0CC=0x92200000,fn_801BB95C=0x92300000 PPC_POKE=0x92100010=3,0x92100014=0,0x92100028=0x92110000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1,a3=0x92100000 PPC_RETSEQ=fn_801BA0CC=0x92200000,fn_801BB95C=0x92300000 PPC_POKE=0x92100010=2,0x92100014=0,0x92100024=0x92120000,0x92120000=7,0x92120008=9,0x803D7120=2,0x803D7124=9,0x803D7128=0x111,0x803D712C=0x222,0x803D7130=7,0x803D7134=0x333,0x803D7138=0x444
// ppcdiff-plain: off random entry counts (memset/new sizes, loops) never finish; steered runs set the descriptor counts
extern "C" void fn_802A5430(char* o, int idx, char* src)
{
    char* ob = (char*)fn_801BA0CC(0x48, 8);
    memset(ob, 0, 0x48);
    F(char*, ob, 0x1c) = src;
    F(int, ob, 0) = (int)0xbeeffeed;
    F(char*, o, 0xf0 + idx * 4) = ob;
    F(char, ob, 7) = -1;
    F(char, ob, 5) = 1;
    F(char, ob, 8) = -1;
    F(char, ob, 9) = -1;
    F(char, ob, 6) = -1;
    S32* g = lbl_803A92C4;
    int offA = 0, offB1 = 0, offB2 = 0, offC1 = 0, offC2 = 0, offD = 0, tot = 0;
    F(int, F(char*, ob, 0x1c), 4) = 0x10;
    F(int, F(char*, ob, 0x1c), 8) = 6;
    g[0]++;
    int a = F(int, F(char*, ob, 0x1c), 0x10);
    if (a) {
        g[1] += a * 4;
        offA = a * 4;
        tot = offA;
        g[2] += F(int, F(char*, ob, 0x1c), 0x10) * 4;
        tot = offA + F(int, F(char*, ob, 0x1c), 0x10) * 4;
    }
    int b = F(int, F(char*, ob, 0x1c), 0x14);
    if (b) {
        g[3] += b * 4;
        offB1 = tot;
        offB2 = offB1 + b * 4;
        int al = (F(int, F(char*, ob, 0x1c), 0x14) + 3) & ~3;
        g[3] += al;
        tot = offB2 + al;
    }
    int c = F(int, F(char*, ob, 0x1c), 4);
    if (c) {
        g[4] += c * 4;
        offC1 = tot;
        offC2 = offC1 + c * 4;
        int al = (F(int, F(char*, ob, 0x1c), 4) + 3) & ~3;
        g[4] += al;
        tot = offC2 + al;
    }
    int d = F(int, F(char*, ob, 0x1c), 8);
    if (d) {
        g[5] += d * 4;
        offD = tot;
        tot = offD + d * 4;
    }
    g[6] += tot;
    char* p = (char*)new char[tot];
    memset(p, 0, tot);
    F(int, ob, 0x3c) = tot - offB1;
    F(char*, ob, 0x44) = p + offB1;
    int a2 = F(int, F(char*, ob, 0x1c), 0x10);
    if (a2) {
        F(char*, ob, 0x20) = p;
        F(char*, ob, 0x24) = p + offA;
    } else {
        F(int, ob, 0x24) = a2;
        F(int, ob, 0x20) = a2;
    }
    int b2 = F(int, F(char*, ob, 0x1c), 0x14);
    if (b2) {
        F(char*, ob, 0x28) = p + offB1;
        F(char*, ob, 0x2c) = p + offB2;
        for (unsigned i = 0; i < (unsigned)F(int, F(char*, ob, 0x1c), 0x14); i++) {
            char* e = F(char*, F(char*, ob, 0x1c), 0x28) + i * 0x14;
            if (F(int, e, 0x10)) {
                F(float, F(char*, ob, 0x28), i * 4) = F(float, e, 0xc);
                F(char, F(char*, ob, 0x2c), i) = F(char, F(char*, F(char*, ob, 0x1c), 0x28) + i * 0x14, 0x13);
            }
        }
    } else {
        F(int, ob, 0x2c) = b2;
        F(int, ob, 0x28) = b2;
    }
    int c2 = F(int, F(char*, ob, 0x1c), 4);
    if (c2) {
        F(char*, ob, 0x30) = p + offC1;
        F(char*, ob, 0x34) = p + offC2;
    } else {
        F(int, ob, 0x34) = c2;
        F(int, ob, 0x30) = c2;
    }
    int d2 = F(int, F(char*, ob, 0x1c), 8);
    if (d2)
        d2 = (int)(p + offD);
    F(int, ob, 0x38) = d2;
    if (lbl_803D7120[0]) {
        for (int i = 0; i < F(int, F(char*, ob, 0x1c), 0x10);) {
            int key = F(int, F(char*, F(char*, ob, 0x1c), 0x24), i * 8);
            int next = i + 1;
            for (int j = 0; j < lbl_803D7120[0]; j++) {
                S32* ent = lbl_803D7120 + 1 + j * 3;
                if (key == ent[0]) {
                    F(int, F(char*, ob, 0x20), i * 4) = ent[2];
                    F(int, F(char*, ob, 0x24), i * 4) = ent[1];
                    break;
                }
            }
            i = next;
        }
    }
}
