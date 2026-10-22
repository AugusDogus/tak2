#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct V {
    char pad[0x10];
    virtual void Call_pad0();
    virtual void Call_pad1();
    virtual void Call_pad2();
    virtual void Call_pad3();
    virtual void Call_pad4();
    virtual void Call_pad5();
    virtual void Call_pad6();
    virtual void Call_pad7();
    virtual void Call_pad8();
    virtual void Call_pad9();
    virtual void Call_pad10();
    virtual void Call_pad11();
    virtual void Call_pad12();
    virtual void Call_pad13();
    virtual void Call_pad14();
    virtual void Call_pad15();
    virtual void Call_pad16();
    virtual void Call_pad17();
    virtual void Call_pad18();
    virtual void Call_pad19();
    virtual void Call_pad20();
    virtual void Call_pad21();
    virtual void Call_pad22();
    virtual void Call_pad23();
    virtual void Call_pad24();
    virtual void Call_pad25();
    virtual void Call_pad26();
    virtual void Call_pad27();
    virtual void Call_pad28();
    virtual void Call_pad29();
    virtual void Call_pad30();
    virtual void Call_pad31();
    virtual void Call_pad32();
    virtual void Call_pad33();
    virtual void Call_pad34();
    virtual void Call_pad35();
    virtual void Call_pad36();
    virtual void Call_pad37();
    virtual void Call_pad38();
    virtual void Call();
};
extern "C" void fn_802CCDB0(V* p) { if (F(int, p, 0x6a48) == 0x1) p->Call(); }
