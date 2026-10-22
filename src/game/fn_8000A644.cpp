#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
extern TypeId lbl_803C5D5C[];
extern U32 lbl_80405708;
char* fn_802AB650(void*, void*);
int fn_8013D230(void*);
}
static inline int IsA(char* o, const TypeId* t) { return (F(unsigned, o, 0x0) & t->mask) == t->value; }
struct ObjStates { char pad[0x40c]; GP(void) states[1]; };
struct Mount {
    virtual void Rider_pad0();
    virtual void Rider_pad1();
    virtual void Rider_pad2();
    virtual void Rider_pad3();
    virtual void Rider_pad4();
    virtual char* Rider();
};

// Script: attach the caller to the rider of vehicle arg0 (when it is in its ridden state).
extern "C" void fn_8000A644(char* a, void* b) {
    char* o = fn_802AB650(a, b);
    char* self = F(char*, a, 0xc8);
    if (!IsA(o, lbl_803C5D5C)) return;
    if (F(int, o, 0x32c) != 0xb) return;
    if (fn_8013D230(((ObjStates*)o)->states[F(int, o, 0x32c)]) != 1) return;
    char* rider = F(char*, o, 0x6364);
    Mount* m = rider ? (Mount*)(rider + 0x190) : 0;
    F(Mount*, self, 0x374) = m;
    if (m) {
        F(char*, self, 0x28) = m->Rider();
        char* r = F(Mount*, self, 0x374)->Rider();
        unsigned fl = lbl_80405708;
        F(char*, self, 0x378) = r;
        if (fl) F(unsigned, r, 0x10c) |= fl;
    } else {
        F(char*, self, 0x28) = 0;
        F(char*, self, 0x378) = 0;
    }
}
