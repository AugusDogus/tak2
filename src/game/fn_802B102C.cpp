#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_80384430[];
int fn_802B115C(void*);
void fn_802B01AC(void*, float);
void fn_802B02D0(void*, int);
}
extern "C" int fn_802B102C(char* l, int a, int b, int c, int d, char* obj, S32* outp)
{
    if (l) {
        unsigned i = 0;
        int off = 0;
        if (i < F(unsigned, l, 0)) {
            do {
                if (fn_802B115C(F(char*, l, 0xc) + off)) {
                    F(int, F(char*, l, 0xc), off) = c;
                    F(int, F(char*, l, 0xc) + off, 8) = a;
                    F(int, F(char*, l, 0xc) + off, 0xc) = b;
                    F(int, F(char*, l, 0xc) + off, 0x10) = d;
                    F(char*, F(char*, l, 0xc) + off, 0x14) = obj;
                    F(S32*, F(char*, l, 0xc) + off, 0x18) = outp;
                    *(GP(char)*)outp = F(char*, l, 0xc) + off;
                    if (obj) {
                        fn_802B01AC(obj, lbl_80384430[0]);
                        if (!(F(unsigned, obj, 8) & 0x20)) {
                            fn_802B02D0(obj, 2);
                            unsigned fl = F(unsigned, obj, 8);
                            int v = F(int, obj, 0xc);
                            F(unsigned, obj, 8) = fl | 8;
                            F(int, obj, 0x10) = v;
                        }
                    }
                    return 1;
                }
                i++;
                off += 0x1c;
            } while (i < F(unsigned, l, 0));
        }
    }
    return 0;
}
