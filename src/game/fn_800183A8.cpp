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
extern char lbl_8034677C[];
void CActor_SetAnimScriptVarInt(void*, const char*, int, int);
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

// Script: as Camera__DisableUserInput, then set globals +0x38dc.
extern "C" void Camera__DisableUserInputMaster(void) {
    fn_80066AC8(gWorld, 0);
    char* p = Player0();
    if (p) CActor_SetAnimScriptVarInt(p, lbl_8034677C, 1, 0);
    F(int, gWorld, 0x38dc) = 1;
}
