#include "port/types.h"
struct W { char d[0x60];
    virtual ~W();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual int A();
};
extern "C" {
extern char lbl_803819FC[];
void fn_8025EC9C(void*, int, void*);
void* fn_801B8D84(void*, S32*, S32*);
void fn_8029955C(void);
int fn_801B914C(void*, int, int, int, S32*);
void fn_801B91B0(void*, int);
int fn_80273BEC(void*, int, int, int, int, int);
void* fn_80274F60(int, void*, int, int);
}
extern "C" void* fn_8025F114(W* w, void* a)
{
    char buf[0x80];
    int i88;
    int i8c;
    int i90;
    fn_8025EC9C(a, w->A(), buf);
    void* r = fn_801B8D84(buf, &i88, &i8c);
    void* ret;
    if (r) {
    do {
        fn_8029955C();
    } while (fn_801B914C(r, 0, 0, 0, &i90) != 1);
    fn_801B91B0(r, 0);
    int v = fn_80273BEC(buf, i88, i8c, 0, 0, 0);
    ret = fn_80274F60(0x302, lbl_803819FC, v, 0);
    } else ret = 0;
    return ret;
}
