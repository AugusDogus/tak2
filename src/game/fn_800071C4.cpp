#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
struct Obj {
    char pad[0x30];
    virtual void Busy_pad0();
    virtual void Busy_pad1();
    virtual void Busy_pad2();
    virtual void Busy_pad3();
    virtual void Busy_pad4();
    virtual void Busy_pad5();
    virtual void Busy_pad6();
    virtual void Busy_pad7();
    virtual void Busy_pad8();
    virtual void Busy_pad9();
    virtual void Busy_pad10();
    virtual void Busy_pad11();
    virtual void Busy_pad12();
    virtual void Busy_pad13();
    virtual void Busy_pad14();
    virtual void Busy_pad15();
    virtual void Busy_pad16();
    virtual void Busy_pad17();
    virtual void Busy_pad18();
    virtual void Busy_pad19();
    virtual void Busy_pad20();
    virtual void Busy_pad21();
    virtual void Busy_pad22();
    virtual void Busy_pad23();
    virtual void Busy_pad24();
    virtual void Busy_pad25();
    virtual void Busy_pad26();
    virtual void Busy_pad27();
    virtual void Busy_pad28();
    virtual void Busy_pad29();
    virtual void Busy_pad30();
    virtual void Busy_pad31();
    virtual void Busy_pad32();
    virtual void Busy_pad33();
    virtual void Busy_pad34();
    virtual void Busy_pad35();
    virtual void Busy_pad36();
    virtual void Busy_pad37();
    virtual void Busy_pad38();
    virtual void Busy_pad39();
    virtual void Busy_pad40();
    virtual void Busy_pad41();
    virtual void Busy_pad42();
    virtual void Busy_pad43();
    virtual void Busy_pad44();
    virtual void Busy_pad45();
    virtual void Busy_pad46();
    virtual void Busy_pad47();
    virtual void Busy_pad48();
    virtual void Busy_pad49();
    virtual void Busy_pad50();
    virtual void Busy_pad51();
    virtual void Busy_pad52();
    virtual void Busy_pad53();
    virtual int Busy();
};
extern "C" {
extern TypeId kClass_Avatar[], kClass_Mover[], lbl_803C5E7C[], kClass_Simple[];
extern U32 lbl_80407070;
extern F32 lbl_80345874[];
extern F32 lbl_80406F88;   // degrees -> radians
Obj* ts_PopInt(void*, void*);
void ts_PushInt(void*, void*, int);
}
typedef unsigned (*ObjFlagsFn)(void*, void*);
static inline int IsA(Obj* o, const TypeId* t) { return (F(unsigned, o, 0x0) & t->mask) == t->value; }
// Virtual at vtable entry 0xf0 (flags towards another object).
static inline unsigned FlagsFor(Obj* o, void* other) {
    char* vt = F(char*, o, 0x30);
    return ((ObjFlagsFn)F(void*, vt, 0xf4))((char*)o + F(short, vt, 0xf0), other);
}

// Script: classify object arg0 relative to the caller (codes 0..6); with no object, use arg1's
// angle (1 if beyond the limit, else 2).
extern "C" void Animal__CheckCollision(void* a, void* b) {
    Obj* o = ts_PopInt(a, b);
    char* t = (char*)ts_PopInt(a, b);
    void* self = F(void*, a, 0xc8);
    int code = 0;
    if (o) {
        if (IsA(o, kClass_Avatar)) {
            code = 3;
        } else if (IsA(o, kClass_Mover)) {
            int idle = 0;
            if (!o->Busy()) idle = F(int, o, 0x3b8) == 0;
            if (idle && !(FlagsFor(o, self) & lbl_80407070)) code = 5;
            else code = 4;
        } else if (IsA(o, lbl_803C5E7C)) {
            code = 6;
        } else if (IsA(o, kClass_Simple)) {
            code = 4;
        }
    } else {
        code = 2;
        if (t && !(F(float, F(char*, t, 0x4), 0x4) <= lbl_80406F88 * lbl_80345874[0])) code = 1;
    }
    ts_PushInt(a, b, code);
}
