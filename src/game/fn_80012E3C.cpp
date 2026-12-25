#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char gEvents[];             // message dispatcher
extern F32 lbl_80346660[];            // 100000.0f
void CEventDispatcher_Send(void*, int, void*, void*, void*);
void ts_PushInt(void*, void*, int);
}
struct ScriptPos {                       // at script +0x10
    char pad[0x30]; F32 x, y, z;
    Vec3f Pos() const { return Vec3f(x, y, z); }
};
struct FindMsg { Vec3f pos; F32 range; GP(char) found; };

// Script: broadcast a find request (message 0x10000) from the script position; returns the
// found object's actor short +0x80->+0xf0->+0xa (v & 0xff00), or 0.
extern "C" void GetNearestAvatarActionNoSubAction(char* a, void* b) {
    FindMsg m;
    m.found = 0;
    m.range = lbl_80346660[0];
    m.pos = ((ScriptPos*)(a + 0x10))->Pos();
    CEventDispatcher_Send(gEvents, 0x10000, &m, F(void*, a, 0xc8), 0);
    int v;
    if (m.found) v = F(short, F(char*, F(char*, m.found, 0x80), 0xf0), 0xa);
    else v = 0;
    ts_PushInt(a, b, v & 0xff00);
}
