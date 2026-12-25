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
void Dba__BuildPath(void*, int, void*);
void* UberFile_OpenAsync(void*, S32*, S32*);
void LoadIdleCallback(void);
int fn_801B914C(void*, int, int, int, S32*);
int FileHandle__Close(void*, int);
int Database__LoadFromMemory(void*, int, int, int, int, int);
void* dblFindSection(int, void*, int, int);
}
extern "C" void* fn_8025F114(W* w, void* a)
{
    char buf[0x80];
    int i88;
    int i8c;
    int i90;
    Dba__BuildPath(a, w->A(), buf);
    void* r = UberFile_OpenAsync(buf, &i88, &i8c);
    void* ret;
    if (r) {
    do {
        LoadIdleCallback();
    } while (fn_801B914C(r, 0, 0, 0, &i90) != 1);
    FileHandle__Close(r, 0);
    int v = Database__LoadFromMemory(buf, i88, i8c, 0, 0, 0);
    ret = dblFindSection(0x302, lbl_803819FC, v, 0);
    } else ret = 0;
    return ret;
}
