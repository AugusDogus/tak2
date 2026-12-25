#include "port/types.h"
// ppcdiff-plain: off the pool counts live in .bss: random memory gives huge counts (step limit); steered runs pin them
// ppcdiff-run: PPC_RETSEQ=fn_801BA0CC=0x92000000/0x92100000/0x92200000 PPC_POKE=0x803daeb4=2,0x803daeb8=0x00110100,0x803daebc=0x00220107,0x803daec0=0x0033010e,0x803daec4=0x00440115,0x803daec8=0x0055011c,0x803daecc=0x00660123,0x803daed0=0,0x803daed4=0x00110101,0x803daed8=0x00220108,0x803daedc=0x0033010f,0x803daee0=0x00440116,0x803daee4=0x0055011d,0x803daee8=0x00660124,0x803daeec=3,0x803daef0=0x00110102,0x803daef4=0x00220109,0x803daef8=0x00330110,0x803daefc=0x00440117,0x803daf00=0x0055011e,0x803daf04=0x00660125
// ppcdiff-run: PPC_RETSEQ=fn_801BA0CC=0x92000000/0x92100000/0x92200000 PPC_POKE=0x803daeb4=0,0x803daeb8=0x00110100,0x803daebc=0x00220107,0x803daec0=0x0033010e,0x803daec4=0x00440115,0x803daec8=0x0055011c,0x803daecc=0x00660123,0x803daed0=0,0x803daed4=0x00110101,0x803daed8=0x00220108,0x803daedc=0x0033010f,0x803daee0=0x00440116,0x803daee4=0x0055011d,0x803daee8=0x00660124,0x803daeec=0,0x803daef0=0x00110102,0x803daef4=0x00220109,0x803daef8=0x00330110,0x803daefc=0x00440117,0x803daf00=0x0055011e,0x803daf04=0x00660125
// ppcdiff-run: PPC_RETSEQ=fn_801BA0CC=0x92000000/0x92100000/0x92200000 PPC_POKE=0x803daeb4=1,0x803daeb8=0x00110100,0x803daebc=0x00220107,0x803daec0=0x0033010e,0x803daec4=0x00440115,0x803daec8=0x0055011c,0x803daecc=0x00660123,0x803daed0=4,0x803daed4=0x00110101,0x803daed8=0x00220108,0x803daedc=0x0033010f,0x803daee0=0x00440116,0x803daee4=0x0055011d,0x803daee8=0x00660124,0x803daeec=1,0x803daef0=0x00110102,0x803daef4=0x00220109,0x803daef8=0x00330110,0x803daefc=0x00440117,0x803daf00=0x0055011e,0x803daf04=0x00660125
struct Item {                            // 0x18
    S32 w0;
    U16 h4;
    char pad6[6];
    U16 hc;
    char pade[6];
    S32 ready;
};
struct Desc { S32 count; S32 a, b, c, d, e, f; };   // 0x1c
struct Mgr {
    char pad0[0x16];
    char name[0x20];                     // +0x16
    U16 h36, h38, h3a, h3c;
    char pad3e[0x4c - 0x3e];
    Desc desc[3];                        // +0x4c
    GP(Item) items[3];                   // +0xa0
    S32 counts[3];                       // +0xac
};
extern "C" {
extern Mgr lbl_803DAE68;
char* strcpy(char*, const char*);
void* memset(void*, int, unsigned int);
void* fn_801BA0CC(int, int);             // aligned heap allocation
void fn_802C02D8(Item*, unsigned short, unsigned short, unsigned short, unsigned short, unsigned short, unsigned short);
}
// Reset the manager and allocate the item pools whose descriptor has a count.
extern "C" void fn_802B8770(void)
{
    strcpy(lbl_803DAE68.name, "none");
    lbl_803DAE68.h36 = 0;
    lbl_803DAE68.h38 = 0;
    lbl_803DAE68.h3a = 0;
    lbl_803DAE68.h3c = 0;
    for (int i = 0; i < 3; i++) {
        if (lbl_803DAE68.desc[i].count) {
            lbl_803DAE68.counts[i] = lbl_803DAE68.desc[i].count;
            lbl_803DAE68.items[i] = (Item*)fn_801BA0CC(lbl_803DAE68.counts[i] * sizeof(Item), 8);
            memset(lbl_803DAE68.items[i], 0, lbl_803DAE68.counts[i] * sizeof(Item));
            for (int j = 0; j < lbl_803DAE68.counts[i]; j++) {
                lbl_803DAE68.items[i][j].h4 = 0;
                lbl_803DAE68.items[i][j].hc = 0;
                fn_802C02D8(&lbl_803DAE68.items[i][j], lbl_803DAE68.desc[i].a, lbl_803DAE68.desc[i].b, lbl_803DAE68.desc[i].c, lbl_803DAE68.desc[i].d, lbl_803DAE68.desc[i].e, lbl_803DAE68.desc[i].f);
                lbl_803DAE68.items[i][j].ready = 1;
            }
        }
    }
}
