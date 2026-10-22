#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char lbl_803D5340[];             // message dispatcher
extern F32 lbl_8034665C[];            // 100000.0f
void fn_801CA6EC(void*, int, void*, void*, void*);
void fn_802AB564(void*, void*, int);
}
struct ScriptPos {                       // at script +0x10
    char pad[0x30]; F32 x, y, z;
    Vec3f Pos() const { return Vec3f(x, y, z); }
};
struct FindMsg { Vec3f pos; F32 range; GP(char) found; };

// Script: broadcast a find request (message 0x10000) from the script position; returns the
// found object's actor short +0x80->+0xf0->+0xa (low byte), or 0.
extern "C" void fn_80012D74(char* a, void* b) {
    FindMsg m;
    m.found = 0;
    m.range = lbl_8034665C[0];
    m.pos = ((ScriptPos*)(a + 0x10))->Pos();
    fn_801CA6EC(lbl_803D5340, 0x10000, &m, F(void*, a, 0xc8), 0);
    int v;
    if (m.found) v = F(short, F(char*, F(char*, m.found, 0x80), 0xf0), 0xa);
    else v = 0;
    fn_802AB564(a, b, (unsigned char)v);
}
