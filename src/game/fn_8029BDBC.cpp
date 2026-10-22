#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a1=0
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Gst { char pad[0x34c]; S32 a, b; };
struct Th { GP(char) d; char pad[0xc]; S32 link; };
extern "C" {
extern GP(Gst) lbl_803D6A44[];
extern char lbl_803D6A08[];
int fn_802720B4(char*, char*, S32*, S32*, int);
int fn_8029D2E0(Gst*);
void fn_8029BF38(void*, char*, int);
}
extern "C" void fn_8029BDBC(Th* t)
{
    char* d = t->d;
    unsigned fl = F(unsigned short, d, 2);
    if (!(fl & 1)) {
        int a;
        int b;
        int r = fn_802720B4(d + 0x50, d + 0x60, &a, &b, (fl >> 9) & 1);
        if (r == 0) {
            Gst* g = lbl_803D6A44[0];
            if (g)
                g->b = g->b + 1;
            return;
        }
        Gst* g = lbl_803D6A44[0];
        if (g)
            g->a = g->a + 1;
        if (*(unsigned char*)&a != 0) {
            unsigned c = F(unsigned char, d, 1);
            F(unsigned char, d, 1) = c | 4;
            if (*(unsigned char*)&a == 2)
                F(unsigned char, d, 1) = c | 0x44;
        } else
            F(unsigned char, d, 1) = F(unsigned char, d, 1) & 0xbb;
        if (F(unsigned short, d, 0xaa) & 1) {
            if (fn_8029D2E0(lbl_803D6A44[0])) {
                fn_8029BF38(t, d, 2);
                return;
            }
        }
        unsigned f2 = F(unsigned short, d, 2);
        if (f2 & 0x7000) {
            int idx = ((f2 & 0x7000) >> 12) - 1;
            int sel = 0;
            if (f2 & 0x400)
                sel = 4;
            GP(char)* tbl = (GP(char)*)(lbl_803D6A08 + 0x48);
            S32* list = *(GP(S32)*)((char*)tbl + sel * 4);
            t->link = list[idx];
            ((S32*)*(GP(char)*)((char*)tbl + sel * 4))[idx] = (int)t;
        } else if (f2 & 8)
            fn_8029BF38(t, d, 3);
        else
            fn_8029BF38(t, d, 1);
    }
}
