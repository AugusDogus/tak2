#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct TypeId { U32 value, mask; };
struct Actor {
    char pad[0x30];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void Show(int);         // vtable +0x60
};
extern "C" {
extern TypeId kClass_Simple[];
extern Vec3f lbl_803D613C;              // zero offset
void fn_8020B5C8(void*, int);
void fn_80275DE0(void*);                // show model
void fn_80275DD0(void*);                // hide model
int Emitter__Deactivate(void*);                // start effect
int Emitter__Activate(void*);                // stop effect
void fn_8003A004(char*, void*, unsigned char, Vec3f*);   // attach
}
static inline int IsA(void* o, const TypeId* t) { return (F(unsigned, o, 0x0) & t->mask) == t->value; }

// Show or hide a command's object (actor, model, effect, attachment), set its hidden flag
// (0x20000), and do the same for its child commands.
extern "C" int fn_8003A534(char* p, int on) {
    switch (F(int, p, 0x18)) {
    case 2:
        F(Actor*, p, 0x28)->Show(on);
        if (IsA(F(char*, p, 0x28), kClass_Simple)) fn_8020B5C8(F(char*, p, 0x28), on);
        break;
    case 3:
        if (on) fn_80275DE0(F(void*, p, 0x2c));
        else fn_80275DD0(F(void*, p, 0x2c));
        break;
    case 5:
        if (on) Emitter__Deactivate(F(void*, p, 0x3c));
        else Emitter__Activate(F(void*, p, 0x3c));
        break;
    case 14:
        if (F(void*, p, 0x54)) {
            if (on) fn_8003A004(F(char*, p, 0x50), 0, 0xff, &lbl_803D613C);
            else fn_8003A004(F(char*, p, 0x50), F(void*, p, 0x54), F(unsigned char, p, 0x58), &F(Vec3f, p, 0x5c));
        }
        break;
    }
    if (on) F(unsigned, p, 0x130) &= ~0x20000;
    else F(unsigned, p, 0x130) |= 0x20000;
    for (char* c = F(char*, F(char*, p, 0x8), 0x5c); c; c = F(char*, c, 0x4))
        if (F(char*, c, 0x14) == p) fn_8003A534(c, on);
}
