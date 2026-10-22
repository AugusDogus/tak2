#include "port/types.h"
extern "C" void memset(void*, int, int);
struct Str5 { char c[5]; };
struct Short { S16 hi; U16 v; };    // a word whose low half is used
struct PoolDesc { S32 count; Short a, b, c, d, e, f; };   // 0x1c bytes
struct Item { S32 w0; U16 h4; char pad6[6]; U16 hc; char pade[6]; S32 ready; };   // 0x18
struct Mgr {
    char pad0[0x16];
    Str5 name;                           // +0x16
    char pad1b[0x36 - 0x1b];
    U16 h36, h38, h3a, h3c;
    char pad3e[0x4c - 0x3e];
    PoolDesc desc[3];                    // +0x4c
    GP(Item) items[3];                      // +0xa0
    S32 counts[3];                       // +0xac
};
extern "C" {
extern Mgr lbl_803DAE68;
extern Str5 lbl_80384908[];              // default name
char* fn_801BA0CC(int, int);             // aligned heap allocation
void fn_802C02D8(Item*, unsigned short, unsigned short, unsigned short, unsigned short,
                 unsigned short, unsigned short);   // item init
}
// ppcdiff-run: PPC_RETSEQ=fn_801BA0CC=0x92000000/0x92100000/0x92200000 PPC_POKE=0x803daeb4=2,0x803daeb8=0x00110100,0x803daebc=0x00220107,0x803daec0=0x0033010e,0x803daec4=0x00440115,0x803daec8=0x0055011c,0x803daecc=0x00660123,0x803daed0=0,0x803daed4=0x00110101,0x803daed8=0x00220108,0x803daedc=0x0033010f,0x803daee0=0x00440116,0x803daee4=0x0055011d,0x803daee8=0x00660124,0x803daeec=3,0x803daef0=0x00110102,0x803daef4=0x00220109,0x803daef8=0x00330110,0x803daefc=0x00440117,0x803daf00=0x0055011e,0x803daf04=0x00660125
// ppcdiff-run: PPC_RETSEQ=fn_801BA0CC=0x92000000/0x92100000/0x92200000 PPC_POKE=0x803daeb4=0,0x803daeb8=0x00110100,0x803daebc=0x00220107,0x803daec0=0x0033010e,0x803daec4=0x00440115,0x803daec8=0x0055011c,0x803daecc=0x00660123,0x803daed0=0,0x803daed4=0x00110101,0x803daed8=0x00220108,0x803daedc=0x0033010f,0x803daee0=0x00440116,0x803daee4=0x0055011d,0x803daee8=0x00660124,0x803daeec=0,0x803daef0=0x00110102,0x803daef4=0x00220109,0x803daef8=0x00330110,0x803daefc=0x00440117,0x803daf00=0x0055011e,0x803daf04=0x00660125
// ppcdiff-run: PPC_RETSEQ=fn_801BA0CC=0x92000000/0x92100000/0x92200000 PPC_POKE=0x803daeb4=1,0x803daeb8=0x00110100,0x803daebc=0x00220107,0x803daec0=0x0033010e,0x803daec4=0x00440115,0x803daec8=0x0055011c,0x803daecc=0x00660123,0x803daed0=4,0x803daed4=0x00110101,0x803daed8=0x00220108,0x803daedc=0x0033010f,0x803daee0=0x00440116,0x803daee4=0x0055011d,0x803daee8=0x00660124,0x803daeec=1,0x803daef0=0x00110102,0x803daef4=0x00220109,0x803daef8=0x00330110,0x803daefc=0x00440117,0x803daf00=0x0055011e,0x803daf04=0x00660125
// ppcdiff-plain: off the pool counts live in .bss: random memory gives huge counts (step limit); steered runs pin them
// Name the manager and build its three item pools from their descriptors.
extern "C" void fn_802B8770(void)
{
    Mgr* m = &lbl_803DAE68;
    m->name = lbl_80384908[0];
    m->h3c = 0;
    m->h36 = 0;
    m->h38 = 0;
    m->h3a = 0;
    for (int k = 0; k <= 2; k++) {
        int n = m->desc[k].count;
        if (!n) continue;
        m->counts[k] = n;
        m->items[k] = (Item*)fn_801BA0CC(n * 0x18, 8);
        memset(m->items[k], 0, m->counts[k] * 0x18);
        for (int j = 0; j < m->counts[k]; j++) {
            m->items[k][j].h4 = 0;
            m->items[k][j].hc = 0;
            PoolDesc* d = &m->desc[k];
            fn_802C02D8(&m->items[k][j], d->a.v, d->b.v, d->c.v, d->d.v, d->e.v, d->f.v);
            m->items[k][j].ready = 1;
        }
    }
}
