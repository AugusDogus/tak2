#include "port/types.h"
struct Defs { S32 v0; S32 n4; S32 n8; char a[8]; U32 n14; char b[8]; GP(char) p20; };
struct E {
    char a[4]; U8 b4; U8 b5; S8 b6, b7, b8, b9; U16 ha; GP(S32) pc; S32 i10, i14, i18; GP(Defs) q; char b[8];
    GP(F32) p28; GP(U8) p2c; GP(F32) p30; GP(U8) p34; GP(S32) p38; S32 i3c, i40; GP(char) i44;
};
struct O { char a[0xf0]; GP(E) e[4]; char b[4]; S32 i104; };
struct S { S32 i0, i4, i8, ic, i10, i14, i18, i1c, i20; U16 h24; U8 b26; char a; S32 i28, i2c, i30; char data[1]; };
extern "C" {
extern char lbl_803D5C18[];
void* memcpy(void*, const void*, unsigned int);
void fn_802A5DD8(O*, int, int);
void fn_802A5F3C(char*, E*);
void fn_802A5F70(char*, E*);
int fn_80190E70(const char*);
}
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92400000 PPC_RET=fn_80190E70=3 PPC_POKE=0x920000f0=0x92100000,0x92100004=0x07010203,0x92100008=0x01000000,0x9210000c=0x92180000,0x9210001c=0x92100800,0x92100804=4,0x92100808=3,0x92100814=2,0x92100820=0x92700000,0x92100028=0x92100900,0x92100900=0x92600000,0x92100904=0x92600010,0x9210002c=0x05050000,0x92100030=0x92100a00,0x92100034=0x92100b00,0x92100038=0x92100c00,0x9210003c=8,0x92100040=1,0x92100044=0x92100d00,0x9210002c=0x92100e00,0x92100e00=0x05000500,0x92180000=0x1234,0x920000f4=0x92200000,0x92200004=0x07000203,0x92200008=0x01000000,0x9220000c=0x92280000,0x9220001c=0x92200800,0x92200804=4,0x92200808=3,0x92200814=2,0x92200820=0x92700000,0x92200028=0x92200900,0x92200900=0x92600000,0x92200904=0x92600010,0x9220002c=0x05050000,0x92200030=0x92200a00,0x92200034=0x92200b00,0x92200038=0x92200c00,0x9220003c=8,0x92200040=0,0x92200044=0x92200d00,0x9220002c=0x92200e00,0x92200e00=0x05000500,0x92280000=0x1234,0x920000f8=0x0,0x920000fc=0x92300000,0x92300004=0x07010203,0x92300008=0x01000000,0x9230000c=0x0,0x9230001c=0x92300800,0x92300804=4,0x92300808=3,0x92300814=2,0x92300820=0x92700000,0x92300028=0x92300900,0x92300900=0x92600000,0x92300904=0x92600010,0x9230002c=0x05050000,0x92300030=0x92300a00,0x92300034=0x92300b00,0x92300038=0x92300c00,0x9230003c=8,0x92300040=0,0x92300044=0x92300d00,0x9230002c=0x92300e00,0x92300e00=0x05000500
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92400000 PPC_RET=fn_80190E70=3 PPC_POKE=0x920000f0=0x92100000,0x92100004=0x07010203,0x92100008=0x01000000,0x9210000c=0x92180000,0x9210001c=0x92100800,0x92100804=4,0x92100808=3,0x92100814=2,0x92100820=0x92700000,0x92100028=0x92100900,0x92100900=0x92600000,0x92100904=0x92600010,0x9210002c=0x05050000,0x92100030=0x92100a00,0x92100034=0x92100b00,0x92100038=0x92100c00,0x9210003c=8,0x92100040=0,0x92100044=0x92100d00,0x9210002c=0x92100e00,0x92100e00=0x05000500,0x92180000=0x1234,0x920000f4=0x0,0x920000f8=0x0,0x920000fc=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92400000 PPC_RET=fn_80190E70=3 PPC_POKE=0x920000f0=0x0,0x920000f4=0x0,0x920000f8=0x0,0x920000fc=0x0
// ppcdiff-plain: off random sizes/counts (memcpy lengths, string lengths) never finish; steered runs build the channel records
extern "C" unsigned fn_802A5FA4(O* o, S* s)
{
    unsigned mask = 0;
    for (int k = 0; k <= 3; k++) {
        E* e = 0;
        if (o->e[k] && o->e[k]->pc) e = o->e[k];
        if (!e) continue;
        memcpy(lbl_803D5C18, e->p28, e->q->n14 * 4);
        fn_802A5DD8(o, k, 1);
        if (e->b5) {
            char* base = o->e[k] ? (char*)o->e[k]->q->p20 : 0;
            mask |= 1 << k;
            s->i4 = e->b9;
            s->i0 = e->b8;
            s->ic = e->i3c;
            s->i10 = e->i40;
            if (e->pc) {
                s->i8 = (char*)e->pc - base;
                s->i14 = *e->pc;
            }
            s->i18 = o->i104;
            s->i1c = e->b6;
            s->i20 = e->b7;
            int i;
            for (i = e->b9 + 1; i < e->q->n8; i++) e->p38[i] = 0;
            for (i = e->b8 + 1; i < e->q->n4; i++) {
                U8* t = e->p34;
                F32* f = e->p30;
                t[i] = 0;
                f[i] = 0.0f;
            }
            fn_802A5F3C(base, e);
            s->h24 = e->ha;
            s->i28 = e->i10;
            s->i2c = e->i14;
            s->b26 = e->b4;
            s->i30 = e->i18;
            memcpy((char*)s + 0x34, e->i44, e->i3c);
            fn_802A5F70(base, e);
            if (e->i40) {
                char* p = (char*)s + (e->i3c + 0x34);
                for (unsigned j = 0; j < e->q->n14; j++) {
                    if (e->p2c[j] == 5) {
                        char* str = *(GP(char)*)&e->p28[j];
                        unsigned n = fn_80190E70(str) + 1;
                        for (unsigned m = 0; m < n; m++) *p++ = *str++;
                    }
                }
            }
            int stride = e->i40 + 0x34;
            int n = e->i3c + stride;
            n += ((n ^ 0xf) + 1) & 0xf;
            s = (S*)((char*)s + n);
        }
        fn_802A5DD8(o, k, 0);
        memcpy(e->p28, lbl_803D5C18, e->q->n14 * 4);
    }
    return mask;
}
