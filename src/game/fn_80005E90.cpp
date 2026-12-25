#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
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
    virtual void Warp(Vec3f*, float);
};
extern "C" { extern F32 lbl_80345560[]; Obj* ts_PopInt(void*, void*); float ts_PopFloat(void*, void*); void fn_801E3D78(void*, int); }
// Script: warp object arg0 to (arg2, arg3, arg4) with parameter arg1.
extern "C" void Level__MoverMoveToPosSeconds(void* a, void* b) {
    Obj* o = ts_PopInt(a, b);
    Vec3f p;
    Vec3f* q = &p;
    float t = ts_PopFloat(a, b);
    q->x = ts_PopFloat(a, b);
    q->y = ts_PopFloat(a, b);
    q->z = ts_PopFloat(a, b);
    F(float, o, 0x534) = lbl_80345560[0];
    fn_801E3D78(o, 0);
    o->Warp(q, t);
}
