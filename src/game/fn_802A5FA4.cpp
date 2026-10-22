#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_803D5C18[];
extern const F32 lbl_8038419C[];
void* memcpy(void*, const void*, ...);
void fn_802A5DD8(void*, int, int);
void fn_802A5F3C(void*, void*);
void fn_802A5F70(void*, void*);
int fn_80190E70(const char*);
}
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92400000 PPC_RET=fn_80190E70=3 PPC_POKE=0x920000f0=0x92100000,0x92100004=0x07010203,0x92100008=0x01000000,0x9210000c=0x92180000,0x9210001c=0x92100800,0x92100804=4,0x92100808=3,0x92100814=2,0x92100820=0x92700000,0x92100028=0x92100900,0x92100900=0x92600000,0x92100904=0x92600010,0x9210002c=0x05050000,0x92100030=0x92100a00,0x92100034=0x92100b00,0x92100038=0x92100c00,0x9210003c=8,0x92100040=1,0x92100044=0x92100d00,0x9210002c=0x92100e00,0x92100e00=0x05000500,0x92180000=0x1234,0x920000f4=0x92200000,0x92200004=0x07000203,0x92200008=0x01000000,0x9220000c=0x92280000,0x9220001c=0x92200800,0x92200804=4,0x92200808=3,0x92200814=2,0x92200820=0x92700000,0x92200028=0x92200900,0x92200900=0x92600000,0x92200904=0x92600010,0x9220002c=0x05050000,0x92200030=0x92200a00,0x92200034=0x92200b00,0x92200038=0x92200c00,0x9220003c=8,0x92200040=0,0x92200044=0x92200d00,0x9220002c=0x92200e00,0x92200e00=0x05000500,0x92280000=0x1234,0x920000f8=0x0,0x920000fc=0x92300000,0x92300004=0x07010203,0x92300008=0x01000000,0x9230000c=0x0,0x9230001c=0x92300800,0x92300804=4,0x92300808=3,0x92300814=2,0x92300820=0x92700000,0x92300028=0x92300900,0x92300900=0x92600000,0x92300904=0x92600010,0x9230002c=0x05050000,0x92300030=0x92300a00,0x92300034=0x92300b00,0x92300038=0x92300c00,0x9230003c=8,0x92300040=0,0x92300044=0x92300d00,0x9230002c=0x92300e00,0x92300e00=0x05000500
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92400000 PPC_RET=fn_80190E70=3 PPC_POKE=0x920000f0=0x92100000,0x92100004=0x07010203,0x92100008=0x01000000,0x9210000c=0x92180000,0x9210001c=0x92100800,0x92100804=4,0x92100808=3,0x92100814=2,0x92100820=0x92700000,0x92100028=0x92100900,0x92100900=0x92600000,0x92100904=0x92600010,0x9210002c=0x05050000,0x92100030=0x92100a00,0x92100034=0x92100b00,0x92100038=0x92100c00,0x9210003c=8,0x92100040=0,0x92100044=0x92100d00,0x9210002c=0x92100e00,0x92100e00=0x05000500,0x92180000=0x1234,0x920000f4=0x0,0x920000f8=0x0,0x920000fc=0x0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92400000 PPC_RET=fn_80190E70=3 PPC_POKE=0x920000f0=0x0,0x920000f4=0x0,0x920000f8=0x0,0x920000fc=0x0
// ppcdiff-plain: off random sizes/counts (memcpy lengths, string lengths) never finish; steered runs build the channel records
extern "C" unsigned fn_802A5FA4(char* o, char* buf)
{
    GP(char)* arr = (GP(char)*)(o + 0xf0);
    unsigned mask = 0;
    for (int k = 0; k <= 3; k++) {
        char* c = 0;
        if (arr[k] && F(int, arr[k], 0xc))
            c = arr[k];
        if (!c)
            continue;
        memcpy(lbl_803D5C18, F(void*, c, 0x28), F(int, F(char*, c, 0x1c), 0x14) * 4);
        fn_802A5DD8(o, k, 1);
        if (F(unsigned char, c, 5) != 0) {
            char* base;
            if (arr[k])
                base = F(char*, F(char*, arr[k], 0x1c), 0x20);
            else
                base = 0;
            mask |= 1u << k;
            F(int, buf, 4) = (signed char)F(unsigned char, c, 9);
            F(int, buf, 0) = (signed char)F(unsigned char, c, 8);
            F(int, buf, 0xc) = F(int, c, 0x3c);
            F(int, buf, 0x10) = F(int, c, 0x40);
            if (F(int, c, 0xc)) {
                F(int, buf, 8) = F(int, c, 0xc) - (int)base;
                F(int, buf, 0x14) = F(int, F(char*, c, 0xc), 0);
            }
            F(int, buf, 0x18) = F(int, o, 0x104);
            F(int, buf, 0x1c) = (signed char)F(unsigned char, c, 6);
            F(int, buf, 0x20) = (signed char)F(unsigned char, c, 7);
            char* p = buf + 0x34;
            int i = (signed char)F(unsigned char, c, 9) + 1;
            for (; i < F(int, F(char*, c, 0x1c), 8); i++)
                F(int, F(char*, c, 0x38), i * 4) = 0;
            i = (signed char)F(unsigned char, c, 8) + 1;
            for (; i < F(int, F(char*, c, 0x1c), 4); i++) {
                F(unsigned char, F(char*, c, 0x34), i) = 0;
                F(float, F(char*, c, 0x30), i * 4) = lbl_8038419C[0];
            }
            fn_802A5F3C(base, c);
            F(unsigned short, buf, 0x24) = F(unsigned short, c, 0xa);
            F(int, buf, 0x28) = F(int, c, 0x10);
            F(int, buf, 0x2c) = F(int, c, 0x14);
            F(unsigned char, buf, 0x26) = F(unsigned char, c, 4);
            F(int, buf, 0x30) = F(int, c, 0x18);
            memcpy(p, F(void*, c, 0x44), F(int, c, 0x3c));
            fn_802A5F70(base, c);
            if (F(int, c, 0x40) != 0) {
                char* q = buf + (F(int, c, 0x3c) + 0x34);
                for (unsigned j = 0; j < F(unsigned, F(char*, c, 0x1c), 0x14); j++) {
                    if (F(unsigned char, F(char*, c, 0x2c), j) == 5) {
                        const char* s = F(GP(char)*, c, 0x28)[j];
                        unsigned n = fn_80190E70(s) + 1;
                        for (unsigned m = 0; m < n; m++) {
                            *q = s[m];
                            q++;
                        }
                    }
                }
            }
            unsigned end = F(int, c, 0x3c) + F(int, c, 0x40) + 0x34;
            unsigned pad = ((end ^ 0xf) + 1) & 0xf;
            buf += end + pad;
        }
        fn_802A5DD8(o, k, 0);
        memcpy(F(void*, c, 0x28), lbl_803D5C18, F(int, F(char*, c, 0x1c), 0x14) * 4);
    }
    return mask;
}
