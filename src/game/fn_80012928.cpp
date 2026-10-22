#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char lbl_803D5340[];             // message dispatcher
extern F32 lbl_8034663C[];            // 100000.0f
extern F32 lbl_80346640[];            // 0.0f
void fn_801CA6EC(void*, int, void*, void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
}
struct FindMsg {
    Vec3f pos; F32 range; GP(char) found;
};
struct ScriptPos {                       // at script +0x10
    char pad[0x30]; F32 x, y, z;
    Vec3f Pos() const { return Vec3f(x, y, z); }
};

// Script: broadcast a find request (message 0x10000) from the script position (+0x40);
// returns the object found, its position (or zeros) and the remaining range.
extern "C" void fn_80012928(char* a, void* b) {
    FindMsg m;
    m.found = 0;
    m.range = lbl_8034663C[0];
    m.pos = ((ScriptPos*)(a + 0x10))->Pos();
    fn_801CA6EC(lbl_803D5340, 0x10000, &m, F(void*, a, 0xc8), 0);
    Vec3f p;
    if (m.found) p = F(Vec3f, m.found, 0x34);
    else p.Set(lbl_80346640[0], lbl_80346640[0], lbl_80346640[0]);
    fn_802AB564(a, b, (int)m.found);
    fn_802AB5A4(a, b, p.x);
    fn_802AB5A4(a, b, p.y);
    fn_802AB5A4(a, b, p.z);
    fn_802AB5A4(a, b, m.range);
}
