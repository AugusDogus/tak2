#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404F64;              // game globals (+0x3dc players, +0x3e4 count)
extern GP(char) lbl_8040572C;              // camera
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);   // script object argument
void fn_80066AC8(void*, int);
char* fn_8029AC10(void*);
char* fn_8029AC60(void*, void*);
void fn_802B3F2C(float);
}
static inline char* Player0() {
    char* g = lbl_80404F64;
    return 0u < F(unsigned, g, 0x3e4) ? F(char*, g, 0x3dc) : 0;
}
struct CamMode {
    char pad[0xc];
    virtual void Id_pad0();
    virtual void Id_pad1();
    virtual void Id_pad2();
    virtual void Id_pad3();
    virtual int Id();                    // vtable +0x28
};
static inline int ModeId(CamMode* m) {
    int id;
    if (!m) id = 0;
    else id = m->Id();
    return id;
}

struct Ent { char pad[8]; F32 v; char pad2[0x5c]; S32 dirty; char pad3[0x1c]; S32 dirty2; };

// Script (v): set +0x14 of every fn_8029AC10 entry to v (marking changed ones dirty), then
// fn_802B3F2C(v).
extern "C" void fn_8001862C(char* a, void* b) {
    float v = fn_802AB6B8(a, b);
    for (char* o = fn_8029AC10(0); o; o = fn_8029AC60(o, 0)) {
        Ent* e = (Ent*)(o + 0xc);
        if (e->v != v) {
            e->v = v;
            e->dirty2 = 1;
            e->dirty = 1;
        }
    }
    fn_802B3F2C(v);
}
