#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char gEvents[];             // message dispatcher
extern F32 lbl_8034663C[];            // 100000.0f
extern F32 lbl_80346640[];            // 0.0f
void CEventDispatcher_Send(void*, int, void*, void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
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
extern "C" void GetNearestAvatar(char* a, void* b) {
    FindMsg m;
    m.found = 0;
    m.range = lbl_8034663C[0];
    m.pos = ((ScriptPos*)(a + 0x10))->Pos();
    CEventDispatcher_Send(gEvents, 0x10000, &m, F(void*, a, 0xc8), 0);
    Vec3f p;
    if (m.found) p = F(Vec3f, m.found, 0x34);
    else p.Set(lbl_80346640[0], lbl_80346640[0], lbl_80346640[0]);
    ts_PushInt(a, b, (int)m.found);
    ts_PushFloat(a, b, p.x);
    ts_PushFloat(a, b, p.y);
    ts_PushFloat(a, b, p.z);
    ts_PushFloat(a, b, m.range);
}
