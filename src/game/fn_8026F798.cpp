#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a2=0x92000000,a3=0x92100000,a4=0x4010,a5=0,a7=1 PPC_POKE=0x9200012c=0x92100000,0x9200000c=0x92200000
// ppcdiff-run: PPC_ARGS=a2=0x92000000,a3=0x92100000,a4=0x4010,a5=1,a7=1 PPC_POKE=0x9200012c=0x92300000,0x9200000c=0x92200000
// ppcdiff-run: PPC_ARGS=a2=0x92000000,a3=0x92100000,a4=0x4090,a5=0,a7=0 PPC_POKE=0x92000114=0x92100000,0x9200000c=0x92200000
// ppcdiff-run: PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
static inline char*& Slot(char* b, int off) { return *(GP(char)*)(b + off); }
static inline unsigned& USlot(char* b, int off) { return *(U32*)(b + off); }
extern "C" {
void fn_8026F8BC(char*, int);
void fn_802B0364(char*);
int fn_802AFDA8(int, int);
void fn_802AFDE8(void);
void fn_802B102C(int, void*, int, int, int, char*, char*);
}
extern "C" void fn_8026F798(int a, char* o, char* x, unsigned fl, int flag, int c, int idx) {
    int sel = -1;
    fn_8026F8BC(o, idx);
    if (flag == 0) sel = F(int, x, 0x18);
    Slot(o + 0x118, idx * 0x14) = x;
    int off = idx * 0x14;
    if (fl & 0x4000) {
        if (Slot(o + 0x114, off) == x) fl |= 0x20;
        else fl &= ~0x20;
    }
    if (!(fl & 0x80)) Slot(o + 0x114, off) = x;
    USlot(o + 0x110, off) = fl;
    char* e = o + (off + 0x108);
    fn_802B0364(e);
    if (fl & 0x10) sel = fn_802AFDA8(sel, F(int, F(char*, o, 0xc), 0xc));
    fn_802B102C(F(int, o, 0x174), (void*)fn_802AFDE8, a, c, sel, e, o + (idx * 4 + 0x158));
}
