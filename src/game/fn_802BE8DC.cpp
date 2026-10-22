#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_801BA0CC=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Buf { GP(char) start; S32 pad; GP(char) cur; GP(char) end; };
struct Attr { S32 attr, fmt; };
extern "C" {
extern GP(Buf) lbl_80406308;
extern GP(char) lbl_804058E4;
void fn_802C1438(void*);  // out a1=55
void* fn_801BA0CC(int, int);
void fn_8019DD60(void*);
void fn_8019DE3C(void*);
void fn_80324848(Buf*, void*, int);
void fn_803249B4(void (*)(void));
void fn_803249BC(void*);  // in a1=55
void fn_80324984(void);
void fn_8032488C(void);
void fn_80324860(void);
void fn_802BE8D4(void);
}
struct GList { Attr e[27]; S32 n; };
static inline void Put8(int v)
{
    if (lbl_80406308->cur + 1 > lbl_80406308->end)
        fn_80324984();
    *lbl_80406308->cur = v;
    lbl_80406308->cur++;
}
static inline void Put16(unsigned v)
{
    if (lbl_80406308->cur + 2 > lbl_80406308->end)
        fn_80324984();
    *lbl_80406308->cur = v >> 8;
    lbl_80406308->cur++;
    *lbl_80406308->cur = v;
    lbl_80406308->cur++;
}
extern "C" void fn_802BE8DC(char* o, char* desc, int mode)
{
    int size = 0;
    int cnt = F(int, o, 4);
    char* el = F(char*, o, 0);
    unsigned fl = F(unsigned, desc, 0);
    for (int i = 0; i < cnt; i++) {
        size += 3;
        int per = (fl & 2) ? 2 : 1;
        if (fl & 1)
            per++;
        per++;
        size += per * (F(int, el, 4) * 2);
        el += 8;
    }
    GList G;
    fn_802C1438(&G);
    size = (size + 0x7f) & ~0x1f;
    char* mem = (char*)fn_801BA0CC(size, 0x20);
    F(char*, o, 0x80) = mem;
    fn_8019DD60(lbl_804058E4 + 0x5c);
    Buf B;
    fn_80324848(&B, F(void*, o, 0x80), size);
    lbl_80406308 = &B;
    fn_803249B4(fn_802BE8D4);
    if (G.n <= 0x19) {
        G.e[G.n].attr = 9;
        G.e[G.n].fmt = 3;
        G.n++;
    }
    if (F(unsigned, desc, 0) & 2) {
        if (G.n <= 0x19) {
            G.e[G.n].attr = 0xa;
            G.e[G.n].fmt = 3;
            G.n++;
        }
    }
    if (F(unsigned, desc, 0) & 1) {
        if (G.n <= 0x19) {
            G.e[G.n].attr = 0xb;
            G.e[G.n].fmt = 3;
            G.n++;
        }
    }
    if (G.n <= 0x19) {
        G.e[G.n].attr = 0xd;
        G.e[G.n].fmt = 3;
        G.n++;
    }
    fn_803249BC(&G);
    int cnt2 = F(int, o, 4);
    el = F(char*, o, 0);
    for (int i = 0; i < cnt2; i++) {
        int prim = (mode & 1) ? 0xa0 : 0x98;
        unsigned short vc = F(unsigned short, el, 6);
        Put8(prim);
        Put16(vc);
        for (unsigned j = 0; j < F(unsigned, el, 4); j++) {
            unsigned short idx = F(unsigned short, F(char*, o, 0x18), (F(int, el, 0) + j) * 2);
            Put16(idx);
            if (F(unsigned, desc, 0) & 2)
                Put16(idx);
            if (F(unsigned, desc, 0) & 1)
                Put16(idx);
            Put16(idx);
        }
        el += 8;
    }
    fn_8032488C();
    fn_80324860();
    F(int, o, 0x84) = lbl_80406308->cur - lbl_80406308->start;
    fn_8019DE3C(lbl_804058E4 + 0x5c);
}
