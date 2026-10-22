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

// Script: player 0's +0x330 record: +0xc = (+0x4 != 0).
extern "C" void fn_80018484(void) {
    char* q = F(char*, Player0(), 0x330);
    int v = 0;
    if (F(int, q, 0x4)) v = 1;
    F(int, q, 0xc) = v;
}
