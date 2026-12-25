#include "port/types.h"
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
void* MemAlloc(int, int);             // aligned heap allocation
void TextureMgr__InitRenderTargetSlot(Item*, unsigned short, unsigned short, unsigned short, unsigned short, unsigned short, unsigned short);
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
            lbl_803DAE68.items[i] = (Item*)MemAlloc(lbl_803DAE68.counts[i] * sizeof(Item), 8);
            memset(lbl_803DAE68.items[i], 0, lbl_803DAE68.counts[i] * sizeof(Item));
            for (int j = 0; j < lbl_803DAE68.counts[i]; j++) {
                lbl_803DAE68.items[i][j].h4 = 0;
                lbl_803DAE68.items[i][j].hc = 0;
                TextureMgr__InitRenderTargetSlot(&lbl_803DAE68.items[i][j], lbl_803DAE68.desc[i].a, lbl_803DAE68.desc[i].b, lbl_803DAE68.desc[i].c, lbl_803DAE68.desc[i].d, lbl_803DAE68.desc[i].e, lbl_803DAE68.desc[i].f);
                lbl_803DAE68.items[i][j].ready = 1;
            }
        }
    }
}
