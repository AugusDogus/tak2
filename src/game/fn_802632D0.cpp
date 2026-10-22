// ppcdiff-plain: off a nonzero wait word (+0xb8 per entry) is cleared by the DVD callback; the interpreter never runs it, so random inputs spin forever. Steered with the wait words clear
// ppcdiff-coverage: the 5 uncovered instructions are the wait loop body (needs the DVD callback to clear the word while spinning)
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=1 PPC_POKE=0x8100002c=0x82000000,0x810000b8=0,0x81000148=0,0x810000a4=1,0x810000a0=1,0x8100006c=0x83000000,0x81000134=0,0x81000130=1,0x810000fc=0,0x810001c0=0x84000000
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0 PPC_POKE=0x8100002c=0x82000000,0x810000b8=0,0x81000148=0,0x810000a4=0,0x810000a0=0,0x8100006c=0,0x81000134=1,0x81000130=0,0x810000fc=0x83000100,0x810001c0=0
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=3 PPC_POKE=0x8100002c=0x82000000,0x810000b8=0,0x81000148=0 PPC_CMPVALS=1
#include "port/types.h"
struct E {
    char fi[0x3c];
    GP(void) buf;
    char pad[0x70 - 0x40];
    S32 open, cancel;
    char pad2[0x88 - 0x78];
    volatile S32 wait;
    char pad3[4];
};
struct P { char pad[0x384]; S32 f384; };
struct O {
    char pad0[0x2c];
    GP(P) p;
    E e[2];
    char pad2[0x1c0 - 0x30 - 0x120];
    GP(void) p1c0;
    GP(void) vp;
};
extern "C" {
void DVDCancel(void*);
int DVDClose(void*);
void fn_801BAC74(void*);
void __builtin_delete(void*);
void fn_80310400(void*);
extern char lbl_80381FF0[];
extern char lbl_803826B8[];
}
#define F(T, p, off) PORT_F(T, p, off)
extern "C" void fn_802632D0(O* o, int a) {
    P* pp = o->p;
    F(GP(char), o, 0x28) = lbl_80381FF0;
    pp->f384 = 0;
    char* c1 = (char*)o + 0xa4;
    char* c2 = (char*)o + 0xa0;
    char* c3 = (char*)o + 0xb8;
    for (int i = 0; i < 2; i++) {
        int off = i * 0x90;
        if (F(S32, c1, off)) DVDCancel((char*)o + (off + 0x30));
        if (F(S32, c2, off)) DVDClose((char*)o + (off + 0x30));
        char* c4 = (char*)o + 0x6c;
        if (F(S32, c3, off)) { while (F(volatile S32, (char*)o + 0xb8, off)) ; }
        if (F(GP(void), c4, off)) fn_801BAC74(F(GP(void), c4, off));
    }
    if (o->p1c0) fn_80310400(o->p1c0);
    F(GP(char), o, 0x28) = lbl_803826B8;
    if (a & 1) __builtin_delete(o);
}
