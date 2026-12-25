#include "port/types.h"
struct Gl { char d[0xa8];
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual int A();
};
extern "C" {
extern GP(Gl) gGameStatic;
extern char gDataPath[];
void fn_801AE8C8(void*);
void fn_8025D5A0(void*);
void fn_801AC8F4(void*);
void PartitionMgr__Update(void*);
void fn_801AE978(void*);
}
extern "C" void fn_801AC300(char* o)
{
    fn_801AE8C8(o + 0x480);
    fn_8025D5A0(o + 0x4e0);
    if (!gGameStatic->A()) fn_801AC8F4(o);
    PartitionMgr__Update(gDataPath);
    fn_801AE978(o + 0x480);
}
