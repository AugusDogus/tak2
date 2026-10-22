#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct V3 { F32 x, y, z; };
struct Obj {
    char pad[0x30];
    virtual void Warp_pad0();
    virtual void Warp_pad1();
    virtual void Warp_pad2();
    virtual void Warp_pad3();
    virtual void Warp_pad4();
    virtual void Warp_pad5();
    virtual void Warp_pad6();
    virtual void Warp_pad7();
    virtual void Warp_pad8();
    virtual void Warp_pad9();
    virtual void Warp_pad10();
    virtual void Warp_pad11();
    virtual void Warp_pad12();
    virtual void Warp_pad13();
    virtual void Warp_pad14();
    virtual void Warp_pad15();
    virtual void Warp_pad16();
    virtual void Warp_pad17();
    virtual void Warp_pad18();
    virtual void Warp_pad19();
    virtual void Warp_pad20();
    virtual void Warp_pad21();
    virtual void Warp_pad22();
    virtual void Warp_pad23();
    virtual void Warp_pad24();
    virtual void Warp_pad25();
    virtual void Warp_pad26();
    virtual void Warp_pad27();
    virtual void Warp_pad28();
    virtual void Warp_pad29();
    virtual void Warp_pad30();
    virtual void Warp_pad31();
    virtual void Warp_pad32();
    virtual void Warp_pad33();
    virtual void Warp_pad34();
    virtual void Warp_pad35();
    virtual void Warp_pad36();
    virtual void Warp_pad37();
    virtual void Warp_pad38();
    virtual void Warp_pad39();
    virtual void Warp_pad40();
    virtual void Warp_pad41();
    virtual void Warp_pad42();
    virtual void Warp_pad43();
    virtual void Warp_pad44();
    virtual void Warp_pad45();
    virtual void Warp_pad46();
    virtual void Warp_pad47();
    virtual void Warp_pad48();
    virtual void Warp_pad49();
    virtual void Warp_pad50();
    virtual void Warp_pad51();
    virtual void Warp_pad52();
    virtual void Warp_pad53();
    virtual void Warp_pad54();
    virtual void Warp_pad55();
    virtual void Warp(V3*, float);
};
extern "C" { extern char lbl_80345528[]; extern float lbl_80345530[], lbl_80345534[]; Obj* fn_801D5A28(const char*); }
extern "C" void fn_80005908() {
    Obj* o = fn_801D5A28(lbl_80345528);
    if (o) {
        V3 p = F(V3, o, 0x34);
        V3* q = &p;
        q->y = q->y - lbl_80345530[0];
        o->Warp(q, lbl_80345534[0]);
    }
}
