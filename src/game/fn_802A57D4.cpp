#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
struct P { char pad[0x14]; U32 n14; };
struct X {
    char pad[0x1c];
    GP(P) p1c;
    GP(void) p20;
    char pad2[4];
    GP(S32) v28;
    GP(unsigned char) ty;
    GP(void) p30;
    char pad3[4];
    GP(void) p38;
};
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_801BAC74(void*);
void fn_801BBA44(void*);
}
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x920000f4=0x92100000,0x9210001c=0x92110000,0x92110014=3,0x92100020=0x92200000,0x92100028=0x92210000,0x9210002c=0x92220000,0x92100030=0x92230000,0x92100038=0x92240000,0x92210000=0x92300000,0x92210004=0x92300100,0x92210008=0x92300200,0x92220000=0x05010500
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x920000f4=0x92100000,0x9210001c=0x92110000,0x92110014=3,0x92100020=0x0,0x92100028=0x92210000,0x9210002c=0x92220000,0x92100030=0x92230000,0x92100038=0x92240000,0x92210000=0x92300000,0x92210004=0x92300100,0x92210008=0x92300200,0x92220000=0x05010500
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x920000f4=0x92100000,0x9210001c=0x92110000,0x92110014=3,0x92100020=0x0,0x92100028=0x0,0x9210002c=0x92220000,0x92100030=0x92230000,0x92100038=0x92240000,0x92210000=0x92300000,0x92210004=0x92300100,0x92210008=0x92300200,0x92220000=0x05010500
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x920000f4=0x92100000,0x9210001c=0x92110000,0x92110014=3,0x92100020=0x0,0x92100028=0x0,0x9210002c=0x0,0x92100030=0x92230000,0x92100038=0x92240000,0x92210000=0x92300000,0x92210004=0x92300100,0x92210008=0x92300200,0x92220000=0x05010500
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x920000f4=0x92100000,0x9210001c=0x92110000,0x92110014=3,0x92100020=0x0,0x92100028=0x0,0x9210002c=0x0,0x92100030=0x0,0x92100038=0x92240000,0x92210000=0x92300000,0x92210004=0x92300100,0x92210008=0x92300200,0x92220000=0x05010500
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x920000f4=0x92100000,0x9210001c=0x92110000,0x92110014=3,0x92100020=0x0,0x92100028=0x0,0x9210002c=0x0,0x92100030=0x0,0x92100038=0x0,0x92210000=0x92300000,0x92210004=0x92300100,0x92210008=0x92300200,0x92220000=0x05010500
// ppcdiff-plain: off random element counts never finish (step limit); steered runs build the record
extern "C" void fn_802A57D4(char* o, int idx) {
    X* x = F(X*, o + 0xf0, idx * 4);
    if (x->v28) {
        for (unsigned i = 0; i < x->p1c->n14; i++) {
            if (x->ty[i] == 5) fn_801BAC74((void*)x->v28[i]);
        }
    }
    if (x) {
        void* z = x->p20;
        if (z) {
            fn_801BBA44(z);
            x->p20 = 0;
        } else {
            S32* a = x->v28;
            if (a) {
                fn_801BBA44(a);
                x->v28 = (S32*)z;
            } else {
                unsigned char* b = x->ty;
                if (b) {
                    fn_801BBA44(b);
                    x->ty = (unsigned char*)a;
                } else {
                    void* c = x->p30;
                    if (c) {
                        fn_801BBA44(c);
                        x->p30 = b;
                    } else {
                        void* d = x->p38;
                        if (d) {
                            fn_801BBA44(d);
                            x->p38 = c;
                        }
                    }
                }
            }
        }
        fn_801BAC74(x);
    }
    F(int, o + 0xf0, idx * 4) = 0;
}
