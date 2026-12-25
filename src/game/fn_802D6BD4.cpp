#include "port/types.h"
struct G {
    char pad[0x8];
    virtual void Get_pad0();
    virtual void Get_pad1();
    virtual void Get_pad2();
    virtual void Get_pad3();
    virtual void Get_pad4();
    virtual void Get_pad5();
    virtual void Get_pad6();
    virtual void Get_pad7();
    virtual int Get();
};
struct S {
    char pad[0x8];
    virtual void Set_pad0();
    virtual void Set_pad1();
    virtual void Set_pad2();
    virtual void Set_pad3();
    virtual void Set_pad4();
    virtual void Set_pad5();
    virtual void Set_pad6();
    virtual void Set_pad7();
    virtual void Set_pad8();
    virtual void Set_pad9();
    virtual void Set_pad10();
    virtual void Set_pad11();
    virtual void Set_pad12();
    virtual void Set_pad13();
    virtual void Set_pad14();
    virtual void Set_pad15();
    virtual void Set_pad16();
    virtual void Set(int);
};
extern "C" void EzString__CompareNoCaseEzString(S* a, G* b) { a->Set(b->Get()); }
