#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
// Bit-flag value type (user copy ctor => results go through stack temporaries).
struct Flags {
    U32 v;
    Flags(unsigned x) : v(x) {}
    Flags(const Flags& o) : v(o.v) {}
    Flags operator|(const Flags& o) const { Flags r(*this); r.v |= o.v; return r; }
    Flags operator&(const Flags& o) const { Flags r(*this); r.v &= o.v; return r; }
};
struct Effect {
    char pad[0x30];
    virtual void Start_pad0();
    virtual void Start_pad1();
    virtual void Start_pad2();
    virtual void Start_pad3();
    virtual void Start_pad4();
    virtual void Start_pad5();
    virtual void Start_pad6();
    virtual void Start_pad7();
    virtual void Start_pad8();
    virtual void Start_pad9();
    virtual void Start_pad10();
    virtual void Start_pad11();
    virtual void Start_pad12();
    virtual void Start_pad13();
    virtual void Start_pad14();
    virtual void Start_pad15();
    virtual void Start_pad16();
    virtual void Start_pad17();
    virtual void Start_pad18();
    virtual void Start_pad19();
    virtual void Start_pad20();
    virtual void Start_pad21();
    virtual void Start_pad22();
    virtual void Start_pad23();
    virtual void Start_pad24();
    virtual void Start_pad25();
    virtual void Start_pad26();
    virtual void Start_pad27();
    virtual void Start_pad28();
    virtual void Start_pad29();
    virtual void Start_pad30();
    virtual void Start_pad31();
    virtual void Start_pad32();
    virtual void Start_pad33();
    virtual void Start_pad34();
    virtual void Start_pad35();
    virtual void Start_pad36();
    virtual void Start_pad37();
    virtual void Start_pad38();
    virtual void Start_pad39();
    virtual void Start_pad40();
    virtual void Start_pad41();
    virtual void Start_pad42();
    virtual void Start_pad43();
    virtual void Start_pad44();
    virtual void Start_pad45();
    virtual void Start();                // vtable +0x178
};
extern "C" {
extern Flags kLayer1FBFFFFF, kLayer00400000;
extern F32 lbl_803466C4[];            // 0.0f
float ts_PopFloat(void*, void*);
int ts_PopInt(void*, void*);
char* ts_PopString(void*, void*, S32*);
void ts_PushInt(void*, void*, int);
Effect* fn_80099BA8(void* mem, const char* name, Vec3f* pos);   // effect constructor
void fn_8009A874(Effect*, int);
void CSimple_UpdateCollisionMask(void*);                 // start effect
void fn_8009C0C4(Effect*, float);
}

// Script (x, y, z, name, attach, flag, time): create the named effect at (x, y, z); attach it to
// the caller if attach, set its duration if time > 0. Returns the effect.
extern "C" void Pickup__Create(char* a, void* b) {
    Vec3f p;
    Vec3f* pp = &p;
    pp->x = ts_PopFloat(a, b);
    pp->y = ts_PopFloat(a, b);
    pp->z = ts_PopFloat(a, b);
    int own;
    char* name = ts_PopString(a, b, &own);
    int attach = ts_PopInt(a, b);
    int flag = ts_PopInt(a, b);
    float t = ts_PopFloat(a, b);
    Effect* fx;
    {
        Vec3f q = *pp;
        fx = fn_80099BA8(::operator new(0x648), name, &q);
    }
    if (fx) {
        fn_8009A874(fx, flag ? 1 : 0);
        fx->Start();
        Flags mask(0x04000012);
        F(Flags, fx, 0x37c) = (kLayer1FBFFFFF | kLayer00400000) & mask;
        CSimple_UpdateCollisionMask(fx);
        if (attach) F(GP(void), fx, 0x5cc) = F(GP(void), a, 0xc8);
        if (t > lbl_803466C4[0]) fn_8009C0C4(fx, t);
    }
    if (own && name) delete[] name;
    ts_PushInt(a, b, (int)PORT_ADDR(fx));
}
