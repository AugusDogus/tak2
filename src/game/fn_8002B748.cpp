#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
extern GP(char) gCameraMgr;              // cameras (0xe0 bytes each)
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);
char* CameraList_Find(void*, int);           // camera mode object by id

extern TypeId kClass_Floater[];
}
struct Blend {
    char pad[0xa0];
    virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3(); virtual void p4();
    virtual void p5(); virtual void p6(); virtual void p7(); virtual void p8(); virtual void p9();
    virtual void p10(); virtual void p11(); virtual void p12(); virtual void p13(); virtual void p14();
    virtual void SetB(float);   // +0x80
    virtual void SetA(float);   // +0x88
};

// Script (object, value, both): set a type 5D2C object's blend value (unless -1000): through its
// blender when it has one (+0x4b0; both also sets the second channel), else +0x4dc.
extern "C" void SetFloaterParms(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    float v = ts_PopFloat(a, b);
    int both = ts_PopInt(a, b);
    if ((F(unsigned, o, 0) & kClass_Floater[0].mask) == kClass_Floater[0].value && v != -1000.0f) {
        if (F(int, o, 0x4b0)) {
            ((Blend*)(o + 0x40c))->SetB(v);
            if (both) ((Blend*)(o + 0x40c))->SetA(v);
        } else {
            F(float, o, 0x4dc) = v;
        }
    }
}
