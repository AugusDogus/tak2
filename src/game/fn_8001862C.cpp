#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) gWorld;              // game globals (+0x3dc players, +0x3e4 count)
extern GP(char) gCameraMgr;              // camera
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);   // script object argument
void fn_80066AC8(void*, int);
char* SceneMgr__FindSceneByType(void*);
char* SceneMgr__FindSceneInListByType(void*, void*);
void fn_802B3F2C(float);
}
static inline char* Player0() {
    char* g = gWorld;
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

// Script (v): set +0x14 of every SceneMgr__FindSceneByType entry to v (marking changed ones dirty), then
// fn_802B3F2C(v).
extern "C" void Camera__SetFOV(char* a, void* b) {
    float v = ts_PopFloat(a, b);
    for (char* o = SceneMgr__FindSceneByType(0); o; o = SceneMgr__FindSceneInListByType(o, 0)) {
        Ent* e = (Ent*)(o + 0xc);
        if (e->v != v) {
            e->v = v;
            e->dirty2 = 1;
            e->dirty = 1;
        }
    }
    fn_802B3F2C(v);
}
